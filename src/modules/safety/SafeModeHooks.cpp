// Safe Mode: while a cheat is (or was, this attempt) active, nothing is saved.
// We reuse GD's own "test mode" (start position) path, which already skips
// saving progress, completions, coins and leaderboard data.
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJGameLevel.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    safe::registerHacks();
}

class $modify(SafePlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        safe::onAttemptStart();
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        safe::onAttemptStart();
    }

    void levelComplete() {
        safe::setCompletionProtected(safe::shouldProtect());
        if (!safe::shouldProtect()) return PlayLayer::levelComplete();
        bool old = m_isTestMode;
        m_isTestMode = true;
        PlayLayer::levelComplete();
        m_isTestMode = old;
        safe::notifyBlocked();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (!safe::shouldProtect()) return PlayLayer::destroyPlayer(player, object);
        // keeps the new-best percentage from being stored
        bool old = m_isTestMode;
        m_isTestMode = true;
        PlayLayer::destroyPlayer(player, object);
        m_isTestMode = old;
    }

    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if (safe::shouldProtect()) return;
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }
};

// Second line of defence in case something else tries to store progress.
class $modify(SafeGJGameLevel, GJGameLevel) {
    void savePercentage(int percent, bool isPracticeMode, int clicks, int attempts, bool isChkValid) {
        if (PlayLayer::get() && safe::shouldProtect()) {
            safe::notifyBlocked();
            return;
        }
        GJGameLevel::savePercentage(percent, isPracticeMode, clicks, attempts, isChkValid);
    }
};

class $modify(SafeGameStatsManager, GameStatsManager) {
    void incrementStat(char const* key, int amount) {
        if (PlayLayer::get() && safe::shouldProtect()) return;
        GameStatsManager::incrementStat(key, amount);
    }
};

class $modify(SafeGameManager, GameManager) {
    void reportAchievementWithID(char const* key, int percent, bool dontNotify) {
        if (PlayLayer::get() && safe::shouldProtect()) return;
        GameManager::reportAchievementWithID(key, percent, dontNotify);
    }
};
