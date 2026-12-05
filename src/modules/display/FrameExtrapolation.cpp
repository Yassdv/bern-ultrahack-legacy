// Frame Extrapolation: when the frame rate is higher than the physics rate, frames between two ticks
// show the players and the camera where they will be, instead of repeating the last tick.
// Visual only: the real positions are put back before the next physics tick.
#include <core/Registry.hpp>
#include <modules/replay/Replay.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("display.frame-extrapolation");

namespace {
    // A node moved for display, and where it really is.
    struct Shift {
        CCNode* node = nullptr;
        CCPoint real, shown;
        bool sprite = false;
    };

    struct Track {
        CCPoint last;     // position after the last frame's ticks
        CCPoint perTick;  // movement per physics tick
        bool hasLast = false;
    };

    Shift s_shifts[3]; // player 1, player 2, object layer
    Track s_tracks[3];
    double s_ahead = 0.0; // time since the last tick, in seconds
}

$execute {
    Registry::toggle("display.frame-extrapolation", "Frame Extrapolation", cat::Display)
        .desc("Smoother movement when your FPS is higher than the physics TPS: frames between two ticks "
              "show the player and the camera ahead in time. Visual only.");
}

// Sets only the drawn position: PlayerObject's own setter would also move the physics position.
static void setShown(CCNode* node, bool sprite, CCPoint const& pos) {
    if (sprite) static_cast<CCSprite*>(node)->CCSprite::setPosition(pos);
    else node->CCNode::setPosition(pos);
}

// Moves the nodes back to their real position (if nothing else moved them meanwhile).
static void restore() {
    for (auto& shift : s_shifts) {
        if (shift.node && shift.node->getPosition() == shift.shown) setShown(shift.node, shift.sprite, shift.real);
        shift.node = nullptr;
    }
}

static void resetTracking() {
    restore();
    for (auto& track : s_tracks) track = {};
    s_ahead = 0.0;
}

static void shiftNode(int i, CCNode* node, bool sprite, unsigned ticks, float fraction) {
    auto& track = s_tracks[i];
    if (!node) {
        track = {};
        return;
    }
    auto pos = node->getPosition();
    if (ticks > 0) {
        if (track.hasLast) {
            auto step = (pos - track.last) / static_cast<float>(ticks);
            // a jump (respawn, teleport portal) is not movement
            track.perTick = step.getLength() > 60.f ? CCPoint{ 0.f, 0.f } : step;
        }
        track.last = pos;
        track.hasLast = true;
    }
    if (!track.hasLast) return;
    setShown(node, sprite, pos + track.perTick * fraction);
    s_shifts[i] = { node, pos, node->getPosition(), sprite };
}

class $modify(ExtrapolationGameLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        // inside Speedhack (so dt is the scaled one), outside Physics TPS and the other tick hooks
        (void) self.setHookPriorityPre("GJBaseGameLayer::update", Priority::VeryEarly + 1);
    }

    void update(float dt) {
        if (!isPlayLayer(this)) return GJBaseGameLayer::update(dt);
        restore();
        unsigned before = m_gameState.m_currentProgress;
        GJBaseGameLayer::update(dt);
        if (!s_hack) {
            resetTracking();
            return;
        }

        unsigned after = m_gameState.m_currentProgress;
        if (after < before) { // the level was reset during the frame
            resetTracking();
            return;
        }
        unsigned ticks = after - before;
        double tick = 1.0 / replay::tickRate();
        s_ahead = std::clamp(s_ahead + dt - ticks * tick, -tick, tick);
        float fraction = static_cast<float>(s_ahead / tick);

        bool p1Alive = m_player1 && !m_player1->m_isDead;
        shiftNode(0, p1Alive ? m_player1 : nullptr, true, ticks, fraction);
        bool p2Alive = m_gameState.m_isDualMode && m_player2 && !m_player2->m_isDead;
        shiftNode(1, p2Alive ? m_player2 : nullptr, true, ticks, fraction);
        // the object layer moves opposite to the camera; freeze it with the player when dead
        shiftNode(2, p1Alive ? m_objectLayer : nullptr, false, ticks, fraction);
    }
};

class $modify(ExtrapolationPlayLayer, PlayLayer) {
    void resetLevel() {
        resetTracking();
        PlayLayer::resetLevel();
    }

    // practice checkpoints must save the real positions
    CheckpointObject* createCheckpoint() {
        restore();
        return PlayLayer::createCheckpoint();
    }

    void onQuit() {
        resetTracking();
        PlayLayer::onQuit();
    }
};
