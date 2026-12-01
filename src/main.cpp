
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

// Меню, которое можно перетаскивать
class DraggableMenu : public CCMenu {
public:
    static DraggableMenu* create() {
        auto ret = new DraggableMenu();

        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }

        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        if (!CCMenu::ccTouchBegan(touch, event))
            return false;

        m_dragging = true;
        m_moved = false;
        m_startTouch = touch->getLocation();
        m_lastTouch = m_startTouch;

        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        if (!m_dragging)
            return;

        auto current = touch->getLocation();

        if (!m_moved &&
            ccpDistance(current, m_startTouch) > 8.f) {
            m_moved = true;
        }

        if (m_moved) {
            auto parent = getParent();

            if (parent) {
                auto now = parent->convertToNodeSpace(current);
                auto last = parent->convertToNodeSpace(m_lastTouch);

                setPosition(getPosition() + (now - last));
            }
        }
        else {
            CCMenu::ccTouchMoved(touch, event);
        }

        m_lastTouch = current;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (m_moved) {
            CCMenu::ccTouchCancelled(touch, event);
        }
        else {
            CCMenu::ccTouchEnded(touch, event);
        }

        m_dragging = false;
        m_moved = false;
    }

    void ccTouchCancelled(CCTouch* touch, CCEvent* event) override {
        CCMenu::ccTouchCancelled(touch, event);
        m_dragging = false;
        m_moved = false;
    }

private:
    bool m_dragging = false;
    bool m_moved = false;
    CCPoint m_startTouch;
    CCPoint m_lastTouch;
};

class $modify(AmnyamEditor, EditorUI) {
    struct Fields {
        CCNode* menuLayer = nullptr;
        CCNode* settingsLayer = nullptr;
        int selectedStyle = 0;
        int selectedColor = 0;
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
            sprite,
            this,
            menu_selector(AmnyamEditor::onAmnyamButton)
        );

        auto menu = DraggableMenu::create();

        if (!menu)
            return true;

        menu->addChild(button);
        menu->setPosition({
            size.width - 35.f,
            size.height / 2.f
        });

        button->setPosition({0, 0});

        this->addChild(menu, 1000);

