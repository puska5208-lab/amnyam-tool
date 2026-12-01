#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
    struct Fields {
        CCSprite* icon = nullptr;
        CCPoint touchOffset;
        CCPoint touchStart;
        bool dragging = false;
        bool moved = false;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::create("amnyam.png"_spr);

        if (!sprite) {
            log::error("Amnyam PNG not found!");
            return true;
        }

        sprite->setScale(48.f / sprite->getContentSize().width);

        auto halfW = sprite->getContentSize().width * sprite->getScale() / 2.f;
        auto halfH = sprite->getContentSize().height * sprite->getScale() / 2.f;

        float savedX = Mod::get()->getSavedValue<float>(
            "icon-x", winSize.width - 35.f
        );
        float savedY = Mod::get()->getSavedValue<float>(
            "icon-y", winSize.height / 2.f
        );

        savedX = std::max(halfW, std::min(savedX, winSize.width - halfW));
        savedY = std::max(halfH, std::min(savedY, winSize.height - halfH));

        sprite->setPosition({savedX, savedY});

        this->addChild(sprite, 1000);
        m_fields->icon = sprite;

        auto listener = EventListenerTouchOneByOne::create();
        listener->setSwallowTouches(true);

        listener->onTouchBegan = [this](Touch* touch, Event*) {
            auto icon = m_fields->icon;
            if (!icon)
                return false;

            auto point = icon->getParent()->convertToNodeSpace(
                touch->getLocation()
            );

            if (!icon->getBoundingBox().containsPoint(point))
                return false;

            m_fields->touchStart = touch->getLocation();
            m_fields->touchOffset = icon->getPosition() - point;
            m_fields->dragging = true;
            m_fields->moved = false;

            return true;
        };

        listener->onTouchMoved = [this](Touch* touch, Event*) {
            if (!m_fields->dragging)
                return;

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

            auto point = icon->getParent()->convertToNodeSpace(current);
            auto pos = point + m_fields->touchOffset;

            auto size = CCDirector::get()->getWinSize();
            auto halfW = icon->getContentSize().width * icon->getScale() / 2.f;
            auto halfH = icon->getContentSize().height * icon->getScale() / 2.f;

            pos.x = std::max(halfW, std::min(pos.x, size.width - halfW));
            pos.y = std::max(halfH, std::min(pos.y, size.height - halfH));

            icon->setPosition(pos);
        };

        listener->onTouchEnded = [this](Touch*, Event*) {
            auto icon = m_fields->icon;

            if (m_fields->dragging && m_fields->moved && icon) {
                auto pos = icon->getPosition();

                Mod::get()->setSavedValue<float>("icon-x", pos.x);
                Mod::get()->setSavedValue<float>("icon-y", pos.y);
            }

            if (m_fields->dragging && !m_fields->moved) {
                FLAlertLayer::create(
                    "Amnyam Tool",
                    "AMNYAM TOOL IS READY!",
                    "OK"
                )->show();
            }

            m_fields->dragging = false;
        };

        listener->onTouchCancelled = [this](Touch*, Event*) {
            auto icon = m_fields->icon;

            if (m_fields->moved && icon) {
                auto pos = icon->getPosition();

                Mod::get()->setSavedValue<float>("icon-x", pos.x);
                Mod::get()->setSavedValue<float>("icon-y", pos.y);
            }

            m_fields->dragging = false;
        };

        this->getEventDispatcher()->addEventListenerWithSceneGraphPriority(
            listener,
            this
        );

        return true;
    }
};
