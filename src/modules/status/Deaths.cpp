// Deaths on this level since you opened it.
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static int s_deaths = 0;

$execute {
    status::addItem("status.deaths", "Deaths", 35, status::TopLeft, "{} deaths", [](PlayLayer*) {
        return fmt::format("{}", s_deaths);
    }).desc("How many times you died on this level since you opened it.");
}

class $modify(DeathCountLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_deaths = 0;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool wasDead = player && player->m_isDead;
        PlayLayer::destroyPlayer(player, object);
        if (player && !wasDead && player->m_isDead) ++s_deaths;
    }
};
