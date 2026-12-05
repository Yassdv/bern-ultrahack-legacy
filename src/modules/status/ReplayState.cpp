// Replay State: shows what the replay bot is doing (only while recording or playing).
#include "Status.hpp"
#include <modules/replay/Replay.hpp>

#include <Geode/Geode.hpp>

using namespace geode::prelude;
using namespace bern;

$execute {
    status::addItem("status.replay", "Replay State", 97, status::BottomRight, "{}", [](PlayLayer* pl) -> std::string {
        auto& r = replay::current();
        auto frame = pl->m_gameState.m_currentProgress;
        if (replay::recording()) return fmt::format("Recording | frame {} | {} inputs", frame, r.inputs.size());
        if (!replay::playing()) return "";
        if (replay::nextInput() >= r.inputs.size()) return fmt::format("Playing | frame {} | done", frame);
        return fmt::format("Playing | frame {} | {}/{}", frame, replay::nextInput(), r.inputs.size());
    })
        .def(true)
        .desc("Shows the replay bot state while recording or playing.");
}
