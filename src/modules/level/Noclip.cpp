// Noclip: the player can't die. Counts would-be deaths for Noclip Accuracy / Deaths,
// and Noclip Limits can kill the player after too many deaths or below an accuracy.
#include "Noclip.hpp"
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_noclip("level.noclip");
static HackRef s_limits("level.noclip-limits");

static int s_deaths = 0;
static unsigned s_deadFrames = 0;
static unsigned s_lastFrame = 0;
static bool s_hasLast = false;
static PlayLayer* s_layer = nullptr;

namespace bern::noclip {
    int deaths() { return s_deaths; }

    float accuracy() {
        if (!s_layer) return 100.f;
        unsigned total = s_layer->m_gameState.m_currentProgress;
        if (total == 0) return 100.f;
        return 100.f * (1.f - static_cast<float>(s_deadFrames) / static_cast<float>(total));
    }

    bool touching() {
        return s_layer && s_hasLast && s_layer->m_gameState.m_currentProgress <= s_lastFrame + 1;
    }
}

$execute {
    Registry::toggle("level.noclip", "Noclip", cat::Level).cheat()
        .desc("You can't die. The screen flashes when you would have died. Turns Safe Mode on.")
        .comboOpt("players", "Players", { "Both", "Player 1", "Player 2" })
        .toggleOpt("tint", "Flash on Death", true)
        .colorOpt("tint-color", "Flash colour", 0xFF2020)
        .floatOpt("tint-opacity", "Flash opacity", 0.35f, 0.05f, 1.f);
}

static bool limitReached() {
    if (!s_limits) return false;
    if (s_limits->optBool("deaths-on") && s_deaths > static_cast<int>(s_limits->optNum("deaths"))) return true;
    return s_limits->optBool("accuracy-on") && noclip::accuracy() < s_limits->optNum("accuracy");
}

// Noclip tint: a full-screen flash on every would-be death.
static void flash(PlayLayer* pl) {
    if (!s_noclip->optBool("tint")) return;
    auto layer = static_cast<CCLayerColor*>(pl->getChildByID("noclip-tint"_spr));
    if (!layer) {
        layer = CCLayerColor::create({ 0, 0, 0, 0 });
        layer->setID("noclip-tint"_spr);
        pl->addChild(layer, 990);
    }
    auto rgb = static_cast<uint32_t>(s_noclip->optNum("tint-color"));
    layer->setContentSize(CCDirector::get()->getWinSize());
    layer->setColor({ static_cast<GLubyte>(rgb >> 16), static_cast<GLubyte>(rgb >> 8), static_cast<GLubyte>(rgb) });
    layer->stopAllActions();
    layer->setOpacity(static_cast<GLubyte>(s_noclip->optNum("tint-opacity") * 255.f));
    layer->runAction(CCFadeTo::create(0.25f, 0));
}

class $modify(NoclipPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_layer = this;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        s_deaths = 0;
        s_deadFrames = 0;
        s_hasLast = false;
    }

    void onQuit() {
        s_layer = nullptr;
        PlayLayer::onQuit();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // the anticheat spike is GD's own check at the start of a level, leave it alone
        if (!s_noclip || object == m_anticheatSpike) return PlayLayer::destroyPlayer(player, object);
        int which = static_cast<int>(s_noclip->optNum("players"));
        if ((which == 1 && player != m_player1) || (which == 2 && player != m_player2)) {
            return PlayLayer::destroyPlayer(player, object);
        }

        unsigned frame = m_gameState.m_currentProgress;
        if (!s_hasLast || frame != s_lastFrame) {
            ++s_deadFrames;
            // a new hit, not the same one continuing
            if (!s_hasLast || frame > s_lastFrame + 1) ++s_deaths;
            s_lastFrame = frame;
            s_hasLast = true;
        }
        if (limitReached()) PlayLayer::destroyPlayer(player, object);
        else flash(this);
    }
};
