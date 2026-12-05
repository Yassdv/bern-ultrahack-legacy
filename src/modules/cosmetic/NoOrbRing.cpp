// No ring around orbs when you click them.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/RingObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-orb-ring");

$execute {
    Registry::toggle("cosmetic.no-orb-ring", "No Orb Ring", cat::Cosmetic)
        .desc("Removes the ring effect when an orb is used.");
}

class $modify(NoOrbRingObject, RingObject) {
    void spawnCircle() {
        if (s_hack && PlayLayer::get()) return;
        RingObject::spawnCircle();
    }
};
