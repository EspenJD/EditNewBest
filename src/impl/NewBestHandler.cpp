#include "../include/NewBestHandler.hpp"
#include "../include/Settings.hpp"
#include "../include/ContainerFinder.hpp"
#include "../include/Constants.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cocos2d;

namespace NewBestHandler {

void handle(PlayLayer* layer) {
    CCNode* container = ContainerFinder::findNewBestContainer(layer);

    if (!container) {
        log::warn("Failed to find 'New Best!' container");
        return;
    }

    // Get window size for validation and positioning
    auto winSize = CCDirector::sharedDirector()->getWinSize();

    // Batch load and validate all settings
    PopupSettings settings = loadValidatedSettings(winSize);

    // Retain the node to prevent premature deletion during async callback
    container->retain();

    Loader::get()->queueInMainThread([container, settings, winSize]() {
        container->stopAllActions();

        if (settings.shouldHide) {
            container->setVisible(false);
            container->release();
            return;
        }

        container->setVisible(true);
        container->setScale(settings.scale);

        if (settings.useCustomPosition) {
            container->setPosition(ccp(settings.customX, settings.customY));
        } else {
            auto config = getPositionConfig(settings.positionPreset, winSize);
            container->setPosition(config.position);
            container->setAnchorPoint(config.anchor);
        }

        // Create fade-out animation sequence
        auto sequence = CCSequence::create(
            CCDelayTime::create(settings.duration),
            CCScaleTo::create(constants::FADE_OUT_DURATION, 0.0f),
            CCRemoveSelf::create(),
            nullptr
        );

        container->runAction(sequence);
        container->release();
    });
}

} // namespace NewBestHandler
