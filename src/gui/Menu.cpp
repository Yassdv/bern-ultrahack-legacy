#include "Menu.hpp"
#include "Theme.hpp"

#include <core/Registry.hpp>
#include <core/Keybinds.hpp>
#include <core/SafeMode.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <imgui-cocos.hpp>
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <unordered_map>

using namespace geode::prelude;

namespace bern::gui {
    struct WindowState {
        ImVec2 pos = { -1.f, -1.f };
        ImVec2 size = { 0.f, 0.f };
        float searchHeight = 0.f; // height while filtered by the search
        bool collapsed = false;
    };

    static std::unordered_map<std::string, WindowState> s_windows;
    constexpr int LayoutVersion = 3;
    static bool s_open = false;
    static float s_anim = 0.f;      // 0 = hidden, 1 = fully shown
    static int s_sortIn = -1;       // frames until an automatic sort (-1 = none)
    static bool s_forcePos = false; // apply stored positions next frame
    static bool s_applyCollapsed = true;
    static bool s_focusSearch = false;
    static bool s_showBinds = false;
    static ImVec2 s_lastDisplay = { 0.f, 0.f };
    static std::string s_search;
    static float s_autoWidth = 0.f; // window width picked by the automatic layout
    static std::unordered_map<std::string, ImVec2> s_searchPos; // packed positions of the search results

    static HackRef s_animations("menu.animations");
    static HackRef s_misc("menu.misc");
    static HackRef s_searchHack("menu.search");

    std::string& searchQuery() { return s_search; }

    bool consumeFocusSearch() {
        bool v = s_focusSearch;
        s_focusSearch = false;
        return v;
    }

    bool isOpen() { return s_open; }

    static bool misc(std::string_view key) {
        auto h = s_misc.get();
        return h && h->optBool(key);
    }

    static void loadLayout() {
        auto obj = Mod::get()->getSavedValue<matjson::Value>("windows", matjson::Value::object());
        bool any = false;
        for (auto& entry : obj) {
            auto key = entry.getKey();
            if (!key) continue;
            WindowState ws;
            ws.pos.x = static_cast<float>(entry["x"].asDouble().unwrapOr(-1.0));
            ws.pos.y = static_cast<float>(entry["y"].asDouble().unwrapOr(-1.0));
            ws.collapsed = entry["collapsed"].asBool().unwrapOr(false);
            s_windows[*key] = ws;
            any = true;
        }
        s_forcePos = true;
        s_applyCollapsed = true;
        // layout v3 (automatic columns and width): applied once to everyone, windows expanded
        if (Mod::get()->getSavedValue<int>("layout-version", 0) < LayoutVersion) {
            for (auto& [id, ws] : s_windows) ws.collapsed = false;
            any = false;
            Mod::get()->setSavedValue("layout-version", LayoutVersion);
        }
        // first launch: let windows measure themselves, then place them
        if (!any) s_sortIn = 3;
    }

    void saveLayout() {
        auto obj = matjson::Value::object();
        for (auto& [id, ws] : s_windows) {
            auto w = matjson::Value::object();
            w["x"] = ws.pos.x;
            w["y"] = ws.pos.y;
            w["collapsed"] = ws.collapsed;
            obj[id] = w;
        }
        Mod::get()->setSavedValue("windows", obj);
    }

    static float windowWidth() {
        if (misc("auto-width") && s_autoWidth > 0.f) return s_autoWidth;
        return 210.f * theme::scale();
    }

    static std::vector<std::string>& favouriteIds() {
        static std::vector<std::string> ids = Mod::get()->getSavedValue<std::vector<std::string>>("favourites", {});
        return ids;
    }

    bool isFavourite(std::string const& id) {
        auto& ids = favouriteIds();
        return std::find(ids.begin(), ids.end(), id) != ids.end();
    }

    void setFavourite(std::string const& id, bool favourite) {
        auto& ids = favouriteIds();
        std::erase(ids, id);
        if (favourite) ids.push_back(id);
        Mod::get()->setSavedValue("favourites", ids);
    }

