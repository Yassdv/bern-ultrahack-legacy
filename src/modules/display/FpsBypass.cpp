// FPS target and Unlock FPS. GD's own FPS setting is overridden while one of them is on.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_fps("display.fps");
static HackRef s_unlock("display.unlock-fps");

static void apply() {
    // both off: GD puts its own setting back (custom FPS or the default)
    if (!s_unlock && !s_fps) return GameManager::get()->updateCustomFPS();
    // 0 = draw as fast as possible (VSync can still cap it)
    double interval = s_unlock ? 0.0 : 1.0 / s_fps->optNum("fps");
    CCDirector::get()->setAnimationInterval(interval);
}

$execute {
    Registry::toggle("display.fps", "FPS Target", cat::Display)
        .desc("Sets the frame rate cap. Higher than your monitor only helps with input timing.")
        .floatOpt("fps", "FPS", 240.f, 30.f, 1000.f, "%.0f")
        .onChange([](Hack&) { apply(); });
    Registry::toggle("display.unlock-fps", "Unlock FPS", cat::Display)
        .desc("Removes the frame rate cap completely (VSync still limits it if on). Uses more CPU and GPU.")
        .onChange([](Hack&) { apply(); });
}

$on_mod(Loaded) {
    queueInMainThread(apply);
}

class $modify(FpsGameManager, GameManager) {
    // GD re-applies its own FPS setting from the options menu
    void updateCustomFPS() {
        GameManager::updateCustomFPS();
        if (s_fps || s_unlock) apply();
    }
};
