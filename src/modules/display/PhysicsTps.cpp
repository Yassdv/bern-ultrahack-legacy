// Physics TPS: runs the level physics at a fixed rate above GD's 240 ticks per second.
// Every tick has the same length (1 / TPS), so a run is reproducible: the frame rate only
// changes how many ticks happen per frame, never their size.
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("display.tps");
static bool s_inner = false;      // inside one of our fixed-size ticks
static bool s_skipPost = false;   // extra ticks of a frame skip the per-frame work
constexpr float VanillaTps = 240.f;

// 0 when the hack doesn't apply
static float currentTps() {
    if (!s_hack || !safe::cheatsPermitted()) return 0.f;
    float tps = s_hack->optNum("tps");
    return tps == VanillaTps ? 0.f : tps;
}

$execute {
    Registry::toggle("display.tps", "Physics TPS", cat::Display)
        .desc("Physics ticks per second (GD: 240). Anything else is a cheat and turns Safe Mode on. "
              "High values need a fast CPU; the frame rate stays independent.")
        .floatOpt("tps", "TPS", 360.f, 240.f, 2000.f, "%.0f", true);
}

class $modify(TpsGameLayer, GJBaseGameLayer) {
    struct Fields {
        double pending = 0.0; // time not simulated yet
    };

    static void onModify(auto& self) {
        // after Speedhack / Frame Stepper, so they hand us an already-scaled time
        (void) self.setHookPriorityPre("GJBaseGameLayer::update", Priority::Late);
    }

    void update(float dt) {
        float tps = currentTps();
        if (tps == 0.f || s_inner || !isPlayLayer(this)) return GJBaseGameLayer::update(dt);

        auto fields = m_fields.self();
        double step = 1.0 / tps;
        // after a lag spike, don't try to catch up more than a quarter second
        fields->pending = std::min(fields->pending + dt, 0.25);
        auto ticks = static_cast<int>(fields->pending / step);
        if (ticks <= 0) return;
        fields->pending -= ticks * step;

        s_inner = true;
        for (int i = 0; i < ticks; ++i) {
            s_skipPost = i < ticks - 1;
            GJBaseGameLayer::update(static_cast<float>(step));
        }
        s_skipPost = false;
        s_inner = false;
    }

    // GD rounds the frame time to multiples of 1/240 here; our ticks are already exact
    double getModifiedDelta(float dt) {
        if (s_inner) return dt;
        return GJBaseGameLayer::getModifiedDelta(dt);
    }
};

class $modify(TpsPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        if (s_skipPost) return;
        PlayLayer::postUpdate(dt);
    }

    // 2.2 levels count progress in 240 Hz ticks; convert our ticks back for the percentage
    float getCurrentPercent() {
        float tps = currentTps();
        if (tps == 0.f || !m_level || m_level->m_timestamp <= 0) return PlayLayer::getCurrentPercent();
        auto real = m_gameState.m_currentProgress;
        m_gameState.m_currentProgress = static_cast<unsigned>(real * VanillaTps / tps);
        float percent = PlayLayer::getCurrentPercent();
        m_gameState.m_currentProgress = real;
        return percent;
    }
};
