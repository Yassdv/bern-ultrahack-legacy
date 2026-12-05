// Small dot (or word) in a corner: green = legit, yellow = Safe Mode forced, red = cheating.
#include "Status.hpp"
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_indicator("status.cheat-indicator");

$execute {
    Registry::toggle("status.cheat-indicator", "Cheat Indicator", cat::Status)
        .desc("Shows whether this attempt is legit (green), protected by Safe Mode (yellow) or cheated (red).")
        .comboOpt("position", "Position", { "Top Right", "Top Left", "Bottom Right", "Bottom Left" })
        .toggleOpt("text", "Show text", false)
        .floatOpt("scale", "Scale", 0.5f, 0.2f, 1.5f);
}

class CheatIndicatorNode : public CCLabelBMFont {
public:
    static CheatIndicatorNode* create() {
        auto ret = new CheatIndicatorNode();
        if (ret->initWithString(".", "bigFont.fnt")) {
            ret->autorelease();
            ret->scheduleUpdate();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void update(float) override {
        auto hack = s_indicator.get();
        bool show = hack && hack->isActive();
        this->setVisible(show);
        if (!show) {
            for (int c = 0; c < 4; ++c) status::setReserved(static_cast<status::Corner>(c), 0.f);
            return;
        }

        bool cheating = safe::attemptTainted() || safe::cheatsActive();
        bool protectedOnly = !cheating && safe::shouldProtect();
        ccColor3B color = cheating ? ccc3(255, 60, 60) : protectedOnly ? ccc3(255, 210, 60) : ccc3(80, 230, 110);
        this->setColor(color);

        bool text = hack->optBool("text");
        auto const& label = text
            ? tr(cheating ? "safe.cheating" : protectedOnly ? "safe.safe" : "safe.legit")
            : std::string(".");
        if (label != this->getString()) this->setString(label.c_str());

        float scale = hack->optNum("scale");
        this->setScale(text ? scale : scale * 2.f);

        auto win = CCDirector::get()->getWinSize();
        int pos = static_cast<int>(hack->optNum("position"));
        bool right = pos == 0 || pos == 2;
        bool top = pos == 0 || pos == 1;
        this->setAnchorPoint({ right ? 1.f : 0.f, top ? 1.f : 0.f });
        // the "." glyph sits on the baseline, nudge it so it looks centred in the corner
        float yNudge = text ? 0.f : (top ? 8.f : -4.f) * scale;
        this->setPosition({ right ? win.width - 4.f : 4.f, (top ? win.height - 2.f : 2.f) + yNudge });

        // push the status lines of this corner away so they don't overlap the indicator
        auto corner = top ? (right ? status::TopRight : status::TopLeft) : (right ? status::BottomRight : status::BottomLeft);
        float height = this->getScaledContentSize().height * (text ? 1.f : 0.65f);
        for (int c = 0; c < 4; ++c) status::setReserved(static_cast<status::Corner>(c), c == corner ? height : 0.f);
    }
};

class $modify(IndicatorPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (auto node = CheatIndicatorNode::create()) {
            node->setID("cheat-indicator"_spr);
            node->setZOrder(1000);
            this->addChild(node);
        }
        return true;
    }
};
