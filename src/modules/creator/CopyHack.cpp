// Copy Hack: any online level can be copied to your local levels (like a free copy).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.copy-hack");

$execute {
    Registry::toggle("creator.copy-hack", "Copy Hack", cat::Creator)
        .desc("Lets you copy any level to your created levels.");
}

class $modify(CopyHackInfo, LevelInfoLayer) {
    struct Fields {
        int password = 0;
        bool changed = false;
    };

    bool init(GJGameLevel* level, bool challenge) {
        if (s_hack && level) {
            m_fields->password = level->m_password.value();
            m_fields->changed = true;
            level->m_password = 1; // 1 = free copy
        }
        return LevelInfoLayer::init(level, challenge);
    }

    void restore() {
        if (!m_fields->changed || !m_level) return;
        m_level->m_password = m_fields->password;
        m_fields->changed = false;
    }

    void onBack(CCObject* sender) {
        restore();
        LevelInfoLayer::onBack(sender);
    }

    void confirmClone(CCObject* sender) {
        // the copy keeps "free copy"; the original level gets its real password back
        LevelInfoLayer::confirmClone(sender);
        restore();
    }
};
