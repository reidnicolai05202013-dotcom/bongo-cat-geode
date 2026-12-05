#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(BongoCatMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto cat = CCSprite::create("idle.png"_spr);

        if (!cat) {
            log::error("Could not load idle.png");
            return true;
        }

        auto size = CCDirector::sharedDirector()->getWinSize();

        cat->setPosition({size.width - 70.f, 60.f});
        cat->setScale(0.5f);

        this->addChild(cat, 9999);

        return true;
    }
};
