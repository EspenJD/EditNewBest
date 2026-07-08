#pragma once

#include <cocos2d.h>

namespace validation {

// Clamp scale to valid range [MIN_SCALE, MAX_SCALE]
float clampScale(float scale) noexcept;

// Clamp duration to valid range [MIN_DURATION, MAX_DURATION]
float clampDuration(float duration) noexcept;

// Clamp position to screen bounds with optional margin
cocos2d::CCPoint clampToScreen(
    const cocos2d::CCPoint& pos,
    const cocos2d::CCSize& winSize,
    float margin = 0.0f
) noexcept;

// Clamp X coordinate to screen bounds
float clampX(float x, float winWidth, float margin = 0.0f) noexcept;

// Clamp Y coordinate to screen bounds
float clampY(float y, float winHeight, float margin = 0.0f) noexcept;

} // namespace validation
