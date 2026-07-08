#pragma once

#include "PositionPreset.hpp"
#include <cocos2d.h>

struct PopupSettings {
    bool shouldHide;
    float scale;
    float duration;
    bool useCustomPosition;
    float customX;
    float customY;
    PositionPreset positionPreset;
};

// Load all settings in a single batch call
PopupSettings loadSettings();

// Load and validate settings (clamps values to valid ranges)
PopupSettings loadValidatedSettings(const cocos2d::CCSize& winSize);
