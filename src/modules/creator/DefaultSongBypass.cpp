// Default Song Bypass: the official song picker (editor and search) can go past the last song,
// which shows the hidden songs.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/MoreSearchLayer.hpp>
#include <Geode/modify/SongSelectNode.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.default-song-bypass");
constexpr int MaxSong = 999;

$execute {
    Registry::toggle("creator.default-song-bypass", "Default Song Bypass", cat::Creator)
        .desc("The default song arrows go past the last song (hidden songs).");
}

class $modify(SongBypassNode, SongSelectNode) {
    void select(int id) {
        m_selectedSongID = std::clamp(id, 0, MaxSong);
        m_songChanged = true;
        updateAudioLabel();
    }

    void audioPrevious(CCObject* sender) {
        if (!s_hack) return SongSelectNode::audioPrevious(sender);
        select(m_selectedSongID - 1);
    }

    void audioNext(CCObject* sender) {
        if (!s_hack) return SongSelectNode::audioNext(sender);
        select(m_selectedSongID + 1);
    }
};

class $modify(SongBypassSearch, MoreSearchLayer) {
    void audioPrevious(CCObject* sender) {
        if (!s_hack) return MoreSearchLayer::audioPrevious(sender);
        selectSong(GameLevelManager::get()->getIntForKey("song_filter") - 1);
    }

    void audioNext(CCObject* sender) {
        if (!s_hack) return MoreSearchLayer::audioNext(sender);
        selectSong(GameLevelManager::get()->getIntForKey("song_filter") + 1);
    }

    void selectSong(int songID) {
        if (!s_hack) return MoreSearchLayer::selectSong(songID);
        GameLevelManager::get()->setIntForKey(std::clamp(songID, 1, MaxSong), "song_filter");
        updateAudioLabel();
    }
};
