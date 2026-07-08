#include "../include/ContainerFinder.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace cocos2d;

namespace ContainerFinder {

bool isNewBestContainer(CCNode* node) {
    if (!node || node->getChildrenCount() == 0) {
        return false;
    }

    for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
        if (typeinfo_cast<CCLabelBMFont*>(child)) {
            return true;
        }
    }

    return false;
}

CCNode* findNewBestContainer(PlayLayer* layer) {
    if (!layer) {
        return nullptr;
    }

    auto children = CCArrayExt<CCNode*>(layer->getChildren());

    // Search in reverse order (NewBest container is typically added near the end)
    for (auto it = children.rbegin(); it != children.rend(); ++it) {
        if (isNewBestContainer(*it)) {
            return *it;
        }
    }

    return nullptr;
}

} // namespace ContainerFinder
