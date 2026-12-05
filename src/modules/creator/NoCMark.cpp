// No C Mark: your uploaded level doesn't show the "copied" mark.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditLevelLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.no-c-mark");

$execute {
    Registry::toggle("creator.no-c-mark", "No C Mark", cat::Creator)
        .desc("Removes the copy mark (C) when you upload a level.");
}

class $modify(NoCMarkLayer, EditLevelLayer) {
    void onShare(CCObject* sender) {
        if (s_hack && m_level) m_level->m_originalLevel = 0;
        EditLevelLayer::onShare(sender);
    }
};
