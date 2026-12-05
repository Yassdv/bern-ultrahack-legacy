// Auto Music Sync: puts the music back in time with the level when it drifts (lag, alt-tab...).
// Skipped while the speed is changed, since the music doesn't follow the game then.
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.music-sync");
static HackRef s_speed("speedhack.speed");
static HackRef s_practiceMusic("level.practice-music");

$execute {
    Registry::toggle("level.music-sync", "Auto Music Sync", cat::Level)
        .desc("Resyncs the music with the level when it drifts. Levels that change song or music "
              "speed with triggers may not sync.")
        .intOpt("threshold", "Allowed drift (ms)", 60, 20, 500);
}

class $modify(MusicSyncLayer, PlayLayer) {
    struct Fields {
        float timer = 0.f;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack || m_isPaused || !m_player1 || m_player1->m_isDead || m_hasCompletedLevel) return;
        if (s_speed && s_speed->optNum("speed") != 1.f) return;
        if (m_isPracticeMode && !s_practiceMusic) return; // the practice song isn't the level's song
        auto fields = m_fields.self();
        fields->timer += dt;
        if (fields->timer < 0.5f) return;
        fields->timer = 0.f;
        if (m_gameState.m_timeWarp != 1.f || !m_levelSettings) return;

        auto engine = FMODAudioEngine::sharedEngine();
        if (!engine) return;
        double expected = (m_gameState.m_levelTime + m_levelSettings->m_songOffset) * 1000.0;
        double actual = engine->getMusicTimeMS(0);
        if (actual <= 0.0 || expected <= 0.0) return; // not started yet
        if (std::abs(actual - expected) > s_hack->optNum("threshold")) {
            engine->setMusicTimeMS(static_cast<unsigned>(expected), true, 0);
        }
    }
};
