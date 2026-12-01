
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
    struct Fields {
        CCNode* menuLayer = nullptr;
    };

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto size = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::create("amnyam.png"_spr);
        if (!sprite)
            return true;

        sprite->setScale(48.f / sprite->getContentSize().width);

        auto button = CCMenuItemSpriteExtra::create(
            sprite, this,
            menu_selector(AmnyamEditor::onAmnyamButton)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);

        float x = Mod::get()->getSavedValue<float>(
            "icon-x", size.width - 35.f
        );
        float y = Mod::get()->getSavedValue<float>(
            "icon-y", size.height / 2.f
        );

        menu->setPosition({x, y});
        button->setPosition({0, 0});
        this->addChild(menu, 1000);

        return true;
    }

    void onAmnyamButton(CCObject*) {
        if (m_fields->menuLayer) {
            m_fields->menuLayer->removeFromParent();
            m_fields->menuLayer = nullptr;
            return;
        }

        auto size = CCDirector::get()->getWinSize();

        auto layer = CCLayerColor::create(
            ccc4(0, 0, 0, 190)
        );

        auto panel = CCScale9Sprite::create("GJ_square01.png");
        panel->setContentSize({340, 270});
        panel->setPosition({
            size.width / 2,
            size.height / 2
        });
        layer->addChild(panel);

        auto grid = CCMenu::create();
        grid->setPosition({
            size.width / 2,
            size.height / 2
        });

        for (int i = 0; i < 20; i++) {
            auto cellSprite = CCSprite::create("GJ_square02.png");

            auto cell = CCMenuItemSpriteExtra::create(
                cellSprite,
                this,
                menu_selector(AmnyamEditor::onCell)
            );

            cell->setScale(0.65f);

            float x = (i % 5 - 2) * 58.f;
            float y = (1 - i / 5) * 58.f;

            cell->setPosition({x, y});
            grid->addChild(cell);
        }

        layer->addChild(grid, 2);

        auto closeSprite =
            CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");

        auto close = CCMenuItemSpriteExtra::create(
            closeSprite,
            this,
            menu_selector(AmnyamEditor::onClose)
        );

        auto closeMenu = CCMenu::create();
        closeMenu->addChild(close);
        closeMenu->setPosition({
            size.width / 2 + 155,
            size.height / 2 + 115
        });

        layer->addChild(closeMenu, 3);

        this->addChild(layer, 2000);
        m_fields->menuLayer = layer;
    }

    void onCell(CCObject*) {
        FLAlertLayer::create(
            "Amnyam Tool",
            "This cell is empty for now!",
            "OK"
        )->show();
    }

    void onClose(CCObject*) {
        if (m_fields->menuLayer) {
            m_fields->menuLayer->removeFromParent();
            m_fields->menuLayer = nullptr;
        }
    }
};

