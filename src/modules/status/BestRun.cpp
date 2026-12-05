// Longest run of the session on this level, e.g. "Best Run: 23-67%".
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static float s_start = 0.f;
static float s_bestFrom = 0.f, s_bestTo = 0.f;
static bool s_ended = false;

static void endRun(float to) {
    if (s_ended) return;
    s_ended = true;
    if (to - s_start > s_bestTo - s_bestFrom) {
        s_bestFrom = s_start;
        s_bestTo = to;
    }
}

$execute {
    status::addItem("status.best-run", "Best Run", 20, status::TopLeft, "Best Run: {}", [](PlayLayer*) -> std::string {
        if (s_bestTo <= 0.f) return "";
        return fmt::format("{:.0f}-{:.0f}%", s_bestFrom, s_bestTo);
    }).desc("Longest run since you entered the level (start% to death%).");
}

class $modify(BestRunPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_bestFrom = s_bestTo = s_start = 0.f;
        s_ended = false;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        s_start = this->getCurrentPercent();
        s_ended = false;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        // the anticheat spike and noclip both call this without killing the player
        if (player && player->m_isDead) endRun(this->getCurrentPercent());
    }

    void levelComplete() {
        endRun(100.f);
        PlayLayer::levelComplete();
    }
};
