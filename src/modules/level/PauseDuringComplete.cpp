// Pause During Complete: lets you pause during the level complete animation.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.pause-during-complete");

$execute {
    Registry::toggle("level.pause-during-complete", "Pause During Complete", cat::Level)
        .desc("You can pause while the level complete animation plays.");
}

class $modify(PauseCompletePlayLayer, PlayLayer) {
    void pauseGame(bool unfocused) {
        if (!s_hack || !m_levelEndAnimationStarted) return PlayLayer::pauseGame(unfocused);
        // GD refuses to pause once the end animation started
        bool ending = m_levelEndAnimationStarted, completed = m_hasCompletedLevel;
        m_levelEndAnimationStarted = false;
        m_hasCompletedLevel = false;
        PlayLayer::pauseGame(unfocused);
        m_levelEndAnimationStarted = ending;
        m_hasCompletedLevel = completed;
    }
};
