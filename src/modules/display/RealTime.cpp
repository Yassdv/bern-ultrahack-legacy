// Real Time: the game clock follows the real clock, ignoring GD's frame time smoothing.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <chrono>

using namespace geode::prelude;
using namespace bern;

using Clock = std::chrono::steady_clock;

static HackRef s_hack("display.real-time");

$execute {
    Registry::toggle("display.real-time", "Real Time", cat::Display)
        .desc("Uses the real time between frames instead of GD's smoothed value, so the game never drifts after stutters.");
}

class $modify(RealTimeScheduler, CCScheduler) {
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("cocos2d::CCScheduler::update", Priority::First);
    }

    void update(float dt) {
        static auto last = Clock::now();
        auto now = Clock::now();
        float real = std::chrono::duration<float>(now - last).count();
        last = now;
        // a frame longer than a second is a freeze (loading, window drag): don't jump ahead
        if (s_hack && real > 0.f && real < 1.f) dt = real;
        CCScheduler::update(dt);
    }
};
