// P1 / P2 Click: one jump for player 1 or player 2, from a keybind or the menu.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static void click(bool player1) {
    auto pl = PlayLayer::get();
    if (!pl) return;
    pl->handleButton(true, static_cast<int>(PlayerButton::Jump), player1);
    // release on the next frame so the game sees a full click
    Loader::get()->queueInMainThread([player1] {
        if (auto pl = PlayLayer::get()) pl->handleButton(false, static_cast<int>(PlayerButton::Jump), player1);
    });
}

$execute {
    Registry::button("utility.p1-click", "P1 Click", cat::Utility, [] { click(true); })
        .desc("Makes player 1 jump once.");
    Registry::button("utility.p2-click", "P2 Click", cat::Utility, [] { click(false); })
        .desc("Makes player 2 jump once (2-player levels).");
}
