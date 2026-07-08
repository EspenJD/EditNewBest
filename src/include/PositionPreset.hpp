#pragma once

#include <cocos2d.h>
#include <string_view>

enum class PositionPreset : uint8_t {
    Default = 0,
    TopLeft,
    TopMiddle,
    TopRight,
    BottomLeft,
    BottomMiddle,
    BottomRight
};

struct PositionConfig {
    cocos2d::CCPoint position;
    cocos2d::CCPoint anchor;
};

// Convert string setting to enum (O(1) hash lookup)
PositionPreset presetFromString(std::string_view str) noexcept;

// Get position config for a preset (O(1) switch lookup)
PositionConfig getPositionConfig(PositionPreset preset, const cocos2d::CCSize& winSize) noexcept;
