
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::create("amnyam.png"_spr);

        if (!sprite) {
            log::error("Amnyam icon failed to load!");
            return true;
        }

        sprite->setScale(44.f / sprite->getContentSize().width);

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AmnyamEditor::onAmnyamButton)
        );

        auto menu = CCMenu::create();
        menu->addChild(button);
        menu->setPosition({winSize.width - 35.f, winSize.height / 2.f});

        this->addChild(menu, 1000);

        return true;
    }

    void onAmnyamButton(CCObject*) {
        FLAlertLayer::create(
            "Amnyam Tool",
            "AMNYAM TOOL IS READY!",
            "OK"
        )->show();
    }
};
