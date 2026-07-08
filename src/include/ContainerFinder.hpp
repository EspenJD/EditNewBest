#pragma once

#include <cocos2d.h>

class PlayLayer;

namespace ContainerFinder {

// Find the NewBest container in the PlayLayer
// Returns nullptr if not found
cocos2d::CCNode* findNewBestContainer(PlayLayer* layer);

// Check if a node is likely the NewBest container
// (has at least one CCLabelBMFont child)
bool isNewBestContainer(cocos2d::CCNode* node);

} // namespace ContainerFinder
