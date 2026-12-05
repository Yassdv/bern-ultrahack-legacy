// Hides the expanding circle waves (orbs, portals, pads, coins...).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCCircleWave.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-circle-effect");

$execute {
    Registry::toggle("cosmetic.no-circle-effect", "No Circle Effect", cat::Cosmetic)
        .desc("Hides every circle wave effect in levels.");
}

class $modify(NoCircleWave, CCCircleWave) {
    void draw() {
        if (s_hack && PlayLayer::get()) return;
        CCCircleWave::draw();
    }
};
