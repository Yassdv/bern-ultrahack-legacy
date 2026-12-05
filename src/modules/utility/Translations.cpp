// Contribute Translations: export every text to translate, reload your translation files,
// open the folder and the guide on GitHub.
#include <core/I18n.hpp>
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

static void exportTemplate() {
    std::vector<std::pair<std::string, std::string>> extra;
    for (auto const& hack : Registry::all()) {
        extra.emplace_back("hack." + hack.id, hack.name);
        if (!hack.desc.empty()) extra.emplace_back("desc." + hack.id, hack.desc);
    }
    if (!i18n::exportTemplate(extra)) {
        Notification::create("Could not write the template", NotificationIcon::Error)->show();
        return;
    }
    Notification::create("template.json.txt written: rename it to <code>.json", NotificationIcon::Success)->show();
    file::openFolder(i18n::folder());
}

$execute {
    Registry::button("utility.translate-export", "Export Translation Template", cat::Utility, exportTemplate)
        .desc("Writes every text of the menu to translations/template.json.txt. Translate it, "
              "rename it to your language code (e.g. es-ES.json) and reload.");
    Registry::button("utility.translate-reload", "Reload Translations", cat::Utility, [] {
        i18n::reload();
        Notification::create(fmt::format("{} languages", i18n::languages().size()), NotificationIcon::Success)->show();
    });
    Registry::button("utility.translate-folder", "Open Translations Folder", cat::Utility, [] {
        std::error_code ec;
        std::filesystem::create_directories(i18n::folder(), ec);
        file::openFolder(i18n::folder());
    });
    Registry::button("utility.translate-guide", "Contribute Translations", cat::Utility, [] {
        web::openLinkInBrowser("https://github.com/Yassdv/Yassdv/blob/HEAD/TRANSLATING.md");
    }).desc("Opens the guide to send your translation so everyone gets it.");
}
