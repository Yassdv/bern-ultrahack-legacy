// Allow Pause Buffering: you can pause again right away (2.2 blocks it). Cheat: it can be used to
// buffer clicks.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/UILayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.pause-buffering");

$execute {
    Registry::toggle("level.pause-buffering", "Allow Pause Buffering", cat::Level).cheat()
        .desc("Removes the pause cooldown. Turns Safe Mode on.");
}

class $modify(PauseBufferingUI, UILayer) {
    void onPause(CCObject* sender) {
        auto pl = PlayLayer::get();
        if (!s_hack || !pl) return UILayer::onPause(sender);
        auto counter = pl->m_gameState.m_pauseCounter;
        pl->m_gameState.m_pauseCounter = 0;
        UILayer::onPause(sender);
        pl->m_gameState.m_pauseCounter = counter;
    }
};
