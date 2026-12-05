// Random icons (and optionally colours) for every level / attempt. Visual only.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <random>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.icon-randomiser");

struct RandomIcons {
    int frames[9] = {}; // indexed by IconType (Cube..Jetpack)
    int color1 = 0, color2 = 0;
};
static RandomIcons s_icons[2];

static int randomIn(int min, int max) {
    static std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<int>(min, std::max(min, max))(rng);
}

static void reroll() {
    auto gm = GameManager::get();
    for (auto& set : s_icons) {
        for (int type = 0; type <= static_cast<int>(IconType::Jetpack); ++type) {
            set.frames[type] = randomIn(1, gm->countForType(static_cast<IconType>(type)));
        }
        set.color1 = randomIn(0, 106);
        set.color2 = randomIn(0, 106);
    }
}

static RandomIcons* iconsFor(PlayerObject* player) {
    if (!s_hack || !isLevelPlayer(player)) return nullptr;
    return &s_icons[player == PlayLayer::get()->m_player2 ? 1 : 0];
}

$execute {
    Registry::toggle("cosmetic.icon-randomiser", "Icon Randomiser", cat::Cosmetic)
        .desc("Random icons in levels. Robot and spider keep your own icon.")
        .toggleOpt("icons", "Icons", true)
        .toggleOpt("colors", "Colours", true)
        .toggleOpt("every-attempt", "New icons every attempt", false);
}

static void applyAll(PlayLayer* pl) {
    for (auto player : { pl->m_player1, pl->m_player2 }) {
        auto icons = iconsFor(player);
        if (!icons) continue;
        // the hook swaps in the random frame when "Icons" is on
        if (s_hack->optBool("icons")) player->updatePlayerFrame(icons->frames[0]);
        if (s_hack->optBool("colors")) {
            auto gm = GameManager::get();
            player->setColor(gm->colorForIdx(icons->color1));
            player->setSecondColor(gm->colorForIdx(icons->color2));
        }
    }
}

class $modify(IconRandomPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        reroll();
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (s_hack) applyAll(this);
        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (s_hack && s_hack->optBool("every-attempt")) {
            reroll();
            applyAll(this);
        }
    }
};

// Swap the frame GD asks for with our random one.
class $modify(IconRandomPlayerObject, PlayerObject) {
    void updatePlayerFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Cube)] : frame);
    }
    void updatePlayerShipFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerShipFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Ship)] : frame);
    }
    void updatePlayerRollFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerRollFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Ball)] : frame);
    }
    void updatePlayerBirdFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerBirdFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Ufo)] : frame);
    }
    void updatePlayerDartFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerDartFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Wave)] : frame);
    }
    void updatePlayerSwingFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerSwingFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Swing)] : frame);
    }
    void updatePlayerJetpackFrame(int frame) {
        auto icons = iconsFor(this);
        PlayerObject::updatePlayerJetpackFrame(icons && s_hack->optBool("icons") ? icons->frames[static_cast<int>(IconType::Jetpack)] : frame);
    }
};
