#include "../src/PopupLayout.hpp"

using namespace popup_layout;

constexpr bool near(float a, float b) {
    return a - b < 0.001f && b - a < 0.001f;
}

constexpr bool checkLayouts() {
    for (auto box : {Bounds{-145, -41, 145, 52}, Bounds{-145, -80, 145, 48},
                     Bounds{10, 20, 30, 240}, Bounds{}}) {
        for (float scale : {0.1f, 0.5f, 1.f, 1.3f, 2.f}) {
            auto const pos = custom(box, scale, 100, 120);
            if (pos.scale != scale || !near(pos.x + (box.left + box.right) * scale / 2, 100)
                || !near(pos.y + (box.bottom + box.top) * scale / 2, 120)) return false;
            for (float width : {480.f, 569.f}) {
                auto const height = width == 480 ? 360.f : 320.f;
                for (float x : {0.f, 0.5f, 1.f}) {
                    for (float y : {0.f, 1.f}) {
                        auto const p = preset(box, scale, width, height, x, y);
                        auto const left = p.x + box.left * p.scale;
                        auto const right = p.x + box.right * p.scale;
                        auto const bottom = p.y + box.bottom * p.scale;
                        auto const top = p.y + box.top * p.scale;
                        if (left < -0.001f || right > width + 0.001f
                            || bottom < -0.001f || top > height + 0.001f) return false;
                        if (p.scale > scale || (p.scale < scale && !near(right - left, width)
                            && !near(top - bottom, height))) return false;
                        auto const spareX = width - (right - left);
                        auto const spareY = height - (top - bottom);
                        if (!near(left, spareX < 80 ? spareX / 2 : 40 + x * (spareX - 80))
                            || !near(bottom, spareY < 80 ? spareY / 2 : 40 + y * (spareY - 80))) return false;
                    }
                }
            }
        }
    }
    return true;
}

static_assert(checkLayouts());
