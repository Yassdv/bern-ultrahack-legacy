// Random Seed: random triggers give the same results every attempt.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.random-seed");

$execute {
    Registry::toggle("level.random-seed", "Random Seed", cat::Level).cheat()
        .desc("Uses a fixed seed so random triggers behave the same every attempt. Turns Safe Mode on.")
        .intOpt("seed", "Seed", 1, 0, 999999);
}

class $modify(RandomSeedPlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        if (!s_hack) return;
        auto seed = static_cast<uint64_t>(s_hack->optNum("seed"));
        m_randomSeed = seed;
        GameToolbox::fast_srand(seed);
    }
};
