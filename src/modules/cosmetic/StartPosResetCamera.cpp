// StartPos Reset Camera: starting from a start position puts the camera straight on the player,
// instead of sliding over from where it was.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.startpos-reset-camera");

$execute {
    Registry::toggle("cosmetic.startpos-reset-camera", "StartPos Reset Camera", cat::Cosmetic)
        .desc("Resets the camera when you start from a start position.");
}

class $modify(StartPosCameraLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        // a practice checkpoint respawn keeps GD's camera
        if (s_hack && m_startPosObject && !m_currentCheckpoint) this->resetCamera();
    }
};
