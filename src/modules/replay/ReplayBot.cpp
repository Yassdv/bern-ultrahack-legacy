// Replay bot: records every button change with its physics tick, and plays it back on the same ticks.
// Same ticks + same inputs = same run, whatever the frame rate.
#include "Replay.hpp"
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;
using namespace bern;

static HackRef s_record("replay.record");
static HackRef s_play("replay.play");
static HackRef s_options("replay.options");
static size_t s_next = 0;       // next input to play
static uint32_t s_minFrame = 0; // inputs recorded during a respawn go after the checkpoint tick

namespace bern::replay {
    bool recording() { return static_cast<bool>(s_record); }
    bool playing() { return static_cast<bool>(s_play); }
    size_t nextInput() { return s_next; }
}

static bool option(char const* key) {
    return !s_options.get() || s_options->optBool(key);
}

static void checkTps() {
    auto& replay = replay::current();
    if (replay.inputs.empty() || !option("tps")) return;
    if (std::abs(replay.framerate - replay::tickRate()) > 0.5f) {
        Notification::create(fmt::format("Replay made at {:.0f} TPS, you are at {:.0f} TPS",
            replay.framerate, replay::tickRate()), NotificationIcon::Warning)->show();
    }
}

static void restartForPlayback() {
    if (!option("restart")) return;
    if (auto pl = PlayLayer::get()) pl->resetLevelFromStart();
}

$execute {
    Registry::toggle("replay.record", "Record", cat::Replay).cheat()
        .desc("Records your inputs tick by tick. Restart the level to record from the start. "
              "Practice checkpoints are supported. Turns Safe Mode on.")
        .onChange([](Hack& hack) {
            if (!hack.enabled) return;
            if (auto play = Registry::find("replay.play"); play && play->enabled) Registry::setEnabled(*play, false);
        });
    Registry::toggle("replay.play", "Play", cat::Replay).cheat()
        .desc("Plays the loaded replay. Turns Safe Mode on.")
        .onChange([](Hack& hack) {
            if (!hack.enabled) return;
            if (auto rec = Registry::find("replay.record"); rec && rec->enabled) Registry::setEnabled(*rec, false);
            if (replay::current().inputs.empty()) {
                Notification::create("The replay is empty: load or record one first", NotificationIcon::Warning)->show();
            }
            checkTps();
            restartForPlayback();
        });
    Registry::custom("replay.options", "Gameplay Options", cat::Replay, {})
        .desc("How the bot behaves while playing.")
        .toggleOpt("ignore", "Ignore your clicks while playing", true)
        .toggleOpt("seed", "Use the replay's random seed", true)
        .toggleOpt("restart", "Restart the level when Play is turned on", true)
        .toggleOpt("tps", "Warn when the TPS differs from the replay", true);
}

// last recorded state of a button
static bool isHeld(replay::Replay const& replay, uint8_t button, bool player2) {
    for (auto it = replay.inputs.rbegin(); it != replay.inputs.rend(); ++it) {
        if (it->button == button && it->player2 == player2) return it->down;
    }
    return false;
}

class $modify(ReplayPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        s_next = 0;
        s_minFrame = 0;
        auto& replay = replay::current();
        if (s_play && replay.levelId != 0 && replay.levelId != static_cast<uint32_t>(level->m_levelID.value())) {
            Notification::create("This replay was recorded on another level", NotificationIcon::Warning)->show();
        }
        if (s_play) checkTps();
        return true;
    }

    void resetLevel() {
        auto& replay = replay::current();
        bool fromStart = !m_checkpointArray || m_checkpointArray->count() == 0;

        // before the reset, so inputs GD sends while respawning are kept
        if (s_record) {
            if (fromStart) {
                replay.clear();
                s_minFrame = 0;
            } else {
                auto cp = static_cast<CheckpointObject*>(m_checkpointArray->lastObject());
                uint32_t frame = cp->m_gameState.m_currentProgress;
                replay.trimAfter(frame);
                s_minFrame = frame + 1;
                // buttons held before dying are released on respawn
                for (bool p2 : { false, true }) {
                    for (uint8_t button = 1; button <= 3; ++button) {
                        if (isHeld(replay, button, p2)) replay.addFirst({ s_minFrame, button, p2, false });
                    }
                }
            }
        }

        PlayLayer::resetLevel();

        if (s_record && fromStart) {
            replay.levelName = m_level->m_levelName;
            replay.levelId = static_cast<uint32_t>(m_level->m_levelID.value());
            replay.framerate = replay::tickRate();
            replay.seed = static_cast<int64_t>(m_randomSeed);
        }

        if (s_play) {
            if (fromStart) {
                s_next = 0;
                if (option("seed")) {
                    m_randomSeed = static_cast<uint64_t>(replay.seed);
                    GameToolbox::fast_srand(m_randomSeed);
                }
            } else {
                uint32_t frame = m_gameState.m_currentProgress;
                auto it = std::upper_bound(replay.inputs.begin(), replay.inputs.end(), frame,
                    [](uint32_t f, replay::Input const& i) { return f < i.frame; });
                s_next = static_cast<size_t>(it - replay.inputs.begin());
            }
        }
    }

    void levelComplete() {
        if (s_record) replay::current().duration = static_cast<float>(m_gameState.m_levelTime);
        PlayLayer::levelComplete();
    }
};

class $modify(ReplayGameLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        // first, so blocked clicks never reach the other hooks (CPS counter, clicker...)
        (void) self.setHookPriorityPre("GJBaseGameLayer::handleButton", Priority::First);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        if (s_play && option("ignore") && isPlayLayer(this) && bern::input::current() != bern::input::Source::Bot) return;
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
        if (!s_play || !isPlayLayer(this)) return;

        auto& inputs = replay::current().inputs;
        uint32_t frame = m_gameState.m_currentProgress;
        while (s_next < inputs.size() && inputs[s_next].frame <= frame) {
            auto const& i = inputs[s_next++];
            bern::input::press(this, bern::input::Source::Bot, i.down, i.button, !i.player2);
        }
    }
};

// innermost, so only clicks that really reach the game are recorded
class $modify(ReplayRecordLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        (void) self.setHookPriorityPre("GJBaseGameLayer::handleButton", Priority::Last);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (!s_record || button < 1 || button > 3 || !isPlayLayer(this)) return;
        bool realPlayer1 = !m_levelSettings->m_twoPlayerMode || isPlayer1 || !m_gameState.m_isDualMode;
        uint32_t frame = std::max<uint32_t>(m_gameState.m_currentProgress, s_minFrame);
        replay::current().add({ frame, static_cast<uint8_t>(button), !realPlayer1, down });
    }
};
