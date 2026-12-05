// Orb size: how big orbs look (cosmetic) and how big their hitbox is (cheat, Safe Mode).
// The look is the render scale GD gives each orb (the one orbs pulse with), times our factor. It is checked on
// every frame for every orb of the level, so nothing GD does (pulse, No Pulse, respawn, objects coming on screen)
// can bring an orb back to its normal size.
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameObject.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>
#include <unordered_map>
#include <vector>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.orb-size");
static float s_visual = 1.f;
static float s_hitbox = 1.f;
static bool s_inLevel = false;
// real radius of the orbs whose hitbox we changed
static std::unordered_map<GameObject*, float> s_radius;

// GD's own render scale for an orb, and the one we gave it
struct OrbScale {
    float baseX = 1.f, baseY = 1.f;
    float setX = 1.f, setY = 1.f;
};
static std::vector<GameObject*> s_orbs; // every orb of the level (objects live until the level is left)
static std::unordered_map<GameObject*, OrbScale> s_scales;

static bool isOrb(GameObject* obj) {
    switch (obj->m_objectType) {
        case GameObjectType::YellowJumpRing: case GameObjectType::PinkJumpRing: case GameObjectType::GravityRing:
        case GameObjectType::GreenRing: case GameObjectType::DropRing: case GameObjectType::RedJumpRing:
        case GameObjectType::CustomRing: case GameObjectType::DashRing: case GameObjectType::GravityDashRing:
        case GameObjectType::SpiderOrb: case GameObjectType::TeleportOrb:
            return true;
        default:
            return false;
    }
}

// Puts our factor on top of whatever render scale GD gave the orb since the last frame.
static void applyVisual() {
    for (auto obj : s_orbs) {
        float curX = obj->getRScaleX(), curY = obj->getRScaleY();
        auto [it, added] = s_scales.try_emplace(obj);
        auto& sc = it->second;
        // GD changed it (pulse, reset, activation): that is the new base
        if (added || std::abs(curX - sc.setX) > 1e-4f || std::abs(curY - sc.setY) > 1e-4f) {
            sc.baseX = curX;
            sc.baseY = curY;
        }
        float x = sc.baseX * s_visual, y = sc.baseY * s_visual;
        if (x != curX) obj->setRScaleX(x);
        if (y != curY) obj->setRScaleY(y);
        sc.setX = obj->getRScaleX();
        sc.setY = obj->getRScaleY();
    }
}

static void refresh() {
    bool on = static_cast<bool>(s_hack);
    s_visual = on ? s_hack->optNum("visual") : 1.f;
    // the hitbox is a cheat option: only used when cheats are allowed (Safe Mode then protects the attempt)
    s_hitbox = on && safe::cheatsPermitted() ? s_hack->optNum("hitbox") : 1.f;

    auto pl = PlayLayer::get();
    if (!s_inLevel || !pl || !pl->m_objects) return;
    for (auto obj : CCArrayExt<GameObject*>(pl->m_objects)) {
        if (!obj || !isOrb(obj)) continue;
        auto it = s_radius.find(obj);
        float radius = it != s_radius.end() ? it->second : obj->m_objectRadius;
        if (s_hitbox != 1.f) s_radius[obj] = radius;
        else if (it != s_radius.end()) s_radius.erase(it);
        obj->m_objectRadius = radius * s_hitbox;
        obj->setObjectRectDirty(true);
        obj->setOrientedRectDirty(true);
    }
    applyVisual();
}

$execute {
    Registry::toggle("level.orb-size", "Orb Size", cat::Level)
        .desc("Changes how big orbs look, in every level. The hitbox size is a cheat and turns Safe Mode on.")
        .floatOpt("visual", "Visual size", 1.f, 0.25f, 3.f, "%.2fx")
        .floatOpt("hitbox", "Hitbox size (cheat)", 1.f, 0.25f, 3.f, "%.2fx", true)
        .onChange([](Hack&) { refresh(); });
}

class $modify(OrbSizeGameObject, GameObject) {
    CCRect getObjectRect(float width, float height) {
        if (!s_inLevel || s_hitbox == 1.f || !isOrb(this)) return GameObject::getObjectRect(width, height);
        return GameObject::getObjectRect(width * s_hitbox, height * s_hitbox);
    }
};

class $modify(OrbSizePlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        // objects of the previous level are gone
        s_radius.clear();
        s_orbs.clear();
        s_scales.clear();
        s_inLevel = true;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (object && isOrb(object)) s_orbs.push_back(object);
    }

    // after GD's own scale changes of this frame, before drawing
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (s_visual != 1.f || !s_scales.empty()) applyVisual();
    }

    // every object exists only once the level finished loading
    void createObjectsFromSetupFinished() {
        PlayLayer::createObjectsFromSetupFinished();
        refresh();
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        refresh();
    }

    void onQuit() {
        s_radius.clear();
        s_orbs.clear();
        s_scales.clear();
        s_inLevel = false;
        PlayLayer::onQuit();
    }
};
