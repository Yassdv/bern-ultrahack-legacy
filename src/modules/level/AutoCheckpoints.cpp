// Auto Checkpoints: places a practice checkpoint every few seconds (practice mode only).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.auto-checkpoints");

$execute {
    Registry::toggle("level.auto-checkpoints", "Auto Checkpoints", cat::Level)
        .desc("In practice mode, places a checkpoint every few seconds.")
        .floatOpt("interval", "Every (seconds)", 2.f, 0.25f, 10.f, "%.2fs")
        .toggleOpt("ground", "Only on the ground", false);
}

class $modify(AutoCheckpointLayer, PlayLayer) {
    struct Fields {
        float timer = 0.f;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack || !m_isPracticeMode || m_isPaused || !m_player1 || m_player1->m_isDead) return;
        if (m_hasCompletedLevel || m_levelEndAnimationStarted) return;
        auto fields = m_fields.self();
        fields->timer += dt;
        if (fields->timer < s_hack->optNum("interval")) return;
        if (s_hack->optBool("ground") && !m_player1->m_isOnGround) return; // wait for the landing
        fields->timer = 0.f;
        this->markCheckpoint();
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->timer = 0.f;
    }
};
