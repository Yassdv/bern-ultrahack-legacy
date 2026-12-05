// Turns shader triggers off (blur, glitch, shockwave...). Also a good FPS boost.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/ShaderLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-shaders");

$execute {
    Registry::toggle("cosmetic.no-shaders", "No Shaders", cat::Cosmetic)
        .desc("Disables shader effects (blur, glitch, shockwave, chromatic...).");
}

class $modify(NoShadersLayer, ShaderLayer) {
    void performCalculations() {
        if (s_hack && PlayLayer::get()) m_state.m_usesShaders = false;
        ShaderLayer::performCalculations();
    }
};
