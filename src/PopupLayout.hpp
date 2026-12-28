#pragma once

#include <algorithm>
#include <cmath>

namespace popup_layout {

struct Bounds {
    float left, bottom, right, top;
};

struct Placement {
    float x, y, scale;
};

constexpr Placement custom(Bounds box, float scale, float x, float y) {
    return {x - (box.left + box.right) * scale * 0.5f,
            y - (box.bottom + box.top) * scale * 0.5f, scale};
}

constexpr Placement preset(Bounds box, float scale, float width, float height, float x, float y) {
    // Give up the margins first. Shrink only if the banner itself would clip.
    auto const w = box.right - box.left;
    auto const h = box.top - box.bottom;
    if (w > 0) scale = std::min(scale, width / w);
    if (h > 0) scale = std::min(scale, height / h);
    auto const place = [scale](float side, float length, float start, float end) {
        constexpr float margin = 40.f;
        auto const low = margin - start * scale;
        auto const high = length - margin - end * scale;
        return std::lerp(low, high, low < high ? side : 0.5f);
    };
    return {place(x, width, box.left, box.right),
            place(y, height, box.bottom, box.top), scale};
}

} // namespace popup_layout
