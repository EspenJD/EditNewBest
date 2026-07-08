#pragma once

namespace constants {

// Animation timing
constexpr float FADE_OUT_DURATION = 0.15f;
constexpr float DEFAULT_POPUP_DURATION = 1.5f;

// Position margins
constexpr float DEFAULT_SCREEN_MARGIN = 40.0f;

// Scale limits (match mod.json)
constexpr float MIN_SCALE = 0.1f;
constexpr float MAX_SCALE = 2.0f;
constexpr float DEFAULT_SCALE = 1.0f;

// Duration limits (match mod.json)
constexpr float MIN_DURATION = 0.1f;
constexpr float MAX_DURATION = 10.0f;

// Setting key strings (single source of truth)
namespace keys {
    constexpr const char* HIDE_POPUP = "hide-popup";
    constexpr const char* POPUP_SCALE = "popup-scale";
    constexpr const char* POPUP_DURATION = "popup-duration";
    constexpr const char* USE_CUSTOM_POSITION = "use-custom-position";
    constexpr const char* CUSTOM_X_POSITION = "custom-x-position";
    constexpr const char* CUSTOM_Y_POSITION = "custom-y-position";
    constexpr const char* POPUP_POSITION = "popup-position";
}

} // namespace constants
