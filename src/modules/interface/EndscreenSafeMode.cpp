// End screen line saying the completion was not saved because of Safe Mode.
// "Hide Endscreen Cheats" removes it (for clean screenshots / videos).
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hide("interface.hide-endscreen-cheats");

$execute {
    Registry::toggle("interface.hide-endscreen-cheats", "Hide Endscreen Cheats", cat::Interface)
        .desc("Hides the \"Safe Mode: not saved\" line on the level complete screen.");
}

class $modify(SafeEndLevelLayer, EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();
        if (s_hide || !safe::completionProtected()) return;
        auto win = CCDirector::get()->getWinSize();
        auto label = CCLabelBMFont::create("Safe Mode: completion not saved", "goldFont.fnt");
        label->setID("safe-mode-label"_spr);
        label->setScale(0.5f);
        label->setColor(ccc3(255, 120, 120));
        label->setPosition({ win.width / 2.f, 12.f });
        label->setZOrder(100);
        this->addChild(label);
    }
};