    static std::vector<Hack*> hacksIn(std::string_view category) {
        std::vector<Hack*> out;
        if (category == cat::Favourites) {
            for (auto const& id : favouriteIds()) {
                if (auto hack = Registry::find(id)) out.push_back(hack);
            }
            return out;
        }
        for (auto& h : Registry::all()) {
            if (h.category == category) out.push_back(&h);
        }
        bool keepOrder = category == cat::Menu || category == cat::Favourites || category == cat::Safety || category == cat::Keybinds
            || category == cat::Screenshot || category == cat::Profiles;
        if (misc("sort-alpha") && !keepOrder) {
            std::stable_sort(out.begin(), out.end(), [](Hack* a, Hack* b) { return displayName(*a) < displayName(*b); });
        }
        return out;
    }

    // Columns across the screen, each window in the shortest column. With automatic width, picks the widest
    // windows that still let every column fit the screen height.
    static std::unordered_map<std::string, ImVec2> packWindows(std::vector<std::string_view> const& cats,
                                                               bool searching, float& widthOut) {
        auto display = ImGui::GetIO().DisplaySize;
        float sc = theme::scale(), gap = 4.f * sc;
        auto heightOf = [&](std::string_view c) {
            auto const& ws = s_windows[std::string(c)];
            float h = searching ? ws.searchHeight : ws.size.y;
            return std::min(h > 0.f ? h : ImGui::GetFrameHeight(), display.y - 2.f * gap);
        };
        auto simulate = [&](float width, int cols, std::unordered_map<std::string, ImVec2>* out) {
            std::vector<float> bottoms(cols, gap);
            float startX = std::max(gap, (display.x - cols * (width + gap) + gap) / 2.f);
            for (auto c : cats) {
                auto col = std::min_element(bottoms.begin(), bottoms.end()) - bottoms.begin();
                if (out) (*out)[std::string(c)] = { startX + col * (width + gap), bottoms[col] };
                bottoms[col] += heightOf(c) + gap;
            }
            return *std::max_element(bottoms.begin(), bottoms.end());
        };

        float width = windowWidth();
        int cols = std::max(1, static_cast<int>((display.x - gap) / (width + gap)));
        if (misc("auto-width") && !searching) {
            float minW = 180.f * sc, maxW = 250.f * sc;
            int maxCols = std::max(1, static_cast<int>((display.x - gap) / (minW + gap)));
            cols = maxCols;
            width = std::min(maxW, (display.x - gap * (maxCols + 1)) / maxCols);
            for (int n = 1; n <= maxCols; ++n) {
                float w = std::min(maxW, (display.x - gap * (n + 1)) / n);
                if (simulate(w, n, nullptr) <= display.y) {
                    cols = n;
                    width = w;
                    break;
                }
            }
        }
        std::unordered_map<std::string, ImVec2> pos;
        simulate(width, cols, &pos);
        widthOut = width;
        return pos;
    }

    void sortWindows() {
        std::vector<std::string_view> cats;
        for (auto category : cat::order()) {
            if (!hacksIn(category).empty()) cats.push_back(category);
        }
        float width = 0.f;
        auto pos = packWindows(cats, false, width);
        if (misc("auto-width")) s_autoWidth = width;
        for (auto& [id, p] : pos) s_windows[id].pos = p;
        s_forcePos = true;
        saveLayout();
    }

    void requestSort() {
        // not while the settings are being loaded: the saved layout stays
        if (ImGui::GetCurrentContext()) s_sortIn = 2;
    }

    void showKeybindList() { s_showBinds = true; }

    static float ease(float t) {
        float inv = 1.f - t;
        return 1.f - inv * inv * inv;
    }

    static void updateInputMode() {
        auto mode = s_open && misc("block-input") ? ImGuiCocos::InputMode::Blocking : ImGuiCocos::InputMode::Default;
        ImGuiCocos::get().setInputMode(mode);
    }

    void toggle() {
        s_open = !s_open;
        if (s_open) {
            ImGuiCocos::get().setVisible(true);
            // Pause Level on Open
            auto pl = PlayLayer::get();
            if (pl && Registry::on("menu.pause-level") && !pl->m_isPaused && !pl->m_hasCompletedLevel
                && !pl->m_levelEndAnimationStarted) {
                pl->pauseGame(false);
            }
            auto search = s_searchHack.get();
            s_focusSearch = search && search->optBool("auto-select");
        } else {
            keybinds::cancelCapture();
            saveLayout();
            (void) Mod::get()->saveData();
        }
        updateInputMode();
    }

    static bool anyMatch() {
        return std::ranges::any_of(Registry::all(), [](Hack const& h) { return matchesSearch(h, s_search); });
    }

