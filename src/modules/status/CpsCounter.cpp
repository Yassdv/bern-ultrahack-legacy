// Clicks per second (last second), with the best CPS of the attempt and total clicks.
#include "Status.hpp"
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <chrono>
#include <deque>

using namespace geode::prelude;
using namespace bern;

using Clock = std::chrono::steady_clock;

static std::deque<Clock::time_point> s_clicks;
static size_t s_max = 0;
static int s_total = 0;
static HackRef s_hack("status.cps");
static int s_held = 0;               // buttons held right now
static Clock::time_point s_lastPress; // for the flash on short taps

static size_t currentCps() {
    auto limit = Clock::now() - std::chrono::seconds(1);
    while (!s_clicks.empty() && s_clicks.front() < limit) s_clicks.pop_front();
    return s_clicks.size();
}

$execute {
    status::addItem("status.cps", "CPS Counter", 10, status::TopLeft, "{} CPS", [](PlayLayer*) {
        auto cps = currentCps();
        auto out = fmt::format("{}", cps);
        if (s_hack->optBool("max")) out += fmt::format("/{}", s_max);
        if (s_hack->optBool("total")) out += fmt::format(" ({})", s_total);
        return out;
    }, [] {
        // lights up while a button is held, and at least briefly on every click
        if (!s_hack->optBool("flash")) return -1;
        bool lit = s_held > 0 || Clock::now() - s_lastPress < std::chrono::milliseconds(80);
        return lit ? static_cast<int>(s_hack->optNum("flash-color")) : -1;
    })
        .desc("Clicks in the last second. Lights up on every click.")
        .toggleOpt("max", "Show best CPS", true)
        .toggleOpt("total", "Show total clicks", false)
        .toggleOpt("flash", "Flash on click", true)
        .colorOpt("flash-color", "Click colour", 0x40FF40);
}

class $modify(CpsGameLayer, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (!isPlayLayer(this)) return;
        if (!down) {
            s_held = std::max(0, s_held - 1);
            return;
        }
        ++s_held;
        s_lastPress = Clock::now();
        s_clicks.push_back(s_lastPress);
        s_max = std::max(s_max, currentCps());
        ++s_total;
    }
};

class $modify(CpsPlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        s_clicks.clear();
        s_held = 0;
        s_max = 0;
        s_total = 0;
    }
};
