// Lock Delta: every frame advances the game by exactly one frame of the FPS target,
// whatever time really passed. Lag slows the game down instead of skipping.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("display.lock-delta");

$execute {
    Registry::toggle("display.lock-delta", "Lock Delta", cat::Display).cheat()
        .desc("Each frame counts as exactly 1/FPS seconds. Lag makes the game slower instead of choppy. "
              "Turns Safe Mode on (it acts like a speedhack when the FPS drops).");
}

class $modify(LockDeltaScheduler, CCScheduler) {
    static void onModify(auto& self) {
        // after Real Time, before Speedhack (classic)
        (void) self.setHookPriorityPre("cocos2d::CCScheduler::update", Priority::VeryEarly);
    }

    void update(float dt) {
        if (s_hack) {
            double interval = CCDirector::get()->getAnimationInterval();
            // Unlock FPS has no interval: fall back to the monitor-independent 240
            dt = interval > 0.0 ? static_cast<float>(interval) : 1.f / 240.f;
        }
        CCScheduler::update(dt);
    }
};
