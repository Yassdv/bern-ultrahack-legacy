// The attempt counter shows every attempt ever made on the level, not just this session.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.show-total-attempts");

$execute {
    Registry::toggle("cosmetic.show-total-attempts", "Show Total Attempts", cat::Cosmetic)
        .desc("The attempt label counts every attempt on this level, not just this session.");
}

class $modify(TotalAttemptsPlayLayer, PlayLayer) {
    void updateAttempts() {
        PlayLayer::updateAttempts();
        if (!s_hack || !m_attemptLabel || !m_level) return;
        m_attemptLabel->setString(fmt::format("Attempt {}", m_level->m_attempts.value()).c_str());
    }
};
