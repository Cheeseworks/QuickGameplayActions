#pragma once

#include <Geode/Geode.hpp>

namespace cw::gps::ui {
    class ActionMenu final : public cocos2d::CCLayer {
    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;  // old relic (too lazy to turn back into members) :3

        struct ActionItem final {
            bool enabled;
            geode::ZStringView sprite;
            std::string id;
            geode::Button::ButtonCallback callback;
            float scale = 1.0f;
        };

    protected:
        ActionMenu();
        ~ActionMenu();

        void setOpacity(GLubyte opacity);

        void setScale(float scale) override;
        void setVisible(bool visible) override;

        bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;
        void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;
        void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent*) override;

        bool init(PlayLayer* pl);

    public:
        static ActionMenu* create(PlayLayer* pl);

        void togglePractice(bool on);
    };
};