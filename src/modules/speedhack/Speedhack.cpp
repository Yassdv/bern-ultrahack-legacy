// Speedhack: speeds the game up or slows it down.
// Default: only the level (physics keeps its fixed 1/240 s ticks, there are just more or fewer per frame).
// Classic Mode: the whole game, menus and animations included.
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("speedhack.speed");
static HackRef s_audio("speedhack.audio");

static float speedFactor() {
    if (!s_hack || !safe::cheatsPermitted()) return 1.f;
    return s_hack->optNum("speed");
}

static void applyAudio() {
    auto engine = FMODAudioEngine::sharedEngine();
    if (!engine || !engine->m_system) return;
    FMOD::ChannelGroup* master = nullptr;
    if (engine->m_system->getMasterChannelGroup(&master) != FMOD_OK || !master) return;
    master->setPitch(s_audio ? speedFactor() : 1.f);
}

$execute {
    Registry::toggle("speedhack.speed", "Speedhack", cat::Speedhack)
        .desc("Changes the game speed. Any speed other than 1x is a cheat and turns Safe Mode on.")
        .floatOpt("speed", "Speed", 1.f, 0.1f, 10.f, "%.2fx", true)
        .toggleOpt("classic", "Classic Mode (whole game)", false)
        .onChange([](Hack&) { applyAudio(); });
    Registry::toggle("speedhack.audio", "Speedhack Audio", cat::Speedhack)
        .desc("Music and sounds follow the speed (higher speed = higher pitch).")
        .onChange([](Hack&) { applyAudio(); });
}

$on_mod(Loaded) {
    queueInMainThread(applyAudio);
}

class $modify(SpeedhackScheduler, CCScheduler) {
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("cocos2d::CCScheduler::update", Priority::Early);
    }

    void update(float dt) {
        if (s_hack && s_hack->optBool("classic")) dt *= speedFactor();
        CCScheduler::update(dt);
    }
};

class $modify(SpeedhackGameLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        // first, so Physics TPS and Frame Stepper see the scaled time
        (void) self.setHookPriorityPre("GJBaseGameLayer::update", Priority::VeryEarly);
    }

    void update(float dt) {
        if (s_hack && !s_hack->optBool("classic")) dt *= speedFactor();
        GJBaseGameLayer::update(dt);
    }
};
