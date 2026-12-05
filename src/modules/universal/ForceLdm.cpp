// Force Low Detail Mode: every level loads in LDM when it has one. More FPS on big levels.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.force-ldm");

$execute {
    Registry::toggle("universal.force-ldm", "Force Low Detail Mode", cat::Universal)
        .desc("Plays every level in Low Detail Mode (for levels that have one). Same as GD's own LDM toggle.");
}

class $modify(ForceLdmLayer, PlayLayer) {
    struct Fields {
        bool changed = false;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        // objects load over several frames, so the flag stays until we leave the level
        if (s_hack && level && !level->m_lowDetailModeToggled) {
            level->m_lowDetailModeToggled = true;
            if (!PlayLayer::init(level, useReplay, dontCreateObjects)) {
                level->m_lowDetailModeToggled = false;
                return false;
            }
            m_fields->changed = true;
            return true;
        }
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void onQuit() {
        if (m_fields->changed && m_level) m_level->m_lowDetailModeToggled = false;
        PlayLayer::onQuit();
    }
};
