// Toolbox Button Bypass: more buttons per row and more rows in the editor's object toolbox.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/EditorOptionsLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("creator.toolbox-bypass");

$execute {
    Registry::toggle("creator.toolbox-bypass", "Toolbox Button Bypass", cat::Creator)
        .desc("Editor settings: up to 30 buttons per row and 12 rows.");
}

// GD stops at its limit; when a press changes nothing, we take the step ourselves.
// The arrow's side (left or right of the number) tells the direction.
static void extend(CCObject* sender, int& value, int before, int max, CCLabelBMFont* label) {
    auto arrow = typeinfo_cast<CCNode*>(sender);
    if (value != before || !arrow || !label) return;
    bool up = arrow->convertToWorldSpaceAR({ 0.f, 0.f }).x > label->convertToWorldSpaceAR({ 0.f, 0.f }).x;
    if (up && value < max) ++value;
    else if (!up && value > 1) --value;
    else return;
    label->setString(fmt::to_string(value).c_str());
}

class $modify(ToolboxOptions, EditorOptionsLayer) {
    void onButtonsPerRow(CCObject* sender) {
        int before = m_buttonsPerRow;
        EditorOptionsLayer::onButtonsPerRow(sender);
        if (s_hack) extend(sender, m_buttonsPerRow, before, 30, m_buttonsPerRowLabel);
    }

    void onButtonRows(CCObject* sender) {
        int before = m_buttonRows;
        EditorOptionsLayer::onButtonRows(sender);
        if (s_hack) extend(sender, m_buttonRows, before, 12, m_buttonRowsLabel);
    }
};
