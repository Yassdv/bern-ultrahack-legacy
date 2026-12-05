// Click Between Frames: every click and key keeps the exact time it happened (Geode's raw input timestamps),
// instead of all landing on the first physics tick of the next frame.
// Click on Steps (option): each one is applied on the physics tick it happened in.
// GD already reads raw input on its own thread; registering a second raw input window stole it from the game
// (no input = frozen game), so this only listens to the events Geode forwards.
#include "Replay.hpp"
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <imgui.h>
#include <algorithm>
#include <deque>

using namespace geode::prelude;
using namespace bern;

static HackRef s_cbf("replay.cbf");

namespace bern::keyboardOnly { bool blocksMouse(); } // KeyboardOnly.cpp

namespace {
    struct RawClick {
        double time; // seconds, same clock as utils::getInputTimestamp()
        int button;  // 1 jump, 2 left, 3 right
        bool down;
        bool arrows; // arrow keys = player 2 in two-player levels
        bool mouse;
    };

    std::deque<RawClick> s_queue;
    bool s_held[4][2] = {};    // what we sent the game: [button][arrows]
    double s_windowStart = 0;  // real time covered by the frame being simulated
    double s_windowEnd = 0;
    double s_lastUpdate = 0;
    int s_steps = 1;
    unsigned s_firstTick = 0;
    bool s_repress = false;
    double s_lastRaw = -1.0; // when we last saw a click or key from Geode
}

// Another Click Between Frames mod takes the inputs itself: ours stays out of its way.
static bool otherCbf() {
    static bool loaded = Loader::get()->isModLoaded("syzzi.click_between_frames");
    return loaded;
}

static void push(double time, int button, bool down, bool arrows, bool mouse) {
    if (!s_cbf || otherCbf() || !PlayLayer::get()) return;
    s_lastRaw = utils::getInputTimestamp();
    if (s_queue.size() < 512) s_queue.push_back({ time, button, down, arrows, mouse });
}

$execute {
    Registry::toggle("replay.cbf", "Click Between Frames", cat::Level)
        .desc("Each click and key keeps its exact timing, independent of your FPS. "
              "Keys: click / Space / W / Up = jump, A / Left, D / Right (arrows = player 2 in two-player levels). "
              "Turn off other Click Between Frames mods.")
        .toggleOpt("steps", "Click on Steps", true)
        .onChange([](Hack& hack) {
            if (hack.enabled && otherCbf()) {
                Notification::create("Another Click Between Frames mod is installed: Bern's stays off",
                    NotificationIcon::Warning, 4.f)->show();
            }
        });
}

$on_mod(Loaded) {
    // both run on the main thread, right before the frame is simulated; the game still gets the events
    KeyboardInputEvent().listen([](KeyboardInputData& data) -> bool {
        if (data.action == KeyboardInputData::Action::Repeat) return false;
        bool down = data.action == KeyboardInputData::Action::Press;
        switch (data.key) {
            case KEY_Space: case KEY_W: push(data.timestamp, 1, down, false, false); break;
            case KEY_Up: push(data.timestamp, 1, down, true, false); break;
            case KEY_A: push(data.timestamp, 2, down, false, false); break;
            case KEY_Left: push(data.timestamp, 2, down, true, false); break;
            case KEY_D: push(data.timestamp, 3, down, false, false); break;
            case KEY_Right: push(data.timestamp, 3, down, true, false); break;
            default: break;
        }
        return false;
    }).leak();
    MouseInputEvent().listen([](MouseInputData& data) -> bool {
        bool down = data.action == MouseInputData::Action::Press;
        // Keyboard Only: presses are dropped, releases still go through so nothing stays held
        if (data.button == MouseInputData::Button::Left && !(down && keyboardOnly::blocksMouse())) {
            push(data.timestamp, 1, down, false, true);
        }
        return false;
    }).leak();
}

static bool active(GJBaseGameLayer* layer) {
    return s_cbf && !otherCbf() && isPlayLayer(layer);
}

// sends one click to the game, skipping clicks the menu should get
static void apply(GJBaseGameLayer* layer, RawClick const& click) {
    if (ImGui::GetCurrentContext()) {
        auto& io = ImGui::GetIO();
        if (click.down && (click.mouse ? io.WantCaptureMouse : io.WantCaptureKeyboard)) return;
    }
    auto& held = s_held[click.button][click.arrows];
    if (held == click.down) return;
    held = click.down;
    bool player1 = !(click.arrows && layer->m_levelSettings->m_twoPlayerMode);
    bern::input::press(layer, bern::input::Source::Precise, click.down, click.button, player1);
}

// applies every queued click that happened before `until`
static void flush(GJBaseGameLayer* layer, double until) {
    while (!s_queue.empty() && s_queue.front().time <= until) {
        auto click = s_queue.front();
        s_queue.pop_front();
        // presses from before this frame (pause, loading) are dropped; releases always go through
        if (click.down && click.time < s_windowStart) continue;
        apply(layer, click);
    }
}

class $modify(PreciseClickLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        // blocks the base game's clicks before the CPS counter and the recorder see them
        (void) self.setHookPriorityPre("GJBaseGameLayer::handleButton", Priority::VeryEarly);
        // outside Physics TPS, so we see the whole frame
        (void) self.setHookPriorityPre("GJBaseGameLayer::update", Priority::Early);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        // the base game's own events are replaced by ours, but only if ours really arrive:
        // if nothing came through Geode just now, the game's input goes through (never lose a click)
        if (active(this) && bern::input::current() == bern::input::Source::Game
            && utils::getInputTimestamp() - s_lastRaw < 0.25) return;
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
    }

    void update(float dt) {
        if (!active(this)) return GJBaseGameLayer::update(dt);
        double t = utils::getInputTimestamp();
        // at most 0.1 s back, so a pause doesn't squeeze old clicks into this frame
        s_windowStart = std::max(s_lastUpdate, t - 0.1);
        s_windowEnd = t;
        s_lastUpdate = t;
        s_steps = std::max(1, static_cast<int>(std::lround(dt * replay::tickRate())));
        s_firstTick = m_gameState.m_currentProgress;
        GJBaseGameLayer::update(dt);
    }

    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        if (active(this)) {
            if (s_repress) {
                // keys still held after a respawn
                s_repress = false;
                for (int b = 1; b <= 3; ++b) {
                    for (int a = 0; a < 2; ++a) {
                        if (!s_held[b][a]) continue;
                        bool player1 = !(a && m_levelSettings->m_twoPlayerMode);
                        bern::input::press(this, bern::input::Source::Precise, true, b, player1);
                    }
                }
            }
            double until = s_windowEnd;
            if (s_cbf->optBool("steps")) {
                int tick = std::clamp(static_cast<int>(m_gameState.m_currentProgress - s_firstTick), 0, s_steps - 1);
                until = s_windowStart + (s_windowEnd - s_windowStart) * (tick + 1) / s_steps;
            }
            flush(this, until);
        }
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
    }
};

class $modify(PreciseClickPlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        s_repress = true;
    }

    void onQuit() {
        PlayLayer::onQuit();
        s_queue.clear();
        std::fill(&s_held[0][0], &s_held[0][0] + 8, false);
    }
};
