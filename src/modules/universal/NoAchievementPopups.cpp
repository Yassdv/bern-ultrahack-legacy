// No Achievement Popups: no achievement banner sliding in while you play.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/AchievementNotifier.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.no-achievements");

$execute {
    Registry::toggle("universal.no-achievements", "No Achievement Popups", cat::Universal)
        .desc("Hides achievement banners during levels (they still unlock).")
        .toggleOpt("everywhere", "Also outside levels", false);
}

class $modify(QuietAchievementNotifier, AchievementNotifier) {
    void showNextAchievement() {
        if (s_hack && (PlayLayer::get() || s_hack->optBool("everywhere"))) return;
        AchievementNotifier::showNextAchievement();
    }
};
