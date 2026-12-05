// Borderless / Fullscreen: opens GD's own graphics options.
// Switching the window mode directly skipped GD's saved video settings and could leave the game
// with broken mouse input (even after a restart), so GD does the switch itself.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static void openVideoOptions() {
    queueInMainThread([] {
        if (auto layer = VideoOptionsLayer::create()) layer->show();
    });
}

$execute {
    Registry::button("display.screen-mode", "Borderless / Fullscreen", cat::Display, openVideoOptions)
        .desc("Opens GD's graphics options to pick Windowed, Fullscreen or Borderless, then press Apply.");
}
