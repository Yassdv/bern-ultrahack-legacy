// Input Display: boxes that light up while left / jump / right are held (player 1, and player 2 in dual).
#include <core/Registry.hpp>
#include <algorithm>
#include <utils/Game.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("status.input-display");
static bool s_held[2][4] = {}; // [player][button]: 1 jump, 2 left, 3 right

$execute {
    Registry::toggle("status.input-display", "Input Display", cat::Status)
        .desc("Shows which buttons are held: left, jump, right (a second row for player 2 in dual levels).")
        .comboOpt("position", "Position", { "Bottom Left", "Bottom Right", "Bottom Centre" }, 0)
        .floatOpt("scale", "Scale", 1.f, 0.4f, 2.5f)
        .colorOpt("color", "Pressed colour", 0x2BD4BD);
}

class InputDisplayNode : public CCDrawNode {
public:
    static InputDisplayNode* create() {
        auto ret = new InputDisplayNode();
        if (ret->init()) {
            ret->autorelease();
            ret->scheduleUpdate();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void update(float) override {
        this->clear();
        auto pl = PlayLayer::get();
        if (!s_hack || !pl) return;

        float scale = s_hack->optNum("scale");
        float size = 14.f * scale, gap = 3.f * scale;
        bool dual = pl->m_gameState.m_isDualMode || pl->m_levelSettings->m_twoPlayerMode;
        int rows = dual ? 2 : 1;
        float width = 3 * size + 2 * gap;
        auto win = CCDirector::get()->getWinSize();
        int pos = static_cast<int>(s_hack->optNum("position"));
        float x = pos == 0 ? 6.f : pos == 1 ? win.width - 6.f - width : (win.width - width) / 2.f;
        float y = 6.f;

        auto rgb = static_cast<uint32_t>(s_hack->optNum("color"));
        ccColor4F on = { (rgb >> 16 & 0xFF) / 255.f, (rgb >> 8 & 0xFF) / 255.f, (rgb & 0xFF) / 255.f, 0.9f };
        ccColor4F off = { 0.f, 0.f, 0.f, 0.35f };
        ccColor4F border = { 1.f, 1.f, 1.f, 0.35f };
        constexpr int order[3] = { 2, 1, 3 }; // left, jump, right
        for (int row = 0; row < rows; ++row) {
            int player = rows == 2 ? 1 - row : 0; // player 1 on top
            for (int i = 0; i < 3; ++i) {
                float bx = x + i * (size + gap), by = y + row * (size + gap);
                CCPoint rect[4] = { { bx, by }, { bx + size, by }, { bx + size, by + size }, { bx, by + size } };
                bool held = s_held[player][order[i]];
                this->drawPolygon(rect, 4, held ? on : off, 0.5f, border);
            }
        }
    }
};

class $modify(InputDisplayGameLayer, GJBaseGameLayer) {
    static void onModify(auto& self) {
        // what really reaches the game, after every filter
        (void) self.setHookPriorityPre("GJBaseGameLayer::handleButton", Priority::Last);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);
        if (button >= 1 && button <= 3 && isPlayLayer(this)) s_held[isPlayer1 ? 0 : 1][button] = down;
    }
};

class $modify(InputDisplayPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        std::fill(&s_held[0][0], &s_held[0][0] + 8, false);
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (auto node = InputDisplayNode::create()) {
            node->setID("input-display"_spr);
            this->addChild(node, 998);
        }
        return true;
    }
};
