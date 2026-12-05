// Removes object glow. Applies when the level loads.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-glow");

$execute {
    Registry::toggle("cosmetic.no-glow", "No Glow", cat::Cosmetic)
        .desc("Removes the glow around blocks. Re-enter the level to apply.");
}

class $modify(NoGlowPlayLayer, PlayLayer) {
    void addObject(GameObject* object) {
        if (s_hack && object) object->m_hasNoGlow = true;
        PlayLayer::addObject(object);
    }
};