    static void drawCategory(std::string_view category, float alpha, float offsetY) {
        auto hacks = hacksIn(category);
        if (hacks.empty()) return;

        bool searching = !s_search.empty();
        if (searching) {
            // the search box itself always stays, or the query could not be edited any more
            bool menu = category == cat::Menu;
            std::erase_if(hacks, [menu](Hack* h) { return !(menu && h->id == "menu.search") && !matchesSearch(*h, s_search); });
            if (hacks.empty()) return;
        }

        std::string id(category);
        auto& ws = s_windows[id];
        float width = windowWidth();
        auto display = ImGui::GetIO().DisplaySize;

        if (ws.pos.x < 0) {
            // never placed: rough grid until the first sort
            size_t index = std::find(cat::order().begin(), cat::order().end(), category) - cat::order().begin();
            ws.pos = { 4.f + (index % 8) * (width + 4.f), 4.f + (index / 8) * 300.f };
        }
        ws.pos.x = std::clamp(ws.pos.x, 0.f, std::max(0.f, display.x - 40.f));
        ws.pos.y = std::clamp(ws.pos.y, 0.f, std::max(0.f, display.y - 20.f));

        bool animating = alpha < 1.f;
        // search results are packed together; the saved layout comes back when the search is cleared
        auto searchPos = searching ? s_searchPos.find(id) : s_searchPos.end();
        if (searchPos != s_searchPos.end()) {
            ImGui::SetNextWindowPos({ searchPos->second.x, searchPos->second.y + offsetY }, ImGuiCond_Always);
        } else if (s_forcePos || animating) {
            ImGui::SetNextWindowPos({ ws.pos.x, ws.pos.y + offsetY }, ImGuiCond_Always);
        }
        if (searching) ImGui::SetNextWindowCollapsed(false, ImGuiCond_Always);
        else if (s_applyCollapsed) ImGui::SetNextWindowCollapsed(ws.collapsed, ImGuiCond_Always);

        ImGui::SetNextWindowSize({ width, 0.f }, ImGuiCond_Always);
        ImGui::SetNextWindowSizeConstraints({ width, 0.f }, { width, std::max(100.f, display.y - 8.f) });

        auto title = category == cat::Menu
            ? fmt::format("{} {}###bern-{}", tr("cat." + id), Mod::get()->getVersion().toVString(), id)
            : fmt::format("{}###bern-{}", tr("cat." + id), id);
        auto flags = ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar
            | ImGuiWindowFlags_NoFocusOnAppearing;
        if (ImGui::Begin(title.c_str(), nullptr, flags)) {
            // short accent mark at the left of the title
            auto wp = ImGui::GetWindowPos();
            float sc = theme::scale(), titleH = ImGui::GetFrameHeight();
            auto dl = ImGui::GetWindowDrawList();
            dl->PushClipRect(wp, { wp.x + width, wp.y + titleH }, false);
            dl->AddRectFilled({ wp.x + 4.f * sc, wp.y + titleH * 0.28f }, { wp.x + 6.5f * sc, wp.y + titleH * 0.72f },
                ImGui::GetColorU32(theme::accent()), 2.f * sc);
            dl->PopClipRect();
            ImGui::Dummy({ 0.f, 3.f * sc });
            for (auto hack : hacks) hackRow(*hack);
            if (searching && category == cat::Menu && !anyMatch()) {
                ImGui::TextDisabled("  %s", tr("ui.no-results").c_str());
            }
            ImGui::Dummy({ 0.f, 3.f * sc });
        }
        if (searching) {
            ws.searchHeight = ImGui::GetWindowSize().y;
        } else {
            if (!animating) ws.pos = ImGui::GetWindowPos();
            ws.collapsed = ImGui::IsWindowCollapsed();
            float height = ImGui::GetWindowSize().y;
            // a window got taller or shorter (collapsed, expanded): arrange again
            if (misc("auto-layout") && !animating && ws.size.y > 0.f && std::abs(height - ws.size.y) > 2.f && s_sortIn < 0) {
                s_sortIn = 1;
            }
            ws.size.y = height;
            ws.size.x = ImGui::GetWindowSize().x;
        }
        ImGui::End();
    }

