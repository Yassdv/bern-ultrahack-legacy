// Smart StartPos: each start position takes the gamemode, speed, size and dual state of the last
// portals before it, so you start in the right state even if the creator didn't set it.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.smart-startpos");

$execute {
    Registry::toggle("level.smart-startpos", "Smart StartPos", cat::Level)
        .desc("Start positions use the gamemode, speed, size, dual and mirror state of the portals before them. "
              "Applies when the level loads.")
        .toggleOpt("gamemode", "Gamemode Portals", true)
        .toggleOpt("speed", "Speed Portals", true)
        .toggleOpt("size", "Size Portals", true)
        .toggleOpt("mirror", "Mirror Portals", true);
}

static int gamemodeOf(int id) {
    switch (id) {
        case 12: return 0;   // cube
        case 13: return 1;   // ship
        case 47: return 2;   // ball
        case 111: return 3;  // ufo
        case 660: return 4;  // wave
        case 745: return 5;  // robot
        case 1331: return 6; // spider
        case 1933: return 7; // swing
        default: return -1;
    }
}

static std::optional<Speed> speedOf(int id) {
    switch (id) {
        case 200: return Speed::Slow;
        case 201: return Speed::Normal;
        case 202: return Speed::Fast;
        case 203: return Speed::Faster;
        case 1334: return Speed::Fastest;
        default: return std::nullopt;
    }
}

class $modify(SmartStartPosLayer, PlayLayer) {
    struct Fields {
        std::vector<GameObject*> portals;
        std::vector<StartPosObject*> starts;
    };

    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (!object) return;
        int id = object->m_objectID;
        if (id == 31) {
            if (auto start = typeinfo_cast<StartPosObject*>(object)) m_fields->starts.push_back(start);
        } else if (gamemodeOf(id) >= 0 || speedOf(id) || id == 286 || id == 287 || id == 99 || id == 101
                   || id == 45 || id == 46) {
            m_fields->portals.push_back(object);
        }
    }

    // objects are created over several frames: every portal is known only here
    void createObjectsFromSetupFinished() {
        PlayLayer::createObjectsFromSetupFinished();
        if (s_hack) fixStartPositions();
    }

    void fixStartPositions() {
        auto fields = m_fields.self();
        std::sort(fields->portals.begin(), fields->portals.end(),
            [](GameObject* a, GameObject* b) { return a->getPositionX() < b->getPositionX(); });
        bool modes = s_hack->optBool("gamemode"), speeds = s_hack->optBool("speed");
        bool sizes = s_hack->optBool("size"), mirrors = s_hack->optBool("mirror");
        for (auto start : fields->starts) {
            auto settings = start->m_startSettings;
            if (!settings || !m_levelSettings) continue;
            // level defaults first, then every portal up to the start position
            if (modes) settings->m_startMode = m_levelSettings->m_startMode;
            if (speeds) settings->m_startSpeed = m_levelSettings->m_startSpeed;
            if (sizes) settings->m_startMini = m_levelSettings->m_startMini;
            if (modes) settings->m_startDual = m_levelSettings->m_startDual;
            if (mirrors) settings->m_mirrorMode = m_levelSettings->m_mirrorMode;
            for (auto portal : fields->portals) {
                if (portal->getPositionX() > start->getPositionX() + 10.f) break;
                int id = portal->m_objectID;
                if (int mode = gamemodeOf(id); mode >= 0) { if (modes) settings->m_startMode = mode; }
                else if (auto speed = speedOf(id)) { if (speeds) settings->m_startSpeed = *speed; }
                else if (id == 286 || id == 287) { if (modes) settings->m_startDual = id == 286; }
                else if (id == 99 || id == 101) { if (sizes) settings->m_startMini = id == 101; }
                else if (id == 45 || id == 46) { if (mirrors) settings->m_mirrorMode = id == 45; }
            }
        }
    }
};
