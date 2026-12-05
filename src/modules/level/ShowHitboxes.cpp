// Hitboxes in levels: Show Hitboxes (always), Show Hitboxes on Death and Show Hitboxes Trail.
// Uses GD's own debug draw (the one behind "show hitboxes in practice").
#include "Noclip.hpp"
#include <core/Registry.hpp>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <deque>

using namespace geode::prelude;
using namespace bern;

static HackRef s_show("level.show-hitboxes");
static HackRef s_onDeath("level.hitboxes-on-death");
static HackRef s_trail("level.hitboxes-trail");

struct TrailRect {
    CCRect rect;
    bool halfTick;
};
static std::deque<TrailRect> s_trail1, s_trail2;
static bool s_drawn = false;    // we turned the debug draw on
static bool s_hasDeath = false; // object that killed the player
static CCRect s_deathRect;

$execute {
    Registry::toggle("level.show-hitboxes", "Show Hitboxes", cat::Level)
        .desc("Draws the hitboxes of objects and players.");
    Registry::toggle("level.hitboxes-on-death", "Show Hitboxes on Death", cat::Level)
        .desc("Draws the hitboxes when you die. Noclip hits don't count (Noclip flashes the screen instead), "
              "unless \"Show with Noclip\" is on.")
        .toggleOpt("with-noclip", "Show with Noclip", false)
        .toggleOpt("death-object", "Show Death Object", true);
    Registry::toggle("level.hitboxes-trail", "Show Hitboxes Trail", cat::Level)
        .desc("Draws the player's hitbox on every physics tick behind it.")
        .intOpt("length", "Draw Length (frames)", 154, 10, 2000)
        .toggleOpt("require", "Require Show Hitboxes", true)
        .floatOpt("opacity", "Trail Opacity", 1.f, 0.05f, 1.f, "%.2f")
        .toggleOpt("half-ticks", "Highlight Half-ticks", true)
        .colorOpt("color", "Trail colour", 0x00FFFF);
}

static bool robtopHitboxes(PlayLayer* pl) {
    // GD's own practice-mode option
    return pl->m_isPracticeMode && GameManager::get()->getGameVariable("0166");
}

static void drawRect(CCDrawNode* node, CCRect const& rect, ccColor4F border, ccColor4F fill = { 0, 0, 0, 0 }) {
    CCPoint corners[4] = {
        { rect.getMinX(), rect.getMinY() }, { rect.getMinX(), rect.getMaxY() },
        { rect.getMaxX(), rect.getMaxY() }, { rect.getMaxX(), rect.getMinY() },
    };
    node->drawPolygon(corners, 4, fill, 0.35f, border, BorderAlignment::Outside);
}

static void clearState() {
    s_trail1.clear();
    s_trail2.clear();
    s_hasDeath = false;
}

class $modify(HitboxTrailLayer, GJBaseGameLayer) {
    // one entry per physics tick, before the tick moves the player
    void processCommands(float dt, bool isHalfTick, bool isLastTick) {
        if (s_trail && isPlayLayer(this)) {
            size_t length = static_cast<size_t>(s_trail->optNum("length"));
            auto push = [&](std::deque<TrailRect>& list, PlayerObject* player) {
                if (!player || player->m_isDead) return;
                list.push_back({ player->getObjectRect(), isHalfTick });
                while (list.size() > length) list.pop_front();
            };
            push(s_trail1, m_player1);
            if (m_gameState.m_isDualMode) push(s_trail2, m_player2);
        }
        GJBaseGameLayer::processCommands(dt, isHalfTick, isLastTick);
    }
};

class $modify(HitboxPlayLayer, PlayLayer) {
    static void onModify(auto& self) {
        // before Noclip, which may swallow the call
        (void) self.setHookPriorityPre("PlayLayer::destroyPlayer", Priority::First);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (object && object != m_anticheatSpike) {
            s_deathRect = object->getObjectRect();
            s_hasDeath = true;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        clearState();
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto node = m_debugDrawNode;
        if (!node) return;

        bool dead = m_player1 && m_player1->m_isDead;
        bool noclipHit = s_onDeath && s_onDeath->optBool("with-noclip") && noclip::touching();
        bool onDeath = s_onDeath && (dead || noclipHit);
        bool hitboxes = s_show || onDeath;
        bool trail = s_trail && (!s_trail->optBool("require") || hitboxes);

        if (!hitboxes && !trail) {
            if (s_drawn && !robtopHitboxes(this)) {
                node->clear();
                node->setVisible(false);
                m_isDebugDrawEnabled = false;
            }
            s_drawn = false;
            return;
        }
        s_drawn = true;
        node->setVisible(true);
        m_isDebugDrawEnabled = hitboxes || robtopHitboxes(this);
        if (m_isDebugDrawEnabled) this->updateDebugDraw();
        else node->clear();

        if (trail) {
            auto rgb = static_cast<uint32_t>(s_trail->optNum("color"));
            float alpha = s_trail->optNum("opacity");
            ccColor4F color = { (rgb >> 16 & 0xFF) / 255.f, (rgb >> 8 & 0xFF) / 255.f, (rgb & 0xFF) / 255.f, alpha };
            ccColor4F half = { 1.f, 0.85f, 0.f, alpha };
            bool highlight = s_trail->optBool("half-ticks");
            for (auto list : { &s_trail1, &s_trail2 }) {
                for (auto& entry : *list) drawRect(node, entry.rect, highlight && entry.halfTick ? half : color);
            }
        }

        if (onDeath && s_hasDeath && s_onDeath->optBool("death-object")) {
            drawRect(node, s_deathRect, { 1.f, 0.f, 0.f, 1.f }, { 1.f, 0.f, 0.f, 0.35f });
        }
    }
};
