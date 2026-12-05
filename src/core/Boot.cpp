// Boot guard: a launch that never reaches the main menu turns off the risky hacks on the next one.
#include "Boot.hpp"
#include "Registry.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

namespace bern::boot {
    static bool s_recovering = false;
    static bool s_marked = false;

    // Full Performance first: switching it off restores the hacks it changed, which are then turned off below.
    static constexpr const char* Risky[] = {
        "universal.full-performance",
        "display.fps", "display.unlock-fps", "display.vsync", "display.tps",
        "display.lock-delta", "display.real-time",
        "speedhack.speed", "speedhack.audio",
        "replay.cbf",
        "universal.low-latency", "universal.thread-priority", "universal.pitch-shifter",
        "universal.lock-cursor", "universal.custom-background",
    };

    void check() {
        auto mod = Mod::get();
        if (!mod->getSavedValue<bool>("boot-ok", true)) {
            s_recovering = true;
            for (auto id : Risky) {
                if (auto hack = Registry::find(id); hack && hack->enabled) {
                    log::warn("Boot guard: last launch failed, turning off {}", id);
                    Registry::setEnabled(*hack, false);
                }
            }
            mod->setSavedValue("hacks", Registry::snapshot());
        }
        // written now so a freeze before the menu is caught next time
        mod->setSavedValue("boot-ok", false);
        (void) mod->saveData();
    }

    bool recovering() { return s_recovering; }

    static void markOk() {
        if (s_marked) return;
        s_marked = true;
        Mod::get()->setSavedValue("boot-ok", true);
        (void) Mod::get()->saveData();
    }
}

class $modify(BootMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        // the menu stayed up for a few seconds: this launch is fine
        this->runAction(CCSequence::create(
            CCDelayTime::create(3.f),
            CallFuncExt::create([] { bern::boot::markOk(); }),
            nullptr
        ));
        if (bern::boot::recovering()) {
            static bool shown = false;
            if (!shown) {
                shown = true;
                Notification::create(
                    "Bern Ultrahack: last launch froze, FPS/TPS/speed/window hacks were turned off",
                    NotificationIcon::Warning, 5.f
                )->show();
            }
        }
        return true;
    }
};
