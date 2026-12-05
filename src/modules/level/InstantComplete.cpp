// Instant Complete: finishes the level right after it starts. Never saved (Safe Mode).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.instant-complete");
static bool s_done = false;

$execute {
    Registry::toggle("level.instant-complete", "Instant Complete", cat::Level).cheat()
        .desc("Completes the level as soon as it starts. Turns Safe Mode on, nothing is saved.");
}

class $modify(InstantCompletePlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        s_done = false;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack || s_done || !m_player1 || m_player1->m_isDead || m_hasCompletedLevel || m_levelEndAnimationStarted) return;
        s_done = true;
        this->levelComplete();
    }
};
