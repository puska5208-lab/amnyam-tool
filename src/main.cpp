#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
    struct Fields {
        CCSprite* icon = nullptr;
        CCPoint touchStart;
        CCPoint touchOffset;
        bool dragging = false;
        bool moved = false;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto size = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::create("amnyam.png"_spr);

        if (!sprite) {
            log::error("Amnyam PNG not found!");
            return true;
        }

        sprite->setScale(
            48.f / sprite->getContentSize().width
        );

        float x = Mod::get()->getSavedValue<float>(
            "icon-x", size.width - 35.f
        );

        float y = Mod::get()->getSavedValue<float>(
            "icon-y", size.height / 2.f
        );

        float halfW = sprite->getContentSize().width *
            sprite->getScale() / 2.f;

        float halfH = sprite->getContentSize().height *
            sprite->getScale() / 2.f;

        x = std::clamp(x, halfW, size.width - halfW);
        y = std::clamp(y, halfH, size.height - halfH);

        sprite->setPosition({x, y});

        this->addChild(sprite, 1000);
        m_fields->icon = sprite;

        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto icon = m_fields->icon;

        if (icon) {
            auto point = this->convertToNodeSpace(
                touch->getLocation()
            );

            if (icon->boundingBox().containsPoint(point)) {
                m_fields->touchStart = touch->getLocation();
                m_fields->touchOffset = icon->getPosition() - point;
                m_fields->dragging = true;
                m_fields->moved = false;
                return true;
            }
        }

        return EditorUI::ccTouchBegan(touch, event);
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        if (!m_fields->dragging) {
            EditorUI::ccTouchMoved(touch, event);
            return;
        }

        auto icon = m_fields->icon;
        if (!icon)
            return;

        auto current = touch->getLocation();

        float dx = current.x - m_fields->touchStart.x;
        float dy = current.y - m_fields->touchStart.y;

        if (std::sqrt(dx * dx + dy * dy) > 8.f)
            m_fields->moved = true;

        if (!m_fields->moved)
            return;

        auto point = this->convertToNodeSpace(current);
        auto pos = point + m_fields->touchOffset;
        auto size = CCDirector::get()->getWinSize();

        float halfW = icon->getContentSize().width *
            icon->getScale() / 2.f;

        float halfH = icon->getContentSize().height *
            icon->getScale() / 2.f;

        pos.x = std::clamp(pos.x, halfW, size.width - halfW);
        pos.y = std::clamp(pos.y, halfH, size.height - halfH);

        icon->setPosition(pos);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (!m_fields->dragging) {
            EditorUI::ccTouchEnded(touch, event);
            return;
        }

        auto icon = m_fields->icon;

        if (m_fields->moved && icon) {
            auto pos = icon->getPosition();

            Mod::get()->setSavedValue<float>("icon-x", pos.x);
            Mod::get()->setSavedValue<float>("icon-y", pos.y);
        }
        else if (!m_fields->moved) {
            FLAlertLayer::create(
                "Amnyam Tool",
                "AMNYAM TOOL IS READY!",
                "OK"
            )->show();
        }

        m_fields->dragging = false;
    }

    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override {
        if (!m_fields->dragging) {
            EditorUI::ccTouchCancelled(touch, event);
            return;
        }

        auto icon = m_fields->icon;

        if (m_fields->moved && icon) {
            auto pos = icon->getPosition();

            Mod::get()->setSavedValue<float>("icon-x", pos.x);
            Mod::get()->setSavedValue<float>("icon-y", pos.y);
        }

        m_fields->dragging = false;
    }
};
