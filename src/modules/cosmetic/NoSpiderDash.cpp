// Removes the spider teleport trail.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-spider-dash");

$execute {
    Registry::toggle("cosmetic.no-spider-dash", "No Spider Dash", cat::Cosmetic)
        .desc("Removes the spider teleport trail.");
}

class $modify(NoSpiderDashHook, PlayerObject) {
    void playSpiderDashEffect(CCPoint from, CCPoint to) {
        if (!s_hack || !isLevelPlayer(this)) return PlayerObject::playSpiderDashEffect(from, to);
        // keep whatever bookkeeping the call does, just without the visuals
        bool effects = m_playEffects;
        m_playEffects = false;
        PlayerObject::playSpiderDashEffect(from, to);
        m_playEffects = effects;
    }
};
