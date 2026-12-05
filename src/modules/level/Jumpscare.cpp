// Jumpscare: sometimes, when you die, a face fills the screen with a loud sound.
// Put your own picture as "jumpscare.png" in the mod's config folder.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("level.jumpscare");
static bool s_triggered = false;

static CCSprite* scareSprite() {
    auto custom = Mod::get()->getConfigDir() / "jumpscare.png";
    std::error_code ec;
    if (std::filesystem::exists(custom, ec)) {
        if (auto sprite = CCSprite::create(custom.string().c_str())) return sprite;
    }
    return CCSprite::createWithSpriteFrameName("diffIcon_10_btn_001.png");
}

static void scare() {
    auto scene = CCDirector::get()->getRunningScene();
    auto sprite = scareSprite();
    if (!scene || !sprite) return;
    auto win = CCDirector::get()->getWinSize();
    auto size = sprite->getContentSize();
    sprite->setScale(std::max(win.width / size.width, win.height / size.height));
    sprite->setPosition({ win.width / 2.f, win.height / 2.f });
    sprite->setID("jumpscare"_spr);
    scene->addChild(sprite, 100000);
    sprite->runAction(CCSequence::create(
        CCDelayTime::create(s_hack->optNum("duration")),
        CCFadeOut::create(0.2f),
        CCRemoveSelf::create(),
        nullptr
    ));
    FMODAudioEngine::sharedEngine()->playEffect("explode_11.ogg", 1.f, 0.f, s_hack->optNum("volume"));
}

$execute {
    Registry::toggle("level.jumpscare", "Jumpscare", cat::Level)
        .desc("Random jumpscare when you die. Use your own picture: put jumpscare.png in the mod's config folder.")
        .floatOpt("chance", "Chance", 10.f, 1.f, 100.f, "%.0f%%")
        .floatOpt("duration", "Duration", 0.6f, 0.1f, 3.f, "%.1f s")
        .floatOpt("volume", "Volume", 1.f, 0.f, 1.f);
}

class $modify(JumpscarePlayLayer, PlayLayer) {
    void resetLevel() {
        PlayLayer::resetLevel();
        s_triggered = false;
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        if (!s_hack || s_triggered || !player || !player->m_isDead) return;
        s_triggered = true;
        static std::mt19937 rng{ std::random_device{}() };
        if (std::uniform_real_distribution<float>(0.f, 100.f)(rng) < s_hack->optNum("chance")) scare();
    }
};
