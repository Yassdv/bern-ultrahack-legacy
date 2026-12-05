// Cursor in Levels: always show the mouse cursor in levels, or always hide it while playing.
#include <core/Registry.hpp>
#include <gui/Menu.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.level-cursor");
static int s_last = -1; // last state we set: 0 hidden, 1 shown

$execute {
    Registry::toggle("universal.level-cursor", "Cursor in Levels", cat::Universal)
        .desc("Choose whether the mouse cursor shows while playing a level.")
        .comboOpt("mode", "Cursor", { "Always visible", "Hidden while playing" }, 0)
        .onChange([](Hack&) { s_last = -1; });
}

class $modify(LevelCursorLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!s_hack) return;
        bool show = s_hack->optNum("mode") == 0 || !isPlaying(this) || gui::isOpen();
        int state = show ? 1 : 0;
        // GD changes it on its own (pause, respawn): re-apply now and then
        static int frames = 0;
        if (state == s_last && ++frames < 30) return;
        frames = 0;
        s_last = state;
        CCEGLView::get()->showCursor(show);
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        if (s_hack) CCEGLView::get()->showCursor(true);
        s_last = 1;
    }

    void onQuit() {
        if (s_hack) CCEGLView::get()->showCursor(true);
        s_last = -1;
        PlayLayer::onQuit();
    }
};
