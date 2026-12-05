// Custom Background: your own picture as the main menu background.
// Put "background.png" in the mod's config folder (or type another file name in the options).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("universal.custom-background");

$execute {
    Registry::toggle("universal.custom-background", "Custom Background", cat::Universal)
        .desc("Shows your picture behind the main menu. Default file: background.png in the mod's config folder.")
        .textOpt("file", "Picture file", "background.png")
        .onChange([](Hack&) {
            Notification::create("Go back to the main menu to see the change", NotificationIcon::Info)->show();
        });
    Registry::button("universal.custom-background-folder", "Open Background Folder", cat::Universal, [] {
        file::openFolder(Mod::get()->getConfigDir());
    });
}

class $modify(CustomBackgroundMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (!s_hack) return true;

        auto path = Mod::get()->getConfigDir() / s_hack->optText("file");
        std::error_code ec;
        if (!std::filesystem::exists(path, ec)) return true;
        auto sprite = CCSprite::create(path.string().c_str());
        if (!sprite) return true;

        // cover the whole screen, centred
        auto win = CCDirector::get()->getWinSize();
        auto size = sprite->getContentSize();
        sprite->setScale(std::max(win.width / size.width, win.height / size.height));
        sprite->setPosition({ win.width / 2.f, win.height / 2.f });
        addChild(sprite, -10);
        if (m_menuGameLayer) m_menuGameLayer->setVisible(false);
        return true;
    }
};
