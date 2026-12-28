#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <string>
#include <string_view>

#include "PopupLayout.hpp"

using namespace geode::prelude;

namespace {

constexpr float kShrinkSeconds = 0.15f;

struct Preset {
    std::string_view name;
    float x, y; // 0 is the left or bottom side of the screen, 1 the right or top side.
};

// The names are the values of the "popup-position" setting. Its other value,
// "Default", leaves the popup where the game puts it.
constexpr std::array kPresets{
    Preset{"Top Left", 0.f, 1.f},
    Preset{"Top Middle", 0.5f, 1.f},
    Preset{"Top Right", 1.f, 1.f},
    Preset{"Bottom Left", 0.f, 0.f},
    Preset{"Bottom Middle", 0.5f, 0.f},
    Preset{"Bottom Right", 1.f, 0.f},
};

template <class T>
T setting(std::string_view key) {
    return Mod::get()->getSettingValue<T>(key);
}

popup_layout::Bounds visibleBounds(CCNode* popup) {
    // Only the children have a size. The node origin need not be inside them.
    std::optional<popup_layout::Bounds> bounds;
    for (auto child : popup->getChildrenExt()) {
        if (!child->isVisible()) continue;
        auto const box = child->boundingBox();
        if (!bounds) {
            bounds = popup_layout::Bounds{box.getMinX(), box.getMinY(), box.getMaxX(), box.getMaxY()};
            continue;
        }
        bounds->left = std::min(bounds->left, box.getMinX());
        bounds->bottom = std::min(bounds->bottom, box.getMinY());
        bounds->right = std::max(bounds->right, box.getMaxX());
        bounds->top = std::max(bounds->top, box.getMaxY());
    }
    return bounds.value_or(popup_layout::Bounds{});
}

void customize(CCNode* popup) {
    auto const scale = setting<float>("popup-scale");
    if (setting<bool>("use-custom-position")) {
        auto const place = popup_layout::custom(visibleBounds(popup), scale,
            setting<float>("custom-x-position"), setting<float>("custom-y-position"));
        popup->setScale(scale);
        popup->setPosition({place.x, place.y});
    }
    else {
        auto const name = setting<std::string>("popup-position");
        auto const preset = std::ranges::find(kPresets, name, &Preset::name);
        if (preset == kPresets.end()) {
            popup->setScale(scale);
        }
        else {
            auto const screen = CCDirector::get()->getWinSize();
            auto const place = popup_layout::preset(visibleBounds(popup), scale,
                screen.width, screen.height, preset->x, preset->y);
            popup->setScale(place.scale);
            popup->setPosition({place.x, place.y});
        }
    }

    // Replaces the animation of the game, which has a fixed length.
    popup->stopAllActions();
    popup->runAction(CCSequence::create(
        CCDelayTime::create(setting<float>("popup-duration")),
        CCScaleTo::create(kShrinkSeconds, 0.f),
        CCRemoveSelf::create(),
        nullptr
    ));
}

} // namespace

class $modify(EditNewBestPlayLayer, PlayLayer) {
    struct Fields {
        Ref<CCNode> m_popup;
    };

    static void onModify(auto& self) {
        // Runs right after the game's own code, before other mods can add nodes
        // to the level or actions to the popup.
        if (!self.setHookPriorityPost("PlayLayer::showNewBest", Priority::First)) {
            log::warn("Could not set the priority of the PlayLayer::showNewBest hook");
        }
    }

    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        auto& popup = m_fields->m_popup;
        // With a long duration, the previous popup can still be there.
        if (popup) popup->removeFromParent();

        auto const childrenBefore = this->getChildrenCount();
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);

        // The game keeps no pointer to the popup. It is the first plain node it added.
        auto const children = this->getChildrenExt();
        auto const firstNew = children.begin() + std::min(childrenBefore, this->getChildrenCount());
        auto const found = std::find_if(firstNew, children.end(), [](CCNode* node) {
            return exact_cast<CCNode*>(node) != nullptr;
        });
        if (found == children.end()) {
            popup = nullptr;
            log::error("The game did not add a New Best popup");
            return;
        }
        popup = *found;

        if (setting<bool>("hide-popup")) popup->removeFromParent();
        else customize(popup);
    }
};
