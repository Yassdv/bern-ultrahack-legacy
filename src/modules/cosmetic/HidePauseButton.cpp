// Hides the pause button in levels (Esc still pauses).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.hide-pause-button");

static void apply() {
    auto pl = PlayLayer::get();
    if (!pl || !pl->m_uiLayer || !pl->m_uiLayer->m_pauseBtn) return;
    pl->m_uiLayer->m_pauseBtn->setVisible(!s_hack);
}

$execute {
    Registry::toggle("cosmetic.hide-pause-button", "Hide Pause Button", cat::Cosmetic)
        .desc("Hides the pause button. Esc still pauses the game.")
        .onChange([](Hack&) { apply(); });
}

class $modify(HidePauseBtnPlayLayer, PlayLayer) {
    void startGame() {
        PlayLayer::startGame();
        apply();
    }
};
