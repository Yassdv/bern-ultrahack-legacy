// Speeds up the chest opening animation.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/RewardUnlockLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.fast-chests");

$execute {
    Registry::toggle("universal.fast-chests", "Fast Chests", cat::Universal)
        .desc("Chests open faster.")
        .floatOpt("speed", "Speed", 3.f, 1.f, 10.f, "%.1fx");
}

// Child of the chest popup: speeds the game up while the popup is on screen.
class ChestSpeedNode : public CCNode {
    float m_speed = 1.f;
    float m_previous = 1.f;
public:
    static ChestSpeedNode* create(float speed) {
        auto ret = new ChestSpeedNode();
        ret->init();
        ret->autorelease();
        ret->m_speed = speed;
        return ret;
    }

    void onEnter() override {
        CCNode::onEnter();
        auto scheduler = CCDirector::get()->getScheduler();
        m_previous = scheduler->getTimeScale();
        scheduler->setTimeScale(m_previous * m_speed);
    }

    void onExit() override {
        CCDirector::get()->getScheduler()->setTimeScale(m_previous);
        CCNode::onExit();
    }
};

class $modify(FastChestLayer, RewardUnlockLayer) {
    bool init(int type, RewardsPage* page) {
        if (!RewardUnlockLayer::init(type, page)) return false;
        if (s_hack) this->addChild(ChestSpeedNode::create(s_hack->optNum("speed")));
        return true;
    }
};
