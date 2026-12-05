// Respawn Time: how long you wait after dying before the level restarts.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.respawn-time");
static bool s_scheduled = false;
static bool s_ours = false;
constexpr int RespawnTag = 0xBE57;

$execute {
    Registry::toggle("level.respawn-time", "Respawn Time", cat::Level)
        .desc("Changes the delay between death and respawn (GD default: 1 s).")
        .floatOpt("delay", "Delay", 0.5f, 0.f, 5.f, "%.2f s");
}

class $modify(RespawnPlayLayer, PlayLayer) {
    void resetLevel() {
        this->stopActionByTag(RespawnTag);
        s_scheduled = false;
        PlayLayer::resetLevel();
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        if (!s_hack || s_scheduled || !player || !player->m_isDead) return;
        s_scheduled = true;
        auto action = CCSequence::create(
            CCDelayTime::create(s_hack->optNum("delay")),
            CallFuncExt::create([this] {
                s_ours = true;
                this->delayedResetLevel();
                s_ours = false;
            }),
            nullptr
        );
        action->setTag(RespawnTag);
        this->runAction(action);
    }

    // GD's own respawn timer: replaced by ours while the hack is on
    void delayedResetLevel() {
        if (s_hack && s_scheduled && !s_ours) return;
        PlayLayer::delayedResetLevel();
    }
};
