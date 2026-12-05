// No Pulse: objects stop pulsing with the music (like the editor's "No Audio Scale" on everything).
// Applies when the level loads.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-pulse");

$execute {
    Registry::toggle("cosmetic.no-pulse", "No Pulse", cat::Cosmetic)
        .desc("Orbs, pads and other objects no longer pulse with the music. Applies on the next level load.");
}

class $modify(NoPulsePlayLayer, PlayLayer) {
    void addObject(GameObject* object) {
        if (s_hack && object) object->m_hasNoAudioScale = true;
        PlayLayer::addObject(object);
    }
};
