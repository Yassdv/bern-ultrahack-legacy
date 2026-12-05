// Auto Song Download: downloads a level's missing songs as soon as you open it.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.auto-song-download");

static void downloadMissing(GJGameLevel* level) {
    if (!s_hack || !level) return;
    auto manager = MusicDownloadManager::sharedState();
    std::vector<int> ids;
    if (level->m_songID > 0) ids.push_back(level->m_songID);
    for (auto& part : utils::string::split(std::string(level->m_songIDs), ",")) {
        if (auto id = utils::numFromString<int>(part); id.isOk() && id.unwrap() > 0) ids.push_back(id.unwrap());
    }
    for (int id : ids) {
        if (!manager->isSongDownloaded(id)) manager->downloadSong(id);
    }
}

$execute {
    Registry::toggle("level.auto-song-download", "Auto Song Download", cat::Level)
        .desc("Downloads the songs of a level automatically when you open its page.");
}

class $modify(AutoSongLevelInfoLayer, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        if (!LevelInfoLayer::init(level, challenge)) return false;
        downloadMissing(level);
        return true;
    }

    void levelDownloadFinished(GJGameLevel* level) {
        LevelInfoLayer::levelDownloadFinished(level);
        downloadMissing(m_level);
    }
};
