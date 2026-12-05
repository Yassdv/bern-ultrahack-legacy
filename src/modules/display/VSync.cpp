// VSync: forces vertical sync on or off, whatever GD's setting says.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("display.vsync");

static void apply() {
    if (!s_hack) return; // off = leave GD's own setting alone
    PlatformToolbox::toggleVerticalSync(s_hack->optNum("mode") == 0);
}

$execute {
    Registry::toggle("display.vsync", "VSync", cat::Display)
        .desc("Forces VSync on (no tearing, capped to your monitor) or off (lowest latency). "
              "When you turn this off, GD's own VSync setting applies again after a restart or a change in its options.")
        .comboOpt("mode", "Mode", { "Force on", "Force off" }, 1)
        .onChange([](Hack&) { apply(); });
}

$on_mod(Loaded) {
    queueInMainThread(apply);
}
