#include <Geode/Geode.hpp>

using namespace geode::prelude;

class BongoCatOverlay : public CCNode {
protected:
    CCSprite* m_cat = nullptr;

public:
    static BongoCatOverlay* create() {
        auto ret = new BongoCatOverlay();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCNode::init()) return false;

        m_cat = CCSprite::createWithSpriteFrameName(
            "idle.png"_spr
        );

        if (!m_cat) {
            log::error("Could not load idle.png");
            return true;
        }

        auto size = CCDirector::sharedDirector()
            ->getWinSize();

        m_cat->setPosition(
            {size.width - 75, 65}
        );

        m_cat->setScale(0.5f);
        this->addChild(m_cat);

        return true;
    }
};
