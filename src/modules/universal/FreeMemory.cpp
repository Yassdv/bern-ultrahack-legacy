// Free Memory on Exit: unloads the textures a level used when you leave it.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.free-memory");

$execute {
    Registry::toggle("universal.free-memory", "Free Memory on Exit", cat::Universal)
        .desc("Unloads unused textures after leaving a level. Lower RAM use, slightly longer next load.");
}

class $modify(FreeMemoryLayer, PlayLayer) {
    void onQuit() {
        PlayLayer::onQuit();
        if (!s_hack) return;
        // once the level is really gone
        queueInMainThread([] { CCTextureCache::get()->removeUnusedTextures(); });
    }
};
