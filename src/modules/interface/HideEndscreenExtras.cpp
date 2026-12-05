// Cleaner level complete screen: no random message, no side buttons.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("interface.hide-endscreen-extras");

$execute {
    Registry::toggle("interface.hide-endscreen-extras", "Hide Endscreen Extras", cat::Interface)
        .desc("Removes the random completion message and the side buttons (leaderboard, edit) from the end screen.")
        .toggleOpt("text", "Hide message", true)
        .toggleOpt("side", "Hide side buttons", true);
}

class $modify(CleanEndLevelLayer, EndLevelLayer) {
    const char* getEndText() {
        if (s_hack && s_hack->optBool("text")) return "";
        return EndLevelLayer::getEndText();
    }

    void customSetup() {
        EndLevelLayer::customSetup();
        if (s_hack && s_hack->optBool("side") && m_sideMenu) m_sideMenu->setVisible(false);
    }
};
