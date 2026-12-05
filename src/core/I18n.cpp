#include "I18n.hpp"

#include <Geode/Geode.hpp>
#include <algorithm>
#include <unordered_map>

using namespace geode::prelude;

namespace bern::i18n {
    using Table = std::unordered_map<std::string, std::string>;

    // English is the base language: anything missing falls back to the text given in code.
    static Table const& english() {
        static Table t = {
            {"cat.menu", "Bern Ultrahack"},
            {"cat.favourites", "Favourites"},
            {"ui.favourite", "Favourite"},
            {"cat.bypass", "Bypass"},
            {"cat.creator", "Creator"},
            {"cat.cosmetic", "Cosmetic"},
            {"cat.level", "Level"},
            {"cat.status", "Status"},
            {"cat.universal", "Universal"},
            {"cat.safety", "Cheat Safety"},
            {"cat.utility", "Utility"},
            {"cat.display", "Display"},
            {"cat.interface", "Interface"},
            {"cat.speedhack", "Speedhack"},
            {"cat.keybinds", "Keybinds"},
            {"cat.replay", "Replay"},
            {"cat.screenshot", "Screenshot"},
            {"cat.profiles", "Profiles"},

            {"ui.search", "Search"},
            {"ui.no-results", "No results"},
            {"ui.keybind", "Keybind"},
            {"ui.keybind.none", "None"},
            {"ui.keybind.press", "Press a key... (Esc to cancel)"},
            {"ui.keybind.set", "Set keybind"},
            {"ui.keybind.clear", "Clear keybind"},
            {"ui.cheat", "Cheat: enables Safe Mode"},
            {"ui.forbidden", "Blocked by the current ruleset"},
            {"ui.reset", "Reset to default"},
            {"ui.close", "Close"},
            {"ui.options", "Options"},

            {"safe.blocked", "Safe Mode: progress was not saved"},
            {"safe.enabled", "Safe Mode on: a cheat is active"},
            {"safe.legit", "Legit"},
            {"safe.safe", "Safe Mode"},
            {"safe.cheating", "Cheating"},

            {"shot.saved", "Screenshot saved"},
            {"shot.copied", "Screenshot copied to clipboard"},
            {"shot.failed", "Screenshot failed"},
        };
        return t;
    }

    static Table const& french() {
        static Table t = {
            {"cat.menu", "Bern Ultrahack"},
            {"cat.favourites", "Favoris"},
            {"ui.favourite", "Favori"},
            {"cat.bypass", "Contournements"},
            {"cat.creator", "Créateur"},
            {"cat.cosmetic", "Cosmétique"},
            {"cat.level", "Niveau"},
            {"cat.status", "Statut"},
            {"cat.universal", "Universel"},
            {"cat.safety", "Sécurité anti-triche"},
            {"cat.utility", "Utilitaires"},
            {"cat.display", "Affichage"},
            {"cat.interface", "Interface"},
            {"cat.speedhack", "Speedhack"},
            {"cat.keybinds", "Raccourcis"},
            {"cat.replay", "Replay"},
            {"cat.screenshot", "Capture d'écran"},
            {"cat.profiles", "Profils"},

            {"ui.search", "Rechercher"},
            {"ui.no-results", "Aucun résultat"},
            {"ui.keybind", "Raccourci"},
            {"ui.keybind.none", "Aucun"},
            {"ui.keybind.press", "Appuie sur une touche... (Échap pour annuler)"},
            {"ui.keybind.set", "Définir le raccourci"},
            {"ui.keybind.clear", "Supprimer le raccourci"},
            {"ui.cheat", "Cheat : active le Safe Mode"},
            {"ui.forbidden", "Bloqué par le ruleset actuel"},
            {"ui.reset", "Réinitialiser"},
            {"ui.close", "Fermer"},
            {"ui.options", "Options"},

            {"safe.blocked", "Safe Mode : progression non sauvegardée"},
            {"safe.enabled", "Safe Mode activé : un cheat est actif"},
            {"safe.legit", "Légit"},
            {"safe.safe", "Safe Mode"},
            {"safe.cheating", "Triche"},

            {"shot.saved", "Capture enregistrée"},
            {"shot.copied", "Capture copiée dans le presse-papiers"},
            {"shot.failed", "Échec de la capture"},

            // menu rows
            {"hack.menu.search", "Recherche"},
            {"hack.menu.auto-select", "Sélection auto"},
            {"hack.menu.language", "Langue"},
            {"hack.menu.theme", "Thème"},
            {"hack.menu.scale", "Échelle de l'interface"},
            {"hack.menu.animations", "Animations"},
            {"hack.menu.sort", "Ranger l'interface"},
            {"hack.menu.misc", "Divers"},
            {"hack.keybinds.choose", "Choisir un raccourci"},
            {"hack.keybinds.view", "Voir les raccourcis"},
            {"hack.keybinds.remove", "Supprimer les raccourcis"},
            {"hack.keybinds.disable-editor", "Désactiver dans l'éditeur"},
            {"hack.safety.disable-cheats", "Désactiver les cheats"},
            {"hack.safety.safe-mode", "Safe Mode forcé"},
            {"hack.safety.popup", "Popup Safe Mode"},
            {"hack.screenshot.take", "Capture"},
        };
        return t;
    }

