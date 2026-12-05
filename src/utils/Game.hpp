#pragma once

#include <Geode/Geode.hpp>

namespace bern {
    // True for the two players of the level being played (not the menu background or editor).
    inline bool isLevelPlayer(PlayerObject* player) {
        auto pl = PlayLayer::get();
        return pl && player && (player == pl->m_player1 || player == pl->m_player2);
    }

    // True when `layer` is the PlayLayer (not the editor's playtest layer).
    inline bool isPlayLayer(GJBaseGameLayer* layer) {
        return layer && layer == PlayLayer::get();
    }

    // True while the level is really being played: not paused, not on the level complete screen.
    inline bool isPlaying(PlayLayer* pl) {
        return pl && !pl->m_isPaused && !pl->m_hasCompletedLevel && !pl->m_levelEndAnimationStarted;
    }
}
