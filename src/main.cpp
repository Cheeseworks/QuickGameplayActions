#include <cw.h>

#include <rhatt/prelude.h>

#include <Geode/platform/platform.hpp>

#ifdef GEODE_IS_WINDOWS
#include <Geode/Geode.hpp>
#endif

#include <Geode/modify/PlayLayer.hpp>
#ifdef GEODE_IS_WINDOWS
#include <Geode/modify/UILayer.hpp>
#endif

using namespace geode::prelude;
using namespace cw::gps;

class $modify(ShortcutsPlayLayer, PlayLayer) {
    struct Fields final {
        ActionMenu* actMenu = nullptr;
    };

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto f = m_fields.self();

        f->actMenu = ActionMenu::create(this);

        m_uiLayer->addChild(f->actMenu, CW_HIGHEST_Z);
    }

#ifndef GEODE_IS_WINDOWS
    void togglePracticeMode(bool practiceMode) {
        PlayLayer::togglePracticeMode(practiceMode);
        toggleActMenuPractice(practiceMode);
    }
#endif

    void toggleActMenuPractice(bool on) {
        m_fields->actMenu->togglePractice(on);
    }
};

#ifdef GEODE_IS_WINDOWS  // i love mid inlines!!!
class $modify(ShortcutsUILayer, UILayer) {
    void toggleCheckpointsMenu(bool visible) {
        UILayer::toggleCheckpointsMenu(visible);
        if (auto pl = PlayLayer::get()) modify_cast<ShortcutsPlayLayer*>(pl)->toggleActMenuPractice(visible);
    }
};
#endif

$on_mod(Loaded) {
    (void)Mod::get()->registerCustomSettingType("kofi", &cw::KofiSettingV3::parse);
}