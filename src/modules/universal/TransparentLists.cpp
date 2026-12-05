// See-through background for list screens (saved levels, search results, ...).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJListLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.transparent-lists");

$execute {
    Registry::toggle("universal.transparent-lists", "Transparent Lists", cat::Universal)
        .desc("Makes the brown background of lists transparent (applies to lists opened afterwards).")
        .floatOpt("opacity", "Opacity", 0.f, 0.f, 1.f);
}

class $modify(TransparentListLayer, GJListLayer) {
    bool init(BoomListView* listView, char const* title, ccColor4B color, float width, float height, int type) {
        if (s_hack) color.a = static_cast<GLubyte>(color.a * s_hack->optNum("opacity"));
        return GJListLayer::init(listView, title, color, width, height, type);
    }
};
