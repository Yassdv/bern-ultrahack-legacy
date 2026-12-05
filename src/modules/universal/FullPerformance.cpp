// Full Performance Mode: one switch that turns on every hack that saves FPS,
// and puts them back the way they were when switched off.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static constexpr const char* PerfHacks[] = {
    "cosmetic.no-particles", "cosmetic.no-glow", "cosmetic.no-shaders", "cosmetic.no-ghost-trail",
    "cosmetic.no-circle-effect", "cosmetic.no-orb-ring", "cosmetic.no-portal-lightning",
    "cosmetic.no-portal-circle", "cosmetic.no-dash-fire", "cosmetic.no-robot-fire", "cosmetic.no-swing-fire",
    "universal.thread-priority", "universal.low-latency", "universal.force-ldm", "universal.free-memory",
};

static void onToggle(Hack& self) {
    auto mod = Mod::get();
    bool applied = mod->getSavedValue<bool>("perf-applied", false);
    if (self.enabled == applied) return; // nothing changed (e.g. settings just loaded)

    if (self.enabled) {
        auto previous = matjson::Value::object();
        for (auto id : PerfHacks) {
            auto hack = Registry::find(id);
            if (!hack) continue;
            previous[id] = hack->enabled;
            Registry::setEnabled(*hack, true);
        }
        mod->setSavedValue("perf-previous", previous);
    } else {
        auto const previous = mod->getSavedValue<matjson::Value>("perf-previous", matjson::Value::object());
        for (auto id : PerfHacks) {
            auto hack = Registry::find(id);
            if (hack && previous.contains(id)) Registry::setEnabled(*hack, previous[id].asBool().unwrapOr(false));
        }
    }
    mod->setSavedValue("perf-applied", self.enabled);
}

$execute {
    Registry::toggle("universal.full-performance", "Full Performance Mode", cat::Universal)
        .desc("Turns on everything that saves FPS: no particles, glow, shaders, effects, plus Thread Priority, "
              "Low Latency Mode, Force Low Detail Mode and Free Memory on Exit. Switch it off to get your previous settings back.")
        .onChange(onToggle);
}