    // Community translations: <config dir>/translations/<code>.json = { "name": "...", "strings": { key: text } }
    struct FileLanguage {
        Language lang;
        Table table;
    };

    static std::vector<FileLanguage> s_files;
    static std::vector<Language> s_languages;

    std::filesystem::path folder() {
        return Mod::get()->getConfigDir() / "translations";
    }

    static void loadFiles() {
        s_files.clear();
        std::error_code ec;
        for (auto& entry : std::filesystem::directory_iterator(folder(), ec)) {
            if (entry.path().extension() != ".json") continue;
            auto text = file::readString(entry.path());
            if (!text.isOk()) continue;
            auto json = matjson::parse(text.unwrap());
            if (!json.isOk() || !json.unwrap()["strings"].isObject()) {
                log::warn("Invalid translation file {}", entry.path().string());
                continue;
            }
            auto const root = json.unwrap();
            FileLanguage file;
            file.lang.code = entry.path().stem().string();
            if (file.lang.code == "en-GB" || file.lang.code == "fr-FR") continue; // built in
            file.lang.name = root["name"].asString().unwrapOr(file.lang.code);
            for (auto const& item : root["strings"]) {
                auto key = item.getKey();
                auto value = item.asString();
                if (key && value.isOk()) file.table[*key] = value.unwrap();
            }
            s_files.push_back(std::move(file));
        }
        s_languages = { {"en-GB", "English"}, {"fr-FR", "Français"} };
        for (auto const& file : s_files) s_languages.push_back(file.lang);
    }

    std::vector<Language> const& languages() {
        if (s_languages.empty()) loadFiles();
        return s_languages;
    }

    static int s_current = -1;

    void reload() {
        auto code = languages()[std::max(current(), 0)].code;
        loadFiles();
        s_current = 0;
        for (size_t i = 0; i < s_languages.size(); ++i) {
            if (s_languages[i].code == code) s_current = static_cast<int>(i);
        }
    }

    bool exportTemplate(std::vector<std::pair<std::string, std::string>> const& extra) {
        auto strings = matjson::Value::object();
        for (auto const& [key, text] : english()) strings[key] = text;
        for (auto const& [key, text] : extra) strings[key] = text;
        auto root = matjson::Value::object();
        root["name"] = "My language";
        root["strings"] = strings;
        std::error_code ec;
        std::filesystem::create_directories(folder(), ec);
        return file::writeString(folder() / "template.json.txt", root.dump()).isOk();
    }


    int current() {
        if (s_current < 0) {
            auto code = Mod::get()->getSavedValue<std::string>("language", "en-GB");
            s_current = 0;
            auto const& langs = languages();
            for (size_t i = 0; i < langs.size(); ++i) {
                if (langs[i].code == code) s_current = static_cast<int>(i);
            }
        }
        return s_current;
    }

    void set(int index) {
        auto const& langs = languages();
        if (index < 0 || index >= static_cast<int>(langs.size())) return;
        s_current = index;
        Mod::get()->setSavedValue("language", langs[index].code);
    }

    std::string const& tr(std::string_view key, std::string_view fallback) {
        int index = current();
        auto const& table = index == 1 ? french()
            : index >= 2 && index - 2 < static_cast<int>(s_files.size()) ? s_files[index - 2].table
            : english();
        std::string k(key);
        if (auto it = table.find(k); it != table.end()) return it->second;
        if (fallback.empty()) {
            if (auto it = english().find(k); it != english().end()) return it->second;
        }
        // keep fallbacks alive so we can hand out references
        static std::unordered_map<std::string, std::string> cache;
        auto [it, _] = cache.try_emplace(k, fallback.empty() ? k : std::string(fallback));
        return it->second;
    }
}
