// No Particles: hides particle systems in levels, all of them or effect by effect.
// GD makes each effect from a .plist file; its name tells which effect a particle system is.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCParticleSystem.hpp>
#include <Geode/modify/CCParticleSystemQuad.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/GameObject.hpp>
#include <algorithm>
#include <cctype>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-particles");

namespace {
    struct Effect {
        const char* key;   // option key
        const char* name;  // shown in the menu
        const char* match; // part of the .plist file name (lower case)
    };

    // checked in this order: the longer names first ("shipdrag" before "drag")
    constexpr Effect Effects[] = {
        { "swing-burst", "Swing Burst", "swing" },
        { "ship-drag", "Ship Drag", "shipdrag" },
        { "end-portal", "End Portal Effect", "endportal" },
        { "fireball", "Fireball Effect", "fireball" },
        { "firework", "Firework Effect", "firework" },
        { "boost", "Boost Effect", "boost" },
        { "bubble", "Bubble Effect", "bubble" },
        { "bump", "Bump Effect", "bump" },
        { "burst", "Burst Effect", "burst" },
        { "chest", "Chest Effects", "chest" },
        { "coin", "Coin Effect", "coin" },
        { "dash", "Dash Effect", "dash" },
        { "destroy", "Destroy Effect", "destroy" },
        { "drag", "Drag Effect", "drag" },
        { "explode", "Explode Effects", "explode" },
        { "glitter", "Glitter", "glitter" },
        { "key", "Key Effect", "key" },
        { "land", "Land Effect", "land" },
        { "portal", "Portal Effect", "portal" },
        { "ring", "Ring Effect", "ring" },
        { "speed", "Speed Effect", "speed" },
        { "star", "Star Effect", "star" },
    };
    constexpr int Other = static_cast<int>(std::size(Effects)); // custom / unknown particles
}

$execute {
    auto builder = Registry::toggle("cosmetic.no-particles", "No Particles", cat::Cosmetic)
        .desc("Hides particles while playing a level, effect by effect. Also a good FPS boost.");
    // option labels shown in alphabetical order
    std::vector<Effect const*> sorted;
    for (auto& effect : Effects) sorted.push_back(&effect);
    std::sort(sorted.begin(), sorted.end(), [](auto a, auto b) { return std::string_view(a->name) < b->name; });
    for (auto effect : sorted) builder.toggleOpt(effect->key, effect->name, true);
    builder.toggleOpt("other", "Other particles (level, custom)", true);
}

static int effectOf(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(), [](unsigned char c) { return std::tolower(c); });
    std::erase(name, '_');
    for (int i = 0; i < Other; ++i) {
        if (name.find(Effects[i].match) != std::string::npos) return i;
    }
    return Other;
}

// remember the effect of every particle system made from a file
class $modify(NoParticlesSystem, CCParticleSystem) {
    struct Fields {
        int effect = Other;
    };

    bool initWithFile(char const* plist, bool withoutTexture) {
        if (plist) m_fields->effect = effectOf(plist);
        return CCParticleSystem::initWithFile(plist, withoutTexture);
    }
};

static void tag(CCParticleSystem* system, char const* plist) {
    if (system && plist) static_cast<NoParticlesSystem*>(system)->m_fields->effect = effectOf(plist);
}

// GD keeps loaded effects in a cache and copies them without reading the file again
class $modify(NoParticlesGameLayer, GJBaseGameLayer) {
    CCParticleSystemQuad* createParticle(int objectType, char const* plist, int tag_, tCCPositionType positionType) {
        auto system = GJBaseGameLayer::createParticle(objectType, plist, tag_, positionType);
        tag(system, plist);
        return system;
    }

    CCParticleSystemQuad* spawnParticle(char const* plist, int zOrder, tCCPositionType positionType, CCPoint position) {
        auto system = GJBaseGameLayer::spawnParticle(plist, zOrder, positionType, position);
        tag(system, plist);
        return system;
    }
};

class $modify(NoParticlesObject, GameObject) {
    CCParticleSystemQuad* createAndAddParticle(int objectType, char const* plist, int tag_, tCCPositionType positionType) {
        auto system = GameObject::createAndAddParticle(objectType, plist, tag_, positionType);
        tag(system, plist);
        return system;
    }
};

class $modify(NoParticlesQuad, CCParticleSystemQuad) {
    void draw() {
        if (s_hack && PlayLayer::get()) {
            int effect = static_cast<NoParticlesSystem*>(static_cast<CCParticleSystem*>(this))->m_fields->effect;
            if (s_hack->optBool(effect == Other ? "other" : Effects[effect].key)) return;
        }
        CCParticleSystemQuad::draw();
    }
};
