// Checkpoint Limit Bypass: practice mode keeps every checkpoint instead of dropping the oldest ones.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.checkpoint-limit");

$execute {
    Registry::toggle("level.checkpoint-limit", "Checkpoint Limit Bypass", cat::Level)
        .desc("Practice mode keeps all your checkpoints.");
}

class $modify(CheckpointLimitLayer, PlayLayer) {
    void storeCheckpoint(CheckpointObject* checkpoint) {
        if (!s_hack || !checkpoint) return PlayLayer::storeCheckpoint(checkpoint);
        // the game's version, without removing the oldest checkpoint
        m_checkpointArray->addObject(checkpoint);
        if (checkpoint->m_physicalCheckpointObject) addToSection(checkpoint->m_physicalCheckpointObject);
    }
};
