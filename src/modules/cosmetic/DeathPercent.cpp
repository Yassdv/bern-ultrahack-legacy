// Death Percent: the percentage you died at pops up next to the player.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.death-percent");

$execute {
    Registry::toggle("cosmetic.death-percent", "Death Percent", cat::Cosmetic)
        .desc("Shows the percentage you died at next to the player for a moment.")
        .intOpt("decimals", "Decimals", 0, 0, 3);
}

class $modify(DeathPercentLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        bool wasDead = player && player->m_isDead;
        PlayLayer::destroyPlayer(player, object);
        // Noclip and the start-of-level anticheat spike don't kill
        if (!s_hack || !player || wasDead || !player->m_isDead || m_level->isPlatformer()) return;

        int decimals = static_cast<int>(s_hack->optNum("decimals"));
        auto text = fmt::format("{:.{}f}%", std::clamp(this->getCurrentPercent(), 0.f, 100.f), decimals);
        auto label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
        label->setScale(0.5f);
        auto world = m_objectLayer->convertToWorldSpace(player->getPosition());
        label->setPosition(this->convertToNodeSpace(world) + CCPoint{ 0.f, 25.f });
        label->setID("death-percent"_spr);
        this->addChild(label, 1000);
        label->runAction(CCSequence::create(
            CCSpawn::create(CCMoveBy::create(0.8f, { 0.f, 15.f }), CCFadeOut::create(0.8f), nullptr),
            CCRemoveSelf::create(), nullptr));
    }
};