        return true;
    }

    CCMenuItemSpriteExtra* makeButton(
        const char* text,
        CCObject* target,
        SEL_MenuHandler selector,
        int tag = 0
    ) {
        auto sprite = CCSprite::create("GJ_square02.png");

        if (!sprite)
            return nullptr;

        auto label = CCLabelBMFont::create(text, "bigFont.fnt");

        if (label) {
            label->setScale(0.28f);
            label->setPosition({
                sprite->getContentSize().width / 2,
                sprite->getContentSize().height / 2
            });
            sprite->addChild(label);
        }

        auto item = CCMenuItemSpriteExtra::create(
            sprite, target, selector
        );

        item->setTag(tag);
        return item;
    }

    void onAmnyamButton(CCObject*) {
        if (m_fields->menuLayer) {
            m_fields->menuLayer->removeFromParent();
            m_fields->menuLayer = nullptr;
            m_fields->settingsLayer = nullptr;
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
            auto cell = makeButton(
                i == 0 ? "AUTO DEC" : "",
                this,
                menu_selector(AmnyamEditor::onCell),
                i
            );

            if (!cell)
                continue;

            cell->setScale(0.65f);

            float x = (i % 5 - 2) * 58.f;
            float y = (1 - i / 5) * 58.f;

            cell->setPosition({x, y});
            grid->addChild(cell);
        }

        layer->addChild(grid, 2);

        auto close = makeButton(
            "X", this,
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

    void onCell(CCObject* sender) {
        auto item = static_cast<CCNode*>(sender);

        if (item->getTag() == 0) {
            openAutoDec();
        }
        else {
            FLAlertLayer::create(
                "Amnyam Tool",
                "This cell is empty for now!",
                "OK"
            )->show();
        }
    }

    void openAutoDec() {
        if (m_fields->settingsLayer)
            return;

        auto size = CCDirector::get()->getWinSize();

        auto layer = CCLayerColor::create(
            ccc4(0, 0, 0, 0)
        );

        auto panel = CCScale9Sprite::create("GJ_square01.png");
        panel->setContentSize({360, 280});
        panel->setPosition({
            size.width / 2,
            size.height / 2
        });

        layer->addChild(panel);

        auto title = CCLabelBMFont::create(
            "AMNYAM AI - AUTO DEC",
            "bigFont.fnt"
        );

        title->setScale(0.5f);
        title->setPosition({
            size.width / 2,
            size.height / 2 + 112
        });

        layer->addChild(title);

        auto styles = CCMenu::create();
        styles->setPosition({
            size.width / 2,
            size.height / 2 + 35
        });

        const char* names[] = {
            "SPACE",
            "NEBULA",
            "SPACE + NEBULA",
            "MODERN",
            "NATURE",
            "GLOW"
        };

        for (int i = 0; i < 6; i++) {
            auto button = makeButton(
                names[i],
                this,
                menu_selector(AmnyamEditor::onStyle),
                i
            );

            if (!button)
                continue;

            button->setScale(0.52f);

            button->setPosition({
                (i % 3 - 1) * 100.f,
                (i < 3 ? 25.f : -35.f)
            });

            styles->addChild(button);
        }

        layer->addChild(styles);

        auto colorTitle = CCLabelBMFont::create(
            "COLORS", "bigFont.fnt"
        );

        colorTitle->setScale(0.4f);
        colorTitle->setPosition({
            size.width / 2,
            size.height / 2 - 48
        });

        layer->addChild(colorTitle);

        auto colors = CCMenu::create();
        colors->setPosition({
            size.width / 2,
            size.height / 2 - 75
        });

        const char* colorNames[] = {
            "GREEN",
            "BLUE",
            "YELLOW",
            "PURPLE"
        };

        for (int i = 0; i < 4; i++) {
            auto button = makeButton(
                colorNames[i],
                this,
                menu_selector(AmnyamEditor::onColor),
                i
            );

            if (!button)
                continue;

            button->setScale(0.45f);
            button->setPosition({
                (i - 1.5f) * 65.f,
                0.f
            });

            colors->addChild(button);
        }

        layer->addChild(colors);

        auto create = makeButton(
            "CREATE",
            this,
            menu_selector(AmnyamEditor::onCreate)
        );

        auto createMenu = CCMenu::create();
        createMenu->addChild(create);
        createMenu->setPosition({
            size.width / 2,
            size.height / 2 - 118
        });

        layer->addChild(createMenu);

        auto back = makeButton(
            "BACK",
            this,
            menu_selector(AmnyamEditor::onBack)
        );

        auto backMenu = CCMenu::create();
        backMenu->addChild(back);
        backMenu->setPosition({
            size.width / 2 + 145,
            size.height / 2 + 115
        });

        layer->addChild(backMenu);

        m_fields->menuLayer->addChild(layer, 10);
        m_fields->settingsLayer = layer;
    }

    void onStyle(CCObject* sender) {
        m_fields->selectedStyle =
            static_cast<CCNode*>(sender)->getTag();

        const char* names[] = {
            "SPACE",
            "NEBULA",
            "SPACE + NEBULA",
            "MODERN",
            "NATURE",
            "GLOW"
        };

        FLAlertLayer::create(
            "Style selected",
            names[m_fields->selectedStyle],
            "OK"
        )->show();
    }

    void onColor(CCObject* sender) {
        m_fields->selectedColor =
            static_cast<CCNode*>(sender)->getTag();

        const char* names[] = {
            "GREEN",
            "BLUE",
            "YELLOW",
            "PURPLE"
        };

        FLAlertLayer::create(
            "Color selected",
            names[m_fields->selectedColor],
            "OK"
        )->show();
    }

    void onCreate(CCObject*) {
        FLAlertLayer::create(
            "Amnyam AI",
            "Style and color selected. The decoration generator is not implemented yet.",
            "OK"
        )->show();
    }

    void onBack(CCObject*) {
        if (m_fields->settingsLayer) {
            m_fields->settingsLayer->removeFromParent();
            m_fields->settingsLayer = nullptr;
        }
    }

    void onClose(CCObject*) {
        if (m_fields->menuLayer) {
            m_fields->menuLayer->removeFromParent();
            m_fields->menuLayer = nullptr;
            m_fields->settingsLayer = nullptr;
        }
    }
};
