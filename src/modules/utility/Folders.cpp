// Resources / AppData: open the game's Resources folder or its save folder.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.resources", "Resources", cat::Utility, [] {
        file::openFolder(dirs::getGameDir() / "Resources");
    }).desc("Opens the game's Resources folder (textures, sounds).");
    Registry::button("utility.appdata", "AppData", cat::Utility, [] {
        file::openFolder(dirs::getSaveDir());
    }).desc("Opens the folder with your save files.");
}
