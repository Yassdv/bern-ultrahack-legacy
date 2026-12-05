// Unlock Shops: opens the Scratch, Potbor, Diamond and Mechanic shops (local only).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <cstring>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.unlock-shops");

$execute {
    Registry::toggle("bypass.unlock-shops", "Unlock Shops", cat::Bypass)
        .desc("Opens the Scratch, Potbor, Diamond and Mechanic shops.");
}

class $modify(UnlockShopsManager, GameManager) {
    bool getUGV(char const* key) {
        if (s_hack && key) {
            // 11 Scratch, 20 Potbor, 34 Diamond Shopkeeper, 35 Mechanic
            for (auto shop : { "11", "20", "34", "35" }) {
                if (std::strcmp(key, shop) == 0) return true;
            }
        }
        return GameManager::getUGV(key);
    }
};
