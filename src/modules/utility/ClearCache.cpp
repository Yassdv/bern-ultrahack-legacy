// Free Texture Memory: unloads every texture nothing is using right now.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.clear-cache", "Free Texture Memory", cat::Utility, [] {
        CCTextureCache::get()->removeUnusedTextures();
        Notification::create("Unused textures unloaded", NotificationIcon::Success)->show();
    }).desc("Unloads the textures nothing uses right now. Handy after long sessions.");
}
