#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AmnyamEditor, EditorUI) {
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

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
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
        button->setPosition({0.f, 0.f});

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
