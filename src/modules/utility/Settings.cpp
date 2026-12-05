// Settings: opens Geometry Dash's settings from anywhere.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    Registry::button("utility.settings", "Settings", cat::Utility, [] {
        auto scene = CCDirector::get()->getRunningScene();
        auto layer = OptionsLayer::create();
        if (!scene || !layer) return;
        scene->addChild(layer, 1000);
        layer->showLayer(false);
    }).desc("Opens the game settings.");
}
