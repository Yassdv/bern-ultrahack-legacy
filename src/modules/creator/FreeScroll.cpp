// Free Scroll: no camera limits in the editor.
// Editor Extension: keeps the limits on the left and bottom, but lets you go 10x further right and up.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

static HackRef s_free("creator.free-scroll");
static HackRef s_extension("creator.editor-extension");

$execute {
    Registry::toggle("creator.free-scroll", "Free Scroll", cat::Creator)
        .desc("Removes every camera limit in the editor.");
    Registry::toggle("creator.editor-extension", "Editor Extension", cat::Creator)
        .desc("Lets the editor camera go much further right and up (10x the normal area).");
}

class $modify(FreeScrollEditorUI, EditorUI) {
    void constrainGameLayerPosition(float x, float y) {
        if (s_free) return;
        auto layer = m_editorLayer ? m_editorLayer->m_objectLayer : nullptr;
        if (!s_extension || !layer) return EditorUI::constrainGameLayerPosition(x, y);

        auto wanted = layer->getPosition();
        EditorUI::constrainGameLayerPosition(x, y);
        auto clamped = layer->getPosition();
        // the layer moves left/down when the camera goes right/up: only relax those limits
        float scale = layer->getScale();
        float extraX = 240000.f * 9.f * scale;
        float extraY = 30000.f * 9.f * scale;
        if (wanted.x < clamped.x) clamped.x = std::max(wanted.x, clamped.x - extraX);
        if (wanted.y < clamped.y) clamped.y = std::max(wanted.y, clamped.y - extraY);
        layer->setPosition(clamped);
    }
};
