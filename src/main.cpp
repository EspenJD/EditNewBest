#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <string_view>

using namespace geode::prelude;

namespace {

// Space between the popup and the sides of the screen.
constexpr float kMargin = 40.f;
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

void moveToPreset(CCNode* popup, Preset const& preset) {
    // The popup is a node without a size of its own, around which the game
    // places the texts and icons. An anchor point would do nothing.
    CCPoint min, max;
    for (auto child : popup->getChildrenExt()) {
        auto const box = child->boundingBox();
        min = ccp(std::min(min.x, box.getMinX()), std::min(min.y, box.getMinY()));
        max = ccp(std::max(max.x, box.getMaxX()), std::max(max.y, box.getMaxY()));
    }
    auto const place = [scale = popup->getScale()](float side, float length, float start, float end) {
        auto const lowest = kMargin - start * scale;
        auto const highest = length - kMargin - end * scale;
        // A popup too large for the margins loses the least in the middle.
        return std::lerp(lowest, highest, lowest < highest ? side : 0.5f);
    };
    auto const screen = CCDirector::get()->getWinSize();
    popup->setPosition({
        place(preset.x, screen.width, min.x, max.x),
        place(preset.y, screen.height, min.y, max.y),
    });
}

void customize(CCNode* popup) {
    popup->setScale(setting<float>("popup-scale"));

    if (setting<bool>("use-custom-position")) {
        popup->setPosition({setting<float>("custom-x-position"), setting<float>("custom-y-position")});
    }
    else {
        auto const name = setting<std::string>("popup-position");
        auto const preset = std::ranges::find(kPresets, name, &Preset::name);
        if (preset != kPresets.end()) moveToPreset(popup, *preset);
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
