// Collect Coins In Practice: coins can be picked up in practice mode (only visual, nothing is saved).
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.practice-coins");

$execute {
    Registry::toggle("level.practice-coins", "Collect Coins In Practice", cat::Level)
        .desc("Coins disappear when you touch them in practice mode (they are not saved).");
}

class $modify(PracticeCoinsLayer, GJBaseGameLayer) {
    void collisionCheckObjects(PlayerObject* player, gd::vector<GameObject*>* objects, int count, float dt) {
        if (s_hack && m_isPracticeMode && player && objects && isPlayLayer(this)) {
            auto const& playerRect = player->getObjectRect();
            for (int i = 0; i < count && i < static_cast<int>(objects->size()); ++i) {
                auto object = objects->at(i);
                if (!object) continue;
                if (object->m_objectType != GameObjectType::SecretCoin && object->m_objectType != GameObjectType::UserCoin) continue;
                auto coin = typeinfo_cast<EffectGameObject*>(object);
                if (!coin || coin->getOpacity() == 0 || !playerRect.intersectsRect(coin->getObjectRect())) continue;
                destroyObject(coin); // collect animation
                gameEventTriggered(GJGameEvent::UserCoin, 0, 0);
            }
        }
        GJBaseGameLayer::collisionCheckObjects(player, objects, count, dt);
    }
};
