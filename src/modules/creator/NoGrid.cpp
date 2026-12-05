// No Grid: hides the editor grid (and the lines drawn with it) for a clean view.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/DrawGridLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.no-grid");

$execute {
    Registry::toggle("creator.no-grid", "No Grid", cat::Creator)
        .desc("Hides the editor grid, the ground line and the guide lines.");
}

class $modify(NoGridLayer, DrawGridLayer) {
    void draw() {
        if (s_hack) return;
        DrawGridLayer::draw();
    }
};
