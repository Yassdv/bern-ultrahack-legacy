// Auto-Update: checks the latest Bern Ultrahack release on GitHub at startup and offers to download it.
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/web.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("utility.auto-update");
constexpr auto ReleasesApi = "https://api.github.com/repos/Yassdv/Yassdv/releases/latest";

static void check(bool manual) {
    // beta builds come from the private repository, which the public releases API can't see
    if (Mod::get()->getVersion().getTag()) {
        if (manual) Notification::create("Beta build: new betas are shared by hand", NotificationIcon::Info)->show();
        return;
    }
    auto request = web::WebRequest().userAgent("BernUltrahack").get(ReleasesApi);
    async::spawn(std::move(request), [manual](web::WebResponse response) {
        std::optional<VersionInfo> latest;
        matjson::Value release;
        if (response.ok()) {
            if (auto json = response.json(); json.isOk()) {
                release = json.unwrap();
                if (auto tag = release["tag_name"].asString(); tag.isOk()) {
                    if (auto parsed = VersionInfo::parse(tag.unwrap()); parsed.isOk()) latest = parsed.unwrap();
                }
            }
        }
        if (!latest) {
            if (manual) Notification::create("No release found", NotificationIcon::Info)->show();
            return;
        }
        if (*latest <= Mod::get()->getVersion()) {
            if (manual) Notification::create("Bern Ultrahack is up to date", NotificationIcon::Success)->show();
            return;
        }
        auto url = release["html_url"].asString().unwrapOr("https://github.com/Yassdv/Yassdv/releases");
        createQuickPopup("Update available",
            fmt::format("Bern Ultrahack <cg>{}</c> is out (you have {}). Open the download page?",
                latest->toVString(), Mod::get()->getVersion().toVString()),
            "Later", "Open", [url](FLAlertLayer*, bool open) {
                if (open) web::openLinkInBrowser(url);
            });
    });
}

$execute {
    Registry::toggle("utility.auto-update", "Auto-Update", cat::Utility).def(true)
        .desc("Checks for a new version on GitHub when the game starts.");
    Registry::button("utility.check-update", "Check for Updates", cat::Utility, [] { check(true); });
}

$on_mod(Loaded) {
    queueInMainThread([] {
        if (s_hack) check(false);
    });
}
