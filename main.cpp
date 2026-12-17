#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

static bool isOn(char const* key) {
    return Mod::get()->getSavedValue<bool>(key);
}

class ModMenu : public geode::Popup {
protected:
    void addToggle(char const* text, char const* key, float y) {
        auto toggle = CCMenuItemExt::createTogglerWithStandardSprites(
            0.7f, [key](CCMenuItemToggler* t) {
                // isToggled() still holds the old state here
                Mod::get()->setSavedValue<bool>(key, !t->isToggled());
            });
        toggle->toggle(isOn(key));
        toggle->setPosition({40.f, y});
        m_buttonMenu->addChild(toggle);

        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        label->setAnchorPoint({0.f, 0.5f});
        label->setScale(0.45f);
        label->setPosition({65.f, y});
        m_mainLayer->addChild(label);
    }

    bool init() {
        if (!Popup::init(300.f, 160.f)) return false;
        this->setTitle("MEGA MENU", "goldFont.fnt");
        addToggle("Noclip (practice)", "noclip", 95.f);
        addToggle("Layout mode", "layout", 55.f);
        return true;
    }

public:
    static ModMenu* create() {
        auto menu = new ModMenu;
        if (menu->init()) {
            menu->autorelease();
            return menu;
        }
        delete menu;
        return nullptr;
    }
};

class $modify(MenuPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto side = this->getChildByID("right-button-menu");
        if (!side) return;

        auto button = CCMenuItemExt::createSpriteExtra(
            ButtonSprite::create("MOD"),
            [](CCMenuItemSpriteExtra*) { ModMenu::create()->show(); });
        side->addChild(button);
        side->updateLayout();
    }
};

class $modify(MenuPlay, PlayLayer) {
    struct Fields {
        GameObject* antiCheat = nullptr;
    };

    // Layout mode: hide decoration objects as the level loads
    void addObject(GameObject* object) {
        if (isOn("layout") && object->m_objectType == GameObjectType::Decoration) {
            object->m_isHide = true;
        }
        PlayLayer::addObject(object);
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // The first call is the game's anticheat object, so let it through
        if (!m_fields->antiCheat) m_fields->antiCheat = object;

        if (isOn("noclip") && m_isPracticeMode && object != m_fields->antiCheat) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};