    static void drawKeybindList() {
        if (!s_showBinds) return;
        float sc = theme::scale();
        ImGui::SetNextWindowSize({ 300 * sc, 0 }, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { 8 * sc, 6 * sc });
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, { 6 * sc, 4 * sc });
        if (ImGui::Begin(fmt::format("{}###bern-bind-list", tr("hack.keybinds.view", "View Keybinds")).c_str(), &s_showBinds,
                ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse)) {
            std::string removeId;
            for (auto& [id, bind] : keybinds::list()) {
                std::string name = id == keybinds::MenuId ? "Open Menu" : id;
                if (auto hack = Registry::find(id)) name = displayName(*hack);
                ImGui::PushID(id.c_str());
                ImGui::TextUnformatted(name.c_str());
                ImGui::SameLine(170 * sc);
                ImGui::TextColored(theme::accent(), "%s", bind.toString().c_str());
                if (id != keybinds::MenuId) {
                    ImGui::SameLine(ImGui::GetWindowWidth() - 28 * sc);
                    if (ImGui::SmallButton("x")) removeId = id;
                }
                ImGui::PopID();
            }
            if (!removeId.empty()) keybinds::clear(removeId);
        }
        ImGui::End();
        ImGui::PopStyleVar(2);
    }

    static void draw() {
        auto& io = ImGui::GetIO();
        if (io.DisplaySize.x != s_lastDisplay.x || io.DisplaySize.y != s_lastDisplay.y) {
            // window resized (not the first frame): lay the windows out again for the new size
            if (s_lastDisplay.y > 0.f && misc("auto-layout")) s_sortIn = 2;
            s_lastDisplay = io.DisplaySize;
            theme::apply();
        }
        theme::tick();

        float duration = s_animations.get() ? s_animations->value / 1000.f : 0.25f;
        float target = s_open ? 1.f : 0.f;
        if (duration <= 0.f) s_anim = target;
        else if (s_anim < target) s_anim = std::min(target, s_anim + io.DeltaTime / duration);
        else if (s_anim > target) s_anim = std::max(target, s_anim - io.DeltaTime / duration);

        if (!s_open && s_anim <= 0.f) {
            ImGuiCocos::get().setVisible(false);
            return;
        }

        if (s_sortIn > 0 && --s_sortIn == 0) {
            s_sortIn = -1;
            sortWindows();
        }

        float alpha = ease(s_anim);
        float offsetY = (1.f - alpha) * -30.f * theme::scale();
        if (auto dim = Registry::find("menu.dim"); dim && dim->isActive()) {
            auto shade = static_cast<int>(dim->optNum("amount") * 255.f * alpha);
            ImGui::GetBackgroundDrawList()->AddRectFilled({ 0, 0 }, io.DisplaySize, IM_COL32(4, 8, 14, shade));
        }
        bool searching = !s_search.empty();
        s_searchPos.clear();
        if (searching && misc("auto-layout")) {
            std::vector<std::string_view> cats;
            for (auto category : cat::order()) {
                auto hacks = hacksIn(category);
                bool menu = category == cat::Menu;
                if (std::any_of(hacks.begin(), hacks.end(), [menu](Hack* h) {
                        return (menu && h->id == "menu.search") || matchesSearch(*h, s_search);
                    })) {
                    cats.push_back(category);
                }
            }
            float width = 0.f;
            s_searchPos = packWindows(cats, true, width);
        }
        // leaving the search: back to the saved layout
        static bool wasSearching = false;
        if (wasSearching && !searching) s_forcePos = true;
        wasSearching = searching;

        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha);
        for (auto category : cat::order()) drawCategory(category, alpha, offsetY);
        drawKeybindList();
        ImGui::PopStyleVar();

        s_forcePos = false;
        s_applyCollapsed = false;
    }

    static void setupImGui() {
        auto& io = ImGui::GetIO();
        io.IniFilename = nullptr; // we keep our own layout
        auto font = (Mod::get()->getResourcesDir() / "Roboto-Medium.ttf").string();
        if (std::filesystem::exists(font)) {
            io.Fonts->AddFontFromFileTTF(font.c_str(), 16.f);
        }
        theme::apply();
        s_forcePos = true;
        s_applyCollapsed = true;
    }

    void init() {
        loadLayout();
        ImGuiCocos::get().setup(setupImGui).draw(draw);
        ImGuiCocos::get().setVisible(false);
        updateInputMode();
    }
}
