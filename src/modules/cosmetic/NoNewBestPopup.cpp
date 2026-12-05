// No "New Best" popup when you beat your record.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-new-best-popup");

$execute {
    Registry::toggle("cosmetic.no-new-best-popup", "No New Best Popup", cat::Cosmetic)
        .desc("Hides the New Best popup. Your best is still saved.");
}

class $modify(NoNewBestPlayLayer, PlayLayer) {
    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if (s_hack) return;
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }
};
