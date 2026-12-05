// Text Length: text fields accept any length, and optionally any character.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCTextInputNode.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("bypass.text-length");

$execute {
    Registry::toggle("bypass.text-length", "Text Length", cat::Bypass)
        .desc("Removes the character limit of text fields.")
        .toggleOpt("chars", "Allow any character", false);
}

class $modify(TextLengthInput, CCTextInputNode) {
    void updateLabel(gd::string text) {
        if (s_hack) {
            setMaxLabelLength(99999);
            if (s_hack->optBool("chars")) {
                setAllowedChars("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
                                " !\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~");
            }
        }
        CCTextInputNode::updateLabel(text);
    }
};
