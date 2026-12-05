// Shows the percentage with decimals (e.g. 54.37%).
#include <core/Registry.hpp>

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;
using namespace bern;

static HackRef s_hack("cosmetic.accurate-percentage");

$execute {
    Registry::toggle("cosmetic.accurate-percentage", "Accurate Percentage", cat::Cosmetic)
        .desc("Shows the progress percentage with decimals.")
        .intOpt("decimals", "Decimals", 2, 1, 6);
}

class $modify(AccuratePercentPlayLayer, PlayLayer) {
    void updateProgressbar() {
        PlayLayer::updateProgressbar();
        if (!s_hack || !m_percentageLabel || m_level->isPlatformer()) return;
        int decimals = static_cast<int>(s_hack->optNum("decimals"));
        float percent = std::clamp(this->getCurrentPercent(), 0.f, 100.f);
        m_percentageLabel->setString(fmt::format("{:.{}f}%", percent, decimals).c_str());
    }
};
