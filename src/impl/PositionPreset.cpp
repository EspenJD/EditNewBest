#include "../include/PositionPreset.hpp"
#include "../include/Constants.hpp"
#include <unordered_map>
#include <string>

using namespace cocos2d;

namespace {
    // Hash map for O(1) string to enum conversion
    const std::unordered_map<std::string, PositionPreset> PRESET_MAP = {
        {"Default", PositionPreset::Default},
        {"Top Left", PositionPreset::TopLeft},
        {"Top Middle", PositionPreset::TopMiddle},
        {"Top Right", PositionPreset::TopRight},
        {"Bottom Left", PositionPreset::BottomLeft},
        {"Bottom Middle", PositionPreset::BottomMiddle},
        {"Bottom Right", PositionPreset::BottomRight}
    };
}

PositionPreset presetFromString(std::string_view str) noexcept {
    auto it = PRESET_MAP.find(std::string(str));
    return (it != PRESET_MAP.end()) ? it->second : PositionPreset::Default;
}

PositionConfig getPositionConfig(PositionPreset preset, const CCSize& winSize) noexcept {
    using namespace constants;
    const float margin = DEFAULT_SCREEN_MARGIN;

    switch (preset) {
        case PositionPreset::TopLeft:
            return {{margin, winSize.height - margin}, {0.0f, 1.0f}};
        case PositionPreset::TopMiddle:
            return {{winSize.width / 2.0f, winSize.height - margin}, {0.5f, 1.0f}};
        case PositionPreset::TopRight:
            return {{winSize.width - margin, winSize.height - margin}, {1.0f, 1.0f}};
        case PositionPreset::BottomLeft:
            return {{margin, margin}, {0.0f, 0.0f}};
        case PositionPreset::BottomMiddle:
            return {{winSize.width / 2.0f, margin}, {0.5f, 0.0f}};
        case PositionPreset::BottomRight:
            return {{winSize.width - margin, margin}, {1.0f, 0.0f}};
        case PositionPreset::Default:
        default:
            return {{winSize.width / 2.0f, winSize.height / 2.0f}, {0.5f, 0.5f}};
    }
}
