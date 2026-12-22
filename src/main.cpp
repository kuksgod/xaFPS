#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(XaFpsPlayLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();

        auto mod = Mod::get();
        if (!mod->getSettingValue<bool>("enabled")) {
            CCDirector::sharedDirector()->setAnimationInterval(1.0 / 60.0);
            return;
        }

        int targetFps = static_cast<int>(mod->getSettingValue<int64_t>("fps"));
        if (targetFps < 60) targetFps = 60;
        if (targetFps > 120) targetFps = 120;

        CCDirector::sharedDirector()->setAnimationInterval(1.0 / static_cast<double>(targetFps));
    }
};
