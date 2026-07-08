#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "include/NewBestHandler.hpp"

using namespace geode::prelude;

class $modify(EditNewBestPlayLayer, PlayLayer) {
    void showNewBest(bool p0, int p1, int p2, bool p3, bool p4, bool p5) {
        PlayLayer::showNewBest(p0, p1, p2, p3, p4, p5);
        NewBestHandler::handle(this);
    }
};
