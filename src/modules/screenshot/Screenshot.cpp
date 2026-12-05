// Screenshot of the game (without the menu): save as PNG and/or copy to the clipboard.
#include <core/Registry.hpp>
#include <core/I18n.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/CCEGLView.hpp>
#include <imgui.h>
#include <cstring>
#include <ctime>
#include <thread>

#ifdef GEODE_IS_WINDOWS
#include <Windows.h>
#endif

using namespace geode::prelude;
using namespace bern;

static bool s_pending = false;
static HackRef s_mode("screenshot.mode");

static std::filesystem::path screenshotDir() {
    return Mod::get()->getSaveDir() / "screenshots";
}

static void drawMode() {
    auto hack = s_mode.get();
    auto opt = hack ? hack->option("mode") : nullptr;
    if (!opt) return;
    int current = static_cast<int>(opt->vNum);
    auto preview = fmt::format("Mode: {}", opt->choices[current]);
    if (ImGui::BeginCombo("##shot-mode", preview.c_str())) {
        for (size_t i = 0; i < opt->choices.size(); ++i) {
            if (ImGui::Selectable(opt->choices[i].c_str(), static_cast<int>(i) == current)) {
                opt->vNum = static_cast<float>(i);
                Registry::optionChanged(*hack);
            }
        }
        ImGui::EndCombo();
    }
}

$execute {
    Registry::button("screenshot.take", "Screenshot", cat::Screenshot, [] { s_pending = true; })
        .desc("Captures the game without the menu. Bind it to a key for quick captures.");
    Registry::custom("screenshot.mode", "Mode", cat::Screenshot, drawMode)
        .comboOpt("mode", "Mode", { "Save & copy", "Save", "Copy" }, 0);
    Registry::button("screenshot.folder", "Open Folder", cat::Screenshot, [] {
        std::error_code ec;
        std::filesystem::create_directories(screenshotDir(), ec);
        file::openFolder(screenshotDir());
    });
}

#ifdef GEODE_IS_WINDOWS
// Clipboard wants a bottom-up BGRA DIB, which is how OpenGL hands us the rows already.
static bool copyToClipboard(std::vector<uint8_t> const& rgba, int w, int h) {
    size_t pixels = static_cast<size_t>(w) * h * 4;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + pixels);
    if (!mem) return false;
    auto ptr = static_cast<uint8_t*>(GlobalLock(mem));
    BITMAPINFOHEADER header{};
    header.biSize = sizeof(BITMAPINFOHEADER);
    header.biWidth = w;
    header.biHeight = h;
    header.biPlanes = 1;
    header.biBitCount = 32;
    header.biCompression = BI_RGB;
    std::memcpy(ptr, &header, sizeof(header));
    auto dst = ptr + sizeof(header);
    for (size_t i = 0; i < pixels; i += 4) {
        dst[i + 0] = rgba[i + 2];
        dst[i + 1] = rgba[i + 1];
        dst[i + 2] = rgba[i + 0];
        dst[i + 3] = 255;
    }
    GlobalUnlock(mem);

    if (!OpenClipboard(nullptr)) {
        GlobalFree(mem);
        return false;
    }
    EmptyClipboard();
    bool ok = SetClipboardData(CF_DIB, mem) != nullptr;
    CloseClipboard();
    if (!ok) GlobalFree(mem);
    return ok;
}
#endif

static bool savePng(std::vector<uint8_t> const& bottomUp, int w, int h, std::filesystem::path const& path) {
    // CCImage expects top-down rows
    std::vector<uint8_t> topDown(bottomUp.size());
    size_t stride = static_cast<size_t>(w) * 4;
    for (int y = 0; y < h; ++y) {
        std::memcpy(&topDown[y * stride], &bottomUp[(h - 1 - y) * stride], stride);
    }
    auto image = new CCImage();
    bool ok = image->initWithImageData(topDown.data(), static_cast<int>(topDown.size()), CCImage::kFmtRawData, w, h, 8)
        && image->saveToFile(path.string().c_str(), true);
    image->release();
    return ok;
}

static void capture() {
    auto size = CCEGLView::get()->getFrameSize() * geode::utils::getDisplayFactor();
    int w = static_cast<int>(size.width);
    int h = static_cast<int>(size.height);
    if (w <= 0 || h <= 0) return;

    std::vector<uint8_t> pixels(static_cast<size_t>(w) * h * 4);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());

    int mode = static_cast<int>(s_mode.get() ? s_mode->optNum("mode") : 0);
    bool save = mode == 0 || mode == 1;
    bool copy = mode == 0 || mode == 2;

    auto now = std::time(nullptr);
    std::tm local{};
#ifdef GEODE_IS_WINDOWS
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char name[64];
    std::strftime(name, sizeof(name), "%Y-%m-%d_%H-%M-%S.png", &local);
    auto path = screenshotDir() / name;

    // PNG encoding is slow, keep it off the render thread
    std::thread([pixels = std::move(pixels), w, h, save, copy, path] {
        bool ok = true;
        if (save) {
            std::error_code ec;
            std::filesystem::create_directories(path.parent_path(), ec);
            ok = savePng(pixels, w, h, path) && ok;
        }
#ifdef GEODE_IS_WINDOWS
        if (copy) ok = copyToClipboard(pixels, w, h) && ok;
#endif
        queueInMainThread([ok, save] {
            auto msg = !ok ? tr("shot.failed") : save ? tr("shot.saved") : tr("shot.copied");
            Notification::create(msg, ok ? NotificationIcon::Success : NotificationIcon::Error)->show();
        });
    }).detach();
}

class $modify(ScreenshotEGLView, CCEGLView) {
    static void onModify(auto& self) {
        // run before the menu is drawn so it never ends up in the picture
        (void) self.setHookPriorityPre("cocos2d::CCEGLView::swapBuffers", Priority::VeryEarly);
    }

    void swapBuffers() {
        if (s_pending) {
            s_pending = false;
            capture();
        }
        CCEGLView::swapBuffers();
    }
};
