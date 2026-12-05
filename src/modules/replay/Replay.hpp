#pragma once

// Replay data shared by the bot, the file buttons and the status line.
#include <Geode/Result.hpp>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

class GJBaseGameLayer;

namespace bern::replay {
    // One button change on a physics tick.
    struct Input {
        uint32_t frame = 0;
        uint8_t button = 1; // 1 jump, 2 left, 3 right
        bool player2 = false;
        bool down = false;
    };

    struct Replay {
        std::string levelName;
        uint32_t levelId = 0;
        float framerate = 240.f; // physics ticks per second when recorded
        int64_t seed = 0;
        float duration = 0.f;    // seconds
        std::vector<Input> inputs; // sorted by frame

        void clear();
        // Inserts after any input already on the same frame.
        void add(Input input);
        // Inserts before the inputs already on that frame.
        void addFirst(Input input);
        // Drops every input after `frame`.
        void trimAfter(uint32_t frame);
        uint32_t lastFrame() const;
    };

    Replay& current();
    std::string& fileName(); // name without extension, saved between sessions
    std::filesystem::path folder();
    // Full path of a name; `gdr` picks the extension.
    std::filesystem::path pathFor(std::string const& name, bool gdr);
    bool useGdr(); // "Format" option of Save

    // .gdr = GDR v1 (MessagePack), .json = the same fields as text. Load accepts both.
    geode::Result<> save(Replay const& replay, std::filesystem::path const& path);
    geode::Result<Replay> load(std::filesystem::path const& path);
    // The same in memory (ReplayFormat.cpp).
    std::string toJsonText(Replay const& replay);
    std::vector<uint8_t> toGdr(Replay const& replay);
    geode::Result<Replay> parse(std::vector<uint8_t> const& data);

    // Bot state (ReplayBot.cpp)
    bool recording();
    bool playing();
    size_t nextInput(); // playback position in inputs
    float tickRate();   // current physics ticks per second (240 or Physics TPS)
}

namespace bern::input {
    // Who triggered the handleButton call in progress.
    enum class Source { Game, Bot, Clicker, Precise };

    Source current();
    // Calls handleButton (through every hook) marked with `source`.
    void press(GJBaseGameLayer* layer, Source source, bool down, int button, bool player1);
}
