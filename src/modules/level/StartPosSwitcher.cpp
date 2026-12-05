// StartPos Switcher: jump between the start positions of a level (Q / E by default, or the arrows on screen).
#include <core/Registry.hpp>
#include <core/Keybinds.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <imgui.h>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.startpos-switcher");
static std::vector<StartPosObject*> s_startPositions;
static int s_index = -1;       // -1 = start of the level
static bool s_pending = false; // Switch After Death: applied on the next respawn

static constexpr const char* PrevId = "level.startpos-prev";
static constexpr const char* NextId = "level.startpos-next";

static bool canSwitch(PlayLayer* pl) {
    if (!s_hack || !pl || s_startPositions.empty()) return false;
    if (pl->m_hasCompletedLevel || pl->m_levelEndAnimationStarted) return false; // end screen buttons go first
    if (pl->m_isPracticeMode && s_hack->optBool("no-practice")) return false;
    if (!s_hack->optBool("rated") && pl->m_level && pl->m_level->m_stars.value() > 0) return false;
    return true;
}

static void apply(PlayLayer* pl) {
    pl->m_currentCheckpoint = nullptr;
    pl->setStartPosObject(s_index >= 0 ? s_startPositions[s_index] : nullptr);
    // starting from a start position never saves progress, like in vanilla
    pl->m_isTestMode = s_index >= 0;
}

static void pick(int direction) {
    auto pl = PlayLayer::get();
    if (!canSwitch(pl) || pl->m_isPaused) return;
    int count = static_cast<int>(s_startPositions.size());
    s_index += direction;
    if (s_index >= count) s_index = -1;
    if (s_index < -1) s_index = count - 1;

    bool alive = pl->m_player1 && !pl->m_player1->m_isDead;
    if (s_hack->optBool("after-death") && alive && !pl->m_isPracticeMode) {
        s_pending = true; // the label shows the choice, the respawn uses it
        return;
    }
    s_pending = false;
    apply(pl);
    if (pl->m_isPracticeMode) pl->resetLevelFromStart();
    pl->resetLevel();
    pl->startMusic();
    pl->updateTestModeLabel();
}

static void keyButton(const char* id, const char* side) {
    bool capturing = keybinds::capturing() && keybinds::captureTarget() == id;
    auto label = capturing ? tr("ui.keybind.press") : fmt::format("{} {}", side, keybinds::label(id));
    if (ImGui::Button(fmt::format("{}##{}", label, id).c_str(), { ImGui::CalcItemWidth(), ImGui::GetFrameHeight() })) {
        keybinds::beginCapture(id);
    }
}

$execute {
    Registry::toggle("level.startpos-switcher", "StartPos Switcher", cat::Level)
        .desc("Switch between start positions with Q / E (change the keys below) or the arrows at the bottom.")
        .toggleOpt("quick", "Quick Switch (hold the key)", true)
        .toggleOpt("rated", "Allow in Rated Levels", true)
        .toggleOpt("no-practice", "Disable in Practice", false)
        .toggleOpt("after-death", "Switch After Death", false)
        .toggleOpt("hide-ui", "Hide Interface", false)
        .floatOpt("ui-scale", "Interface Scale", 1.f, 0.3f, 2.f, "%.1fx")
        .popupExtra([] {
            keyButton(PrevId, "Left");
            keyButton(NextId, "Right");
        });
    Registry::button(PrevId, "Previous StartPos", cat::Level, [] { pick(-1); });
    Registry::button(NextId, "Next StartPos", cat::Level, [] { pick(1); });
}

$on_mod(Loaded) {
    // the press itself goes through the keybinds; holding the key repeats with Quick Switch
    KeyboardInputEvent().listen([](KeyboardInputData& data) -> bool {
        if (data.action != KeyboardInputData::Action::Repeat || !s_hack || !s_hack->optBool("quick")) return false;
        if (!PlayLayer::get() || keybinds::capturing()) return false;
        Keybind pressed(data.key, data.modifiers);
        if (auto prev = keybinds::get(PrevId); prev && *prev == pressed) pick(-1);
        else if (auto next = keybinds::get(NextId); next && *next == pressed) pick(1);
        return false;
    }).leak();
}

