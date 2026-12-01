#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <cmath>

using namespace geode::prelude;

class AmnyamDragLayer : public CCLayer {
protected:
    CCSprite* m_icon = nullptr;
    CCPoint m_touchOffset;
    CCPoint m_touchStart;
    bool m_dragging = false;
    bool m_moved = false;

public:
    static AmnyamDragLayer* create() {
        auto ret = new AmnyamDragLayer();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!CCLayer::init())
            return false;

        auto size = CCDirector::get()->getWinSize();
        this->setContentSize(size);
        this->setTouchEnabled(true);

        m_icon = CCSprite::create("amnyam.png"_spr);

        if (!m_icon) {
            log::error("Amnyam PNG not found!");
            return true;
        }

        m_icon->setScale(
            48.f / m_icon->getContentSize().width
        );

        float x = Mod::get()->getSavedValue<float>(
            "icon-x", size.width - 35.f
        );

        float y = Mod::get()->getSavedValue<float>(
            "icon-y", size.height / 2.f
        );

        auto halfW = m_icon->getContentSize().width *
            m_icon->getScale() / 2.f;

        auto halfH = m_icon->getContentSize().height *
            m_icon->getScale() / 2.f;

        x = std::max(halfW, std::min(x, size.width - halfW));
        y = std::max(halfH, std::min(y, size.height - halfH));

        m_icon->setPosition({x, y});
        this->addChild(m_icon, 1);

        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        if (!m_icon)
            return false;

        auto point = this->convertToNodeSpace(
            touch->getLocation()
        );

        if (!m_icon->boundingBox().containsPoint(point))
            return false;

        m_touchStart = touch->getLocation();
        m_touchOffset = m_icon->getPosition() - point;
        m_dragging = true;
        m_moved = false;

        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        if (!m_dragging || !m_icon)
            return;

        auto current = touch->getLocation();

        float dx = current.x - m_touchStart.x;
        float dy = current.y - m_touchStart.y;

        if (std::sqrt(dx * dx + dy * dy) > 8.f)
            m_moved = true;

        if (!m_moved)
            return;

        auto point = this->convertToNodeSpace(current);
        auto pos = point + m_touchOffset;
        auto size = CCDirector::get()->getWinSize();

        auto halfW = m_icon->getContentSize().width *
            m_icon->getScale() / 2.f;

        auto halfH = m_icon->getContentSize().height *
            m_icon->getScale() / 2.f;

        pos.x = std::max(halfW, std::min(pos.x, size.width - halfW));
        pos.y = std::max(halfH, std::min(pos.y, size.height - halfH));

        m_icon->setPosition(pos);
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (!m_dragging)
            return;

        if (m_moved && m_icon) {
            auto pos = m_icon->getPosition();

            Mod::get()->setSavedValue<float>("icon-x", pos.x);
            Mod::get()->setSavedValue<float>("icon-y", pos.y);
        }
        else if (!m_moved) {
            FLAlertLayer::create(
                "Amnyam Tool",
                "AMNYAM TOOL IS READY!",
                "OK"
            )->show();
        }

        m_dragging = false;
    }

    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override {
        if (m_dragging && m_moved && m_icon) {
            auto pos = m_icon->getPosition();

            Mod::get()->setSavedValue<float>("icon-x", pos.x);
            Mod::get()->setSavedValue<float>("icon-y", pos.y);
        }

        m_dragging = false;
    }
};

class $modify(AmnyamEditor, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto layer = AmnyamDragLayer::create();

        if (layer)
            this->addChild(layer, 1000);

        return true;
    }
};
