// Practice Bug Fix: checkpoints also remember the player's rotation and vertical speed,
// so respawning doesn't start with a wrong angle or velocity.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <unordered_map>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.practice-fix");

struct PlayerState {
    float rotation = 0.f;
    double yVelocity = 0.0;
};
struct CheckpointState {
    PlayerState p1, p2;
};
static std::unordered_map<CheckpointObject*, CheckpointState> s_states;

static PlayerState capture(PlayerObject* player) {
    if (!player) return {};
    return { player->getRotation(), player->m_yVelocity };
}

static void restore(PlayerObject* player, PlayerState const& state) {
    if (!player) return;
    player->setRotation(state.rotation);
    player->m_yVelocity = state.yVelocity;
}

$execute {
    Registry::toggle("level.practice-fix", "Practice Bug Fix", cat::Level)
        .desc("Checkpoints also save the player's rotation and vertical speed.");
}

class $modify(PracticeFixPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_states.clear();
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    // createCheckpoint, not storeCheckpoint: Checkpoint Limit Bypass replaces storeCheckpoint
    CheckpointObject* createCheckpoint() {
        auto checkpoint = PlayLayer::createCheckpoint();
        if (checkpoint) s_states[checkpoint] = { capture(m_player1), capture(m_player2) };
        return checkpoint;
    }

    void loadFromCheckpoint(CheckpointObject* checkpoint) {
        PlayLayer::loadFromCheckpoint(checkpoint);
        if (!s_hack) return;
        auto it = s_states.find(checkpoint);
        if (it == s_states.end()) return;
        restore(m_player1, it->second.p1);
        restore(m_player2, it->second.p2);
    }

    void removeAllCheckpoints() {
        PlayLayer::removeAllCheckpoints();
        s_states.clear();
    }

    void onQuit() {
        s_states.clear();
        PlayLayer::onQuit();
    }
};
