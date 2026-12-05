// Auto Clicker: clicks on its own at a set CPS, timed on physics ticks so it is the same every attempt.
// Pattern: one letter per click, 1 = click, 0 = skip (e.g. "110" = two clicks, one pause).
#include "Replay.hpp"
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("replay.autoclicker");
static bool s_down[2] = { false, false }; // state we sent, per player

$execute {
    Registry::toggle("replay.autoclicker", "Auto Clicker", cat::Replay).cheat()
        .desc("Clicks for you at a fixed rate. Turns Safe Mode on.")
        .floatOpt("cps", "Clicks per second", 10.f, 1.f, 120.f, "%.1f")
        .floatOpt("hold", "Hold (% of each click)", 50.f, 5.f, 95.f, "%.0f%%")
        .textOpt("pattern", "Pattern (1 = click, 0 = skip)", "1")
        .comboOpt("player", "Player", { "Player 1", "Player 2", "Both" }, 0)
        .onChange([](Hack& hack) {
            if (hack.enabled) return;
            // release what we were holding
            if (auto pl = PlayLayer::get()) {
                for (int p = 0; p < 2; ++p) {
                    if (s_down[p]) bern::input::press(pl, bern::input::Source::Clicker, false, 1, p == 0);
                    s_down[p] = false;
                }
            }
        });
}

static bool patternAllows(std::string const& pattern, uint64_t click) {
    std::string bits;
    for (char c : pattern) if (c == '0' || c == '1') bits += c;
    if (bits.empty()) return true;
    return bits[click % bits.size()] == '1';
}

class $modify(AutoClickerLayer, GJBaseGameLayer) {
    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
        if (!s_hack || !isPlayLayer(this)) return;

        // period in ticks; the tick counter restarts with the attempt, so the timing does too
        double period = replay::tickRate() / std::max(s_hack->optNum("cps"), 1.f);
        double tick = m_gameState.m_currentProgress;
        auto click = static_cast<uint64_t>(tick / period);
        double phase = tick - click * period;
        bool down = phase < period * s_hack->optNum("hold") / 100.0 && patternAllows(s_hack->optText("pattern"), click);

        int who = static_cast<int>(s_hack->optNum("player"));
        for (int p = 0; p < 2; ++p) {
            bool wanted = down && (who == 2 || who == p);
            if (wanted == s_down[p]) continue;
            s_down[p] = wanted;
            bern::input::press(this, bern::input::Source::Clicker, wanted, 1, p == 0);
        }
    }

};

class $modify(AutoClickerPlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        s_down[0] = s_down[1] = false;
    }
};
