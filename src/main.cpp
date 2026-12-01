
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
    CCMenu* amnyamMenu = nullptr;
    CCMenuItemSpriteExtra* amnyamButton = nullptr;

    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer))
            return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto sprite = CCSprite::create("amnyam.png"_spr);

        if (!sprite) {
            log::error("Amnyam PNG not found!");
            return true;
        }

        sprite->setScale(
            48.f / sprite->getContentSize().width
        );

        amnyamButton = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(AmnyamEditor::onAmnyamButton)
        );

        amnyamMenu = CCMenu::create();
        amnyamMenu->addChild(amnyamButton);
        amnyamMenu->setPosition(
            {winSize.width - 35.f, winSize.height / 2.f}
        );

        this->addChild(amnyamMenu, 1000);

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
