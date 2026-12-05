// Bern Ultrahack: open-source mod menu for Geometry Dash.
// Every hack registers itself in its own file (src/modules/<category>/), see core/Registry.hpp.
#include <core/Registry.hpp>
#include <core/Keybinds.hpp>
#include <core/Boot.hpp>
#include <gui/Menu.hpp>
#include <gui/Theme.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_mod(Loaded) {
    bern::Registry::load();
    bern::boot::check();
    bern::theme::migrate();
    bern::keybinds::init();
    bern::keybinds::setMenuCallback(bern::gui::toggle);
    bern::gui::init();
    log::info("Bern Ultrahack loaded with {} hacks", bern::Registry::all().size());
}
