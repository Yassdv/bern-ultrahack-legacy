// Uncomplete Level: clears the saved normal and practice percentage of the current level.
#include "LevelButtons.hpp"
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static void uncomplete() {
    auto level = currentLevel();
    if (!level) {
        Notification::create("Open a level first", NotificationIcon::Error)->show();
        return;
    }
    createQuickPopup("Uncomplete Level",
        fmt::format("Reset your progress on <cy>{}</c>? This can't be undone.", std::string(level->m_levelName)),
        "Cancel", "Reset", [level = Ref(level)](FLAlertLayer*, bool yes) {
            if (!yes) return;
            level->m_normalPercent = 0;
            level->m_practicePercent = 0;
            level->m_newNormalPercent2 = 0;
            GameManager::get()->save();
            Notification::create("Level progress reset", NotificationIcon::Success)->show();
        });
}

$execute {
    Registry::button("utility.uncomplete", "Uncomplete Level", cat::Utility, uncomplete)
        .desc("Resets the saved percentage of the level you're on (asks first). Stars and coins already earned stay.");
}
