#pragma once

#include <Geode/Geode.hpp>

namespace bern {
    // Level shown right now: the one being played, or the one whose page is open.
    inline GJGameLevel* currentLevel() {
        if (auto pl = PlayLayer::get()) return pl->m_level;
        auto scene = cocos2d::CCDirector::get()->getRunningScene();
        if (!scene) return nullptr;
        if (auto info = scene->getChildByType<LevelInfoLayer>(0)) return info->m_level;
        return nullptr;
    }
}
