#include "../include/Settings.hpp"
#include "../include/Constants.hpp"
#include "../include/Validation.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cocos2d;

PopupSettings loadSettings() {
    auto* mod = Mod::get();

    return PopupSettings{
        .shouldHide = mod->getSettingValue<bool>(constants::keys::HIDE_POPUP),
        .scale = static_cast<float>(mod->getSettingValue<double>(constants::keys::POPUP_SCALE)),
        .duration = static_cast<float>(mod->getSettingValue<double>(constants::keys::POPUP_DURATION)),
        .useCustomPosition = mod->getSettingValue<bool>(constants::keys::USE_CUSTOM_POSITION),
        .customX = static_cast<float>(mod->getSettingValue<double>(constants::keys::CUSTOM_X_POSITION)),
        .customY = static_cast<float>(mod->getSettingValue<double>(constants::keys::CUSTOM_Y_POSITION)),
        .positionPreset = presetFromString(mod->getSettingValue<std::string>(constants::keys::POPUP_POSITION))
    };
}

PopupSettings loadValidatedSettings(const CCSize& winSize) {
    PopupSettings settings = loadSettings();

    // Validate and clamp all values
    settings.scale = validation::clampScale(settings.scale);
    settings.duration = validation::clampDuration(settings.duration);

    // Clamp custom position to screen bounds
    if (settings.useCustomPosition) {
        settings.customX = validation::clampX(settings.customX, winSize.width, 0.0f);
        settings.customY = validation::clampY(settings.customY, winSize.height, 0.0f);
    }

    return settings;
}
