// Ignores camera triggers: offset, static camera and screen rotation.
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.no-camera");

$execute {
    Registry::toggle("cosmetic.no-camera", "No Camera", cat::Cosmetic)
        .desc("Ignores camera triggers (offset, static camera, rotation). Takes effect on the next trigger.");
}

class $modify(NoCameraBGL, GJBaseGameLayer) {
    static bool skip(GJBaseGameLayer* self) {
        return s_hack && isPlayLayer(self);
    }

    void updateCameraOffsetX(float offsetX, float duration, int easingType, float easingRate, int uniqueID, int controlID) {
        if (skip(this)) return;
        GJBaseGameLayer::updateCameraOffsetX(offsetX, duration, easingType, easingRate, uniqueID, controlID);
    }

    void updateCameraOffsetY(float offsetY, float duration, int easingType, float easingRate, int uniqueID, int controlID) {
        if (skip(this)) return;
        GJBaseGameLayer::updateCameraOffsetY(offsetY, duration, easingType, easingRate, uniqueID, controlID);
    }

    void updateStaticCameraPos(CCPoint pos, bool staticX, bool staticY, bool followOrSmoothEase, float time, int easingType, float easingRate) {
        if (skip(this)) return;
        GJBaseGameLayer::updateStaticCameraPos(pos, staticX, staticY, followOrSmoothEase, time, easingType, easingRate);
    }

    void updateStaticCameraPosToGroup(int centerID, bool updateX, bool updateY, bool followObject, float followEase, float duration, int easingType, float easingRate, bool smoothVelocity, float velocityMod) {
        if (skip(this)) return;
        GJBaseGameLayer::updateStaticCameraPosToGroup(centerID, updateX, updateY, followObject, followEase, duration, easingType, easingRate, smoothVelocity, velocityMod);
    }

    void updateScreenRotation(float rotation, bool add, bool convert, float duration, int easingType, float easingRate, int uniqueID, int controlID) {
        if (skip(this)) return;
        GJBaseGameLayer::updateScreenRotation(rotation, add, convert, duration, easingType, easingRate, uniqueID, controlID);
    }
};
