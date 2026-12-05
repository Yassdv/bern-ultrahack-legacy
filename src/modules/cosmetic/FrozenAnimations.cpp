// Frozen Animations: animated and auto-rotating objects (monsters, saws...) stand still.
// Applies when the level loads.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.frozen-animations");

$execute {
    Registry::toggle("cosmetic.frozen-animations", "Frozen Animations", cat::Cosmetic)
        .desc("Animated and spinning decorations stop moving. Applies on the next level load.");
}

class $modify(FrozenAnimationsPlayLayer, PlayLayer) {
    void addObject(GameObject* object) {
        if (s_hack) {
            if (auto enhanced = typeinfo_cast<EnhancedGameObject*>(object)) {
                enhanced->m_animationSpeed = 0.f;
                enhanced->m_rotationAnimationSpeed = 0.f;
            }
        }
        PlayLayer::addObject(object);
    }
};
