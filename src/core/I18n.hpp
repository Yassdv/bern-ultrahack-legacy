#pragma once

#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace bern::i18n {
    struct Language {
        std::string code; // "en-GB", "fr-FR"
        std::string name;
    };

    std::vector<Language> const& languages();
    int current();
    void set(int index);

    // Community translations (<config dir>/translations/<code>.json)
    std::filesystem::path folder();
    void reload();
    // Writes every English string (+ `extra`, e.g. hack names) to translations/template.json.txt
    bool exportTemplate(std::vector<std::pair<std::string, std::string>> const& extra);

    // Translated string for `key`, or `fallback` (or the key itself) when missing.
    std::string const& tr(std::string_view key, std::string_view fallback = {});
}

// Short alias used everywhere in the UI code.
inline std::string const& tr(std::string_view key, std::string_view fallback = {}) {
    return bern::i18n::tr(key, fallback);
}
