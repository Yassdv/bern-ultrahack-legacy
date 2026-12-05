// Accurate Save: every editor save is also written to disk right away (CCLocalLevels.dat),
// so a crash never loses the level. GD normally writes it only when the game closes.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorPauseLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.accurate-save");

$execute {
    Registry::toggle("creator.accurate-save", "Accurate Save", cat::Creator)
        .desc("Writes your levels to disk on every save, so nothing is lost if the game crashes.");
}

class $modify(AccurateSavePause, EditorPauseLayer) {
    void saveLevel() {
        EditorPauseLayer::saveLevel();
        if (s_hack) LocalLevelManager::sharedState()->save();
    }
};
