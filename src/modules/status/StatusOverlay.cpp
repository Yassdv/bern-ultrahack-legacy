// Status overlay: text lines stacked in the corners of the level (FPS, CPS, attempts...).
// Each line lives in its own file and registers itself with status::addItem.
#include "Status.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;
using namespace bern;

namespace {
    struct Item {
        Hack* hack;
        int order;
        status::Provider provider;
        status::ColorProvider color;
    };

    float s_reserved[4] = {};

    std::vector<Item>& items() {
        static std::vector<Item> list;
        return list;
    }

    // name shown in the menu, file in GD's resources
    constexpr std::pair<const char*, const char*> Fonts[] = {
        { "Big", "bigFont.fnt" },
        { "Chat", "chatFont.fnt" },
        { "Gold", "goldFont.fnt" },
        { "Pusab", "gjFont01.fnt" },
        { "Oxygene", "gjFont02.fnt" },
        { "Lexend", "gjFont03.fnt" },
        { "Aller", "gjFont04.fnt" },
        { "Nunito", "gjFont05.fnt" },
    };
}

static HackRef s_settings("status.settings");
static HackRef s_hide("status.hide");

namespace bern::status {
    HackBuilder addItem(std::string id, std::string name, int order, Corner corner,
                        std::string format, Provider provider, ColorProvider color) {
        auto builder = Registry::toggle(std::move(id), std::move(name), cat::Status);
        builder.comboOpt("position", "Position", { "Top Left", "Top Right", "Bottom Left", "Bottom Right" }, corner)
               .textOpt("format", "Format ({} = value)", std::move(format));
        items().push_back({ &builder.get(), order, std::move(provider), std::move(color) });
        return builder;
    }

    void setReserved(Corner corner, float height) {
        s_reserved[corner] = height;
    }

    std::string formatTime(double seconds, bool millis) {
        if (seconds < 0) seconds = 0;
        auto total = static_cast<long long>(seconds);
        int h = static_cast<int>(total / 3600), m = static_cast<int>(total / 60 % 60), s = static_cast<int>(total % 60);
        auto out = h > 0 ? fmt::format("{}:{:02}:{:02}", h, m, s) : fmt::format("{}:{:02}", m, s);
        if (millis) out += fmt::format(".{:03}", static_cast<int>((seconds - total) * 1000));
        return out;
    }
}

$execute {
    std::vector<std::string> fonts;
    for (auto& [name, file] : Fonts) fonts.push_back(name);
    Registry::custom("status.settings", "Status Settings", cat::Status, nullptr)
        .desc("Font, size, opacity and colour of every status line.")
        .comboOpt("font", "Font", fonts, 0)
        .floatOpt("scale", "Scale", 0.4f, 0.15f, 1.5f)
        .floatOpt("opacity", "Opacity", 0.6f, 0.05f, 1.f)
        .floatOpt("spacing", "Line spacing", 1.f, 0.5f, 2.f)
        .colorOpt("color", "Colour", 0xFFFFFF);
    Registry::toggle("status.hide", "Hide Status", cat::Status)
        .desc("Hides every status line at once (the Cheat Indicator stays visible).");
    status::addItem("status.message", "Message", 100, status::BottomLeft, "Bern Ultrahack", nullptr)
        .desc("Shows your own text. Edit it in the Format option.");
}

static std::string applyFormat(std::string const& format, std::string const& value) {
    std::string out = format;
    for (size_t pos = out.find("{}"); pos != std::string::npos; pos = out.find("{}", pos + value.size())) {
        out.replace(pos, 2, value);
    }
    return out;
}

class StatusOverlayNode : public CCNode {
    std::vector<CCLabelBMFont*> m_labels; // same index as items()
    int m_font = -1;

public:
    static StatusOverlayNode* create() {
        auto ret = new StatusOverlayNode();
        if (ret->init()) {
            ret->autorelease();
            ret->scheduleUpdate();
            return ret;
        }
        delete ret;
        return nullptr;
    }

    void rebuild(int font) {
        m_font = font;
        this->removeAllChildren();
        m_labels.clear();
        for (size_t i = 0; i < items().size(); ++i) {
            auto label = CCLabelBMFont::create("", Fonts[font].second);
            label->setVisible(false);
            this->addChild(label);
            m_labels.push_back(label);
        }
    }

    void update(float) override {
        auto pl = PlayLayer::get();
        auto settings = s_settings.get();
        if (!pl || !settings) return;

        int font = std::clamp(static_cast<int>(settings->optNum("font")), 0, static_cast<int>(std::size(Fonts)) - 1);
        if (font != m_font) rebuild(font);

        float scale = settings->optNum("scale");
        auto opacity = static_cast<GLubyte>(settings->optNum("opacity") * 255);
        float spacing = settings->optNum("spacing");
        auto rgb = static_cast<uint32_t>(settings->optNum("color"));
        ccColor3B color = { static_cast<GLubyte>(rgb >> 16), static_cast<GLubyte>(rgb >> 8), static_cast<GLubyte>(rgb) };
        bool hidden = static_cast<bool>(s_hide);

        auto win = CCDirector::get()->getWinSize();
        float offset[4];
        for (int c = 0; c < 4; ++c) offset[c] = 2.f + s_reserved[c];
        // bottom corners stack upwards, so walk them in reverse order
        auto const& list = items();
        for (int pass = 0; pass < 2; ++pass) {
            for (size_t n = 0; n < list.size(); ++n) {
                size_t i = pass == 0 ? n : list.size() - 1 - n;
                auto& item = list[i];
                auto label = m_labels[i];
                int corner = static_cast<int>(item.hack->optNum("position"));
                bool top = corner == status::TopLeft || corner == status::TopRight;
                if (top != (pass == 0)) continue;

                std::string text;
                bool show = !hidden && item.hack->isActive();
                if (show) {
                    auto const& format = item.hack->optText("format");
                    if (item.provider) {
                        auto value = item.provider(pl);
                        show = !value.empty();
                        if (show) text = applyFormat(format, value);
                    } else {
                        text = format;
                        show = !text.empty();
                    }
                }
                label->setVisible(show);
                if (!show) continue;

                if (text != label->getString()) label->setString(text.c_str());
                label->setScale(scale);
                label->setOpacity(opacity);
                int custom = item.color ? item.color() : -1;
                label->setColor(custom < 0 ? color : ccColor3B{
                    static_cast<GLubyte>(custom >> 16), static_cast<GLubyte>(custom >> 8), static_cast<GLubyte>(custom) });

                bool right = corner == status::TopRight || corner == status::BottomRight;
                label->setAnchorPoint({ right ? 1.f : 0.f, top ? 1.f : 0.f });
                float x = right ? win.width - 3.f : 3.f;
                float y = top ? win.height - offset[corner] : offset[corner];
                label->setPosition({ x, y });
                offset[corner] += label->getScaledContentSize().height * spacing;
            }
        }
    }
};

$on_mod(Loaded) {
    std::stable_sort(items().begin(), items().end(), [](Item const& a, Item const& b) { return a.order < b.order; });
}

class $modify(StatusPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        if (auto node = StatusOverlayNode::create()) {
            node->setID("status-overlay"_spr);
            node->setZOrder(999);
            this->addChild(node);
        }
        return true;
    }
};
