// Wave trail pulse: fixed size ("No Wave Pulse") or custom size ("Wave Pulse Size").
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/HardStreak.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_noPulse("cosmetic.no-wave-pulse");
static HackRef s_pulseSize("cosmetic.wave-pulse-size");

$execute {
    Registry::toggle("cosmetic.no-wave-pulse", "No Wave Pulse", cat::Cosmetic)
        .desc("The wave trail no longer pulses with the music.");
    Registry::toggle("cosmetic.wave-pulse-size", "Wave Pulse Size", cat::Cosmetic)
        .desc("Custom size for the wave trail pulse.")
        .floatOpt("size", "Size", 0.5f, 0.f, 8.f, "%.2fx");
}

static bool isLevelTrail(HardStreak* streak) {
    auto pl = PlayLayer::get();
    if (!pl) return false;
    return (pl->m_player1 && pl->m_player1->m_waveTrail == streak) || (pl->m_player2 && pl->m_player2->m_waveTrail == streak);
}

class $modify(WavePulseStreak, HardStreak) {
    void updateStroke(float dt) {
        if ((s_noPulse || s_pulseSize) && isLevelTrail(this)) {
            m_pulseSize = s_pulseSize ? s_pulseSize->optNum("size") : 1.f;
        }
        HardStreak::updateStroke(dt);
    }
};
