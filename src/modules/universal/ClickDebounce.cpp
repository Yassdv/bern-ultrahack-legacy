// Click Debounce: a second press within a few milliseconds is ignored (worn mice that double-click).
#include <core/Registry.hpp>
#include <modules/replay/Replay.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.click-debounce");

namespace {
    using Clock = std::chrono::steady_clock;
    Clock::time_point s_lastRelease[4][2];
    bool s_dropped[4][2] = {}; // the press was eaten: eat its release too
}

$execute {
    Registry::toggle("universal.click-debounce", "Click Debounce", cat::Universal)
        .desc("Ignores a press that comes too soon after the previous release, for mice that double-click on "
              "their own. Doesn't touch bot inputs.")
        .intOpt("ms", "Window (ms)", 15, 1, 80);
}

class $modify(DebounceGameLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("GJBaseGameLayer::handleButton", Priority::Early);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        auto source = input::current();
        bool human = source == input::Source::Game || source == input::Source::Precise;
        if (!s_hack || !human || !isPlayLayer(this) || button < 1 || button > 3) {
            return GJBaseGameLayer::handleButton(down, button, isPlayer1);
        }
        int p = isPlayer1 ? 0 : 1;
        auto now = Clock::now();
        if (down) {
            auto window = std::chrono::milliseconds(static_cast<int>(s_hack->optNum("ms")));
            if (now - s_lastRelease[button][p] < window) {
                s_dropped[button][p] = true;
                return;
            }
        } else {
            s_lastRelease[button][p] = now;
            if (s_dropped[button][p]) {
                s_dropped[button][p] = false;
                return;
            }
        }
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }
};
