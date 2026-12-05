// Makes the pause menu invisible (it still works: Esc / Space resume).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-pause-menu");

static void apply() {
    auto scene = CCDirector::get()->getRunningScene();
    if (!scene) return;
    if (auto layer = scene->getChildByType<PauseLayer>(0)) layer->setVisible(!s_hack);
}

$execute {
    Registry::toggle("cosmetic.hide-pause-menu", "Hide Pause Menu", cat::Cosmetic)
        .desc("The pause menu is invisible but still works (Esc to leave, Space to resume). Bind it to a key to peek.")
        .onChange([](Hack&) { apply(); });
}

class $modify(HidePausePauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        if (s_hack) this->setVisible(false);
    }
};
