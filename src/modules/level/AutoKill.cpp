// Auto Kill: kills the player at a chosen percentage (handy to practice a part of a level).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.auto-kill");

$execute {
    Registry::toggle("level.auto-kill", "Auto Kill", cat::Level)
        .desc("Kills the player when reaching the chosen percentage.")
        .floatOpt("percent", "Percentage", 50.f, 1.f, 100.f, "%.1f%%")
        .toggleOpt("practice", "Only in practice", false);
}

class $modify(AutoKillPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack || !m_player1 || m_player1->m_isDead || m_hasCompletedLevel || m_levelEndAnimationStarted) return;
        if (s_hack->optBool("practice") && !m_isPracticeMode) return;
        if (this->getCurrentPercent() >= s_hack->optNum("percent")) this->destroyPlayer(m_player1, nullptr);
    }
};
