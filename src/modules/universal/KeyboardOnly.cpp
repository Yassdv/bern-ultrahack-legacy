// Keyboard Only: mouse clicks don't reach the level while you play (no accidental jumps).
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <imgui.h>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.keyboard-only");

$execute {
    Registry::toggle("universal.keyboard-only", "Keyboard Only", cat::Universal)
        .desc("Left clicks are ignored while playing a level (pause with Esc). The menu still works.");
}

namespace bern::keyboardOnly {
    // also used by Click Between Frames
    bool blocksMouse() {
        // the level complete screen (Retry / Exit) and popups need the mouse
        if (!s_hack || !isPlaying(PlayLayer::get())) return false;
        return !(ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse);
    }
}

$on_mod(Loaded) {
    MouseInputEvent().listen([](MouseInputData& data) -> bool {
        // only presses: a release blocked after a click on Resume would leave the touch stuck
        return data.button == MouseInputData::Button::Left && data.action == MouseInputData::Action::Press
            && keyboardOnly::blocksMouse();
    }, -50).leak();
}
