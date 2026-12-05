// No Unfocus Pause: alt-tabbing out of a level doesn't pause it.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.no-unfocus-pause");

$execute {
    Registry::toggle("universal.no-unfocus-pause", "No Unfocus Pause", cat::Universal)
        .desc("The level keeps running when the game window loses focus.");
}

class $modify(NoUnfocusPauseLayer, PlayLayer) {
    void pauseGame(bool unfocused) {
        if (unfocused && s_hack) return;
        PlayLayer::pauseGame(unfocused);
    }
};
