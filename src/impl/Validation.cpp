#include "../include/Validation.hpp"
#include "../include/Constants.hpp"
#include <algorithm>

using namespace cocos2d;

namespace validation {

float clampScale(float scale) noexcept {
    return std::clamp(scale, constants::MIN_SCALE, constants::MAX_SCALE);
}

float clampDuration(float duration) noexcept {
    return std::clamp(duration, constants::MIN_DURATION, constants::MAX_DURATION);
}

float clampX(float x, float winWidth, float margin) noexcept {
    return std::clamp(x, margin, winWidth - margin);
}

float clampY(float y, float winHeight, float margin) noexcept {
    return std::clamp(y, margin, winHeight - margin);
}

CCPoint clampToScreen(const CCPoint& pos, const CCSize& winSize, float margin) noexcept {
    return CCPoint(
        clampX(pos.x, winSize.width, margin),
        clampY(pos.y, winSize.height, margin)
    );
}

} // namespace validation
