// Replay data and files. Both formats hold the GDR v1 fields, so other bots can read them.
#include "Replay.hpp"
#include <core/Registry.hpp>
#include <core/SafeMode.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace bern::replay {
    Replay& current() {
        static Replay replay;
        return replay;
    }

    std::string& fileName() {
        static std::string name = Mod::get()->getSavedValue<std::string>("replay-name", "replay");
        return name;
    }

    std::filesystem::path folder() {
        return Mod::get()->getSaveDir() / "replays";
    }

    std::filesystem::path pathFor(std::string const& name, bool gdr) {
        return folder() / (name + (gdr ? ".gdr" : ".json"));
    }

    bool useGdr() {
        auto hack = Registry::find("replay.save");
        return !hack || hack->optNum("format") == 0;
    }

    float tickRate() {
        auto tps = Registry::find("display.tps");
        if (tps && tps->isActive() && safe::cheatsPermitted()) return tps->optNum("tps");
        return 240.f;
    }

    Result<> save(Replay const& replay, std::filesystem::path const& path) {
        std::error_code ec;
        std::filesystem::create_directories(path.parent_path(), ec);
        if (path.extension() == ".json") return file::writeString(path, toJsonText(replay));
        return file::writeBinary(path, toGdr(replay));
    }

    Result<Replay> load(std::filesystem::path const& path) {
        auto bytes = file::readBinary(path);
        if (!bytes.isOk()) return Err("can't read the file");
        return parse(bytes.unwrap());
    }
}

namespace bern::input {
    static Source s_source = Source::Game;

    Source current() {
        return s_source;
    }

    void press(GJBaseGameLayer* layer, Source source, bool down, int button, bool player1) {
        if (!layer) return;
        auto previous = s_source;
        s_source = source;
        layer->handleButton(down, button, player1);
        s_source = previous;
    }
}