// Arrows and "2/5" at the bottom of the screen; fades out when not used.
class StartPosSwitcherNode : public CCMenu {
    CCLabelBMFont* m_label = nullptr;
    std::string m_text;
    float m_idle = 0.f;

public:
    static StartPosSwitcherNode* create() {
        auto ret = new StartPosSwitcherNode();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    bool init() override {
        if (!CCMenu::init()) return false;
        auto prev = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), this, menu_selector(StartPosSwitcherNode::onPrev));
        auto nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
        nextSprite->setFlipX(true);
        auto next = CCMenuItemSpriteExtra::create(nextSprite, this, menu_selector(StartPosSwitcherNode::onNext));
        prev->setPosition({ -65.f, 0.f });
        next->setPosition({ 65.f, 0.f });
        m_label = CCLabelBMFont::create("", "bigFont.fnt");
        this->addChild(prev);
        this->addChild(next);
        this->addChild(m_label);
        this->ignoreAnchorPointForPosition(false);
        this->setContentSize({ 0.f, 0.f });
        this->scheduleUpdate();
        return true;
    }

    void onPrev(CCObject*) { pick(-1); }
    void onNext(CCObject*) { pick(1); }

    void update(float dt) override {
        auto pl = PlayLayer::get();
        bool show = canSwitch(pl) && !s_hack->optBool("hide-ui");
        this->setVisible(show);
        this->setEnabled(show);
        if (!show) return;

        auto text = fmt::format("{}/{}", s_index + 1, s_startPositions.size());
        if (text != m_text) {
            m_text = text;
            m_label->setString(m_text.c_str());
            m_idle = 0.f;
        }
        m_idle += dt;
        float alpha = m_idle < 3.f ? 1.f : std::max(0.4f, 1.f - (m_idle - 3.f) / 0.5f * 0.6f);
        this->setOpacity(static_cast<GLubyte>(alpha * 200));

        float scale = s_hack->optNum("ui-scale") * 0.7f;
        this->setScale(scale);
        auto win = CCDirector::get()->getWinSize();
        this->setPosition({ win.width / 2.f, 25.f * scale });
    }
};

class $modify(StartPosPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        s_startPositions.clear();
        s_index = -1;
        s_pending = false;
        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }

    void addObject(GameObject* object) {
        PlayLayer::addObject(object);
        if (object && object->m_objectID == 31) {
            if (auto start = typeinfo_cast<StartPosObject*>(object)) s_startPositions.push_back(start);
        }
    }

    // objects are created over several frames: the list is complete only here
    void createObjectsFromSetupFinished() {
        PlayLayer::createObjectsFromSetupFinished();
        std::sort(s_startPositions.begin(), s_startPositions.end(), [](StartPosObject* a, StartPosObject* b) {
            return a->getPositionX() < b->getPositionX();
        });
        auto it = std::find(s_startPositions.begin(), s_startPositions.end(), m_startPosObject);
        s_index = it == s_startPositions.end() ? -1 : static_cast<int>(it - s_startPositions.begin());

        if (m_uiLayer && !m_uiLayer->getChildByID("startpos-switcher"_spr)) {
            if (auto node = StartPosSwitcherNode::create()) {
                node->setID("startpos-switcher"_spr);
                m_uiLayer->addChild(node, 1000);
            }
        }
    }

    void resetLevel() {
        if (s_pending) {
            s_pending = false;
            apply(this);
            this->updateTestModeLabel();
        }
        PlayLayer::resetLevel();
    }

    void onQuit() {
        s_startPositions.clear();
        s_pending = false;
        PlayLayer::onQuit();
    }
};
