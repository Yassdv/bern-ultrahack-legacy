// In dual mode, player 1 is drawn above player 2. The z-order itself is applied in PlayerOnTop.cpp.
#include <core/Registry.hpp>

using namespace bern;

$execute {
    Registry::toggle("cosmetic.player1-on-top", "Player 1 on Top", cat::Cosmetic)
        .desc("In dual mode, player 1 is drawn above player 2.");
}
