
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

static CCSprite* s_cat = nullptr;
static CCTexture2D* s_idleTexture = nullptr;
static CCTexture2D* s_tapTexture = nullptr;

class $modify(BongoCatPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) {
            return false;
        }

        auto cat = CCSprite::create("idle.png"_spr);
        auto tap = CCSprite::create("tap.png"_spr);

        if (!cat || !tap) {
            log::error("Could not load Bongo Cat images");
            return true;
        }

        s_cat = cat;
        s_idleTexture = cat->getTexture();
        s_tapTexture = tap->getTexture();

        auto size = CCDirector::sharedDirector()->getWinSize();
        cat->setPosition({size.width - 70.f, 60.f});
        cat->setScale(0.5f);
        this->addChild(cat, 9999);

        return true;
    }

    void showTap() {
        this->unschedule(schedule_selector(BongoCatPlayLayer::resetCat));

        if (s_cat && s_tapTexture) {
            s_cat->setTexture(s_tapTexture);
        }
    }

    void scheduleIdle() {
        this->unschedule(schedule_selector(BongoCatPlayLayer::resetCat));
        this->scheduleOnce(
            schedule_selector(BongoCatPlayLayer::resetCat),
            0.12f
        );
    }

    void resetCat(float) {
        if (s_cat && s_idleTexture) {
            s_cat->setTexture(s_idleTexture);
        }
    }
};

class $modify(BongoCatPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton button) {
        auto result = PlayerObject::pushButton(button);

        auto pl = PlayLayer::get();

        if (pl && (this == pl->m_player1 || this == pl->m_player2)) {
            static_cast<BongoCatPlayLayer*>(pl)->showTap();
        }

        return result;
    }

    bool releaseButton(PlayerButton button) {
        auto result = PlayerObject::releaseButton(button);

        auto pl = PlayLayer::get();

        if (pl && (this == pl->m_player1 || this == pl->m_player2)) {
            static_cast<BongoCatPlayLayer*>(pl)->scheduleIdle();
        }

        return result;
    }
};
