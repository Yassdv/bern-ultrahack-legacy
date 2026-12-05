// Smooth Editor Trail: the playtest trail gets a point every frame (smooth curves).
// Multiple Editor Trails: the trails of your previous playtests stay visible.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <deque>

using namespace geode::prelude;
using namespace bern;

static HackRef s_smooth("creator.smooth-trail");
static HackRef s_multi("creator.multiple-trails");
static std::deque<std::vector<CCPoint>> s_trails;
constexpr int TrailTag = 0xB3A1;

static void redraw() {
    auto editor = LevelEditorLayer::get();
    if (!editor || !editor->m_objectLayer) return;
    auto node = static_cast<CCDrawNode*>(editor->m_objectLayer->getChildByTag(TrailTag));
    if (!s_multi) {
        if (node) node->removeFromParent();
        return;
    }
    if (!node) {
        node = CCDrawNode::create();
        node->setTag(TrailTag);
        editor->m_objectLayer->addChild(node, 1000);
    }
    node->clear();
    // older trails are fainter
    float count = static_cast<float>(s_trails.size());
    for (size_t t = 0; t < s_trails.size(); ++t) {
        float alpha = 0.25f + 0.5f * (t + 1) / count;
        ccColor4F color{ 0.35f, 0.75f, 1.f, alpha };
        auto const& points = s_trails[t];
        for (size_t i = 1; i < points.size(); ++i) node->drawSegment(points[i - 1], points[i], 1.f, color);
    }
}

$execute {
    Registry::toggle("creator.smooth-trail", "Smooth Editor Trail", cat::Creator)
        .desc("The playtest trail is updated every frame instead of every few frames.");
    Registry::toggle("creator.multiple-trails", "Multiple Editor Trails", cat::Creator)
        .desc("Keeps the trails of your previous playtests on screen.")
        .intOpt("count", "Trails kept", 3, 1, 10)
        .onChange([](Hack&) { redraw(); });
}

class $modify(EditorTrailsLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        s_trails.clear();
        return LevelEditorLayer::init(level, noUI);
    }

    void postUpdate(float dt) {
        if (s_smooth) m_trailTimer = 0.1f; // forces a trail point this frame
        LevelEditorLayer::postUpdate(dt);
    }

    void onPlaytest() {
        if (s_multi && m_playerPoints.size() > 1) {
            s_trails.emplace_back(m_playerPoints.begin(), m_playerPoints.end());
            while (s_trails.size() > static_cast<size_t>(s_multi->optNum("count"))) s_trails.pop_front();
            redraw();
        }
        LevelEditorLayer::onPlaytest();
    }
};
