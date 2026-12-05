// Auto Pickup Coins: every coin of the level is collected at the start of each attempt. Cheat.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.auto-coins");

$execute {
    Registry::toggle("level.auto-coins", "Auto Pickup Coins", cat::Level).cheat()
        .desc("Collects every coin when the attempt starts. Turns Safe Mode on.");
}

class $modify(AutoCoinsLayer, PlayLayer) {
    struct Fields {
        std::vector<Ref<EffectGameObject>> coins;
    };

    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (!object) return;
        // 142 = secret coin, 1329 = user coin
        if (object->m_objectID == 142 || object->m_objectID == 1329) {
            if (auto coin = typeinfo_cast<EffectGameObject*>(object)) m_fields->coins.emplace_back(coin);
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        if (!s_hack) return;
        for (auto& coin : m_fields->coins) {
            if (!coin || coin->getOpacity() == 0) continue;
            pickupItem(coin);
            destroyObject(coin);
        }
    }
};
