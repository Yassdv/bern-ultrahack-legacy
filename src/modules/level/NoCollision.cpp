// No Collision: the player ignores every object (falls through the floor, passes walls and spikes).
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.no-collision");

$execute {
    Registry::toggle("level.no-collision", "No Collision", cat::Level).cheat()
        .desc("The player goes through the object types picked below. With all of them on, "
              "the ground is ignored too. Turns Safe Mode on.")
        .toggleOpt("hazards", "Hazards", true)
        .toggleOpt("solids", "Solids", true)
        .toggleOpt("slopes", "Slopes", true)
        .toggleOpt("specials", "Specials (orbs, pads, portals, coins...)", true);
}

static bool allTypes() {
    return s_hack->optBool("hazards") && s_hack->optBool("solids") && s_hack->optBool("slopes")
        && s_hack->optBool("specials");
}

static bool ignored(GameObject* object) {
    switch (object->m_objectType) {
        case GameObjectType::Hazard:
        case GameObjectType::AnimatedHazard:
            return s_hack->optBool("hazards");
        case GameObjectType::Solid:
        case GameObjectType::Breakable:
            return s_hack->optBool("solids");
        case GameObjectType::Slope:
            return s_hack->optBool("slopes");
        case GameObjectType::Decoration:
            return false;
        default:
            return s_hack->optBool("specials");
    }
}

class $modify(NoCollisionLayer, GJBaseGameLayer) {
    int checkCollisions(PlayerObject* player, float dt, bool ignoreDamage) {
        if (s_hack && isPlayLayer(this) && allTypes()) return 0;
        return GJBaseGameLayer::checkCollisions(player, dt, ignoreDamage);
    }

    // only some types: hand GD the objects it may still touch
    void collisionCheckObjects(PlayerObject* player, gd::vector<GameObject*>* objects, int count, float dt) {
        if (!s_hack || !objects || !isPlayLayer(this)) {
            return GJBaseGameLayer::collisionCheckObjects(player, objects, count, dt);
        }
        static gd::vector<GameObject*> kept;
        kept.clear();
        int limit = std::min(count, static_cast<int>(objects->size()));
        for (int i = 0; i < limit; ++i) {
            auto object = (*objects)[i];
            if (object && !ignored(object)) kept.push_back(object);
        }
        GJBaseGameLayer::collisionCheckObjects(player, &kept, static_cast<int>(kept.size()), dt);
    }
};
