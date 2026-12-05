// Hitbox Multiplier: bigger or smaller hitboxes for the player, solids and hazards. Applied each attempt.
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.hitbox-multiplier");
static float s_player = 1.f, s_solid = 1.f, s_hazard = 1.f;
static PlayLayer* s_layer = nullptr;

$execute {
    Registry::toggle("level.hitbox-multiplier", "Hitbox Multiplier", cat::Level).cheat()
        .desc("Scales hitboxes. Turns Safe Mode on. Applies from the next attempt.")
        .floatOpt("player", "Player", 1.f, 0.1f, 3.f, "%.2fx")
        .floatOpt("solid", "Solids", 1.f, 0.1f, 3.f, "%.2fx")
        .floatOpt("hazard", "Hazards", 1.f, 0.1f, 3.f, "%.2fx");
}

static float multiplier(GameObject* obj) {
    if (s_layer && (obj == s_layer->m_player1 || obj == s_layer->m_player2)) return s_player;
    switch (obj->m_objectType) {
        case GameObjectType::Solid: case GameObjectType::Slope: return s_solid;
        case GameObjectType::Hazard: case GameObjectType::AnimatedHazard: return s_hazard;
        default: return 1.f;
    }
}

class $modify(HitboxMultGameObject, GameObject) {
    CCRect getObjectRect(float width, float height) {
        if (!s_layer) return GameObject::getObjectRect(width, height);
        float mult = multiplier(this);
        return GameObject::getObjectRect(width * mult, height * mult);
    }
};

class $modify(HitboxMultPlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        bool on = static_cast<bool>(s_hack);
        bool wasOn = s_layer != nullptr;
        s_player = on ? s_hack->optNum("player") : 1.f;
        s_solid = on ? s_hack->optNum("solid") : 1.f;
        s_hazard = on ? s_hack->optNum("hazard") : 1.f;
        s_layer = on ? this : nullptr;
        if (!on && !wasOn) return;
        // cached rects must be recomputed with the new sizes
        for (auto obj : CCArrayExt<GameObject*>(m_objects)) {
            if (obj) obj->setObjectRectDirty(true);
        }
        for (auto player : { m_player1, m_player2 }) {
            if (player) player->setObjectRectDirty(true);
        }
    }

    void onQuit() {
        s_layer = nullptr;
        PlayLayer::onQuit();
    }
};
