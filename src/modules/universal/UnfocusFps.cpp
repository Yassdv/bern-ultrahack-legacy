// Background FPS Limit: the game renders slowly while it's not focused (less heat and power use).
#include <core/Registry.hpp>
#include <utils/Frame.hpp>

#include <Geode/Geode.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.unfocus-fps");
static bool s_limited = false;
static double s_saved = 0.0; // animation interval before limiting

static void setLimited(bool limited) {
    if (limited == s_limited) return;
    auto director = CCDirector::get();
    if (limited) {
        s_saved = director->getAnimationInterval();
        director->setAnimationInterval(1.0 / std::max(5.f, s_hack->optNum("fps")));
    } else {
        director->setAnimationInterval(s_saved);
    }
    s_limited = limited;
}

$execute {
    Registry::toggle("universal.unfocus-fps", "Background FPS Limit", cat::Universal)
        .desc("Caps the frame rate while the game window is not focused. Never applies during a level.")
        .intOpt("fps", "FPS when unfocused", 30, 5, 120)
        .onChange([](Hack& h) { if (!h.isActive()) setLimited(false); });
}

$on_mod(Loaded) {
    static float s_timer = 0.f;
    frame::add([](float dt) {
        s_timer += dt;
        if (s_timer < 0.1f) return;
        s_timer = 0.f;
        // a level keeps its frame rate (No Unfocus Pause, replays...)
        setLimited(s_hack && !frame::focused() && !PlayLayer::get());
    });
}
