#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cmath>
#include <vector>
using namespace geode::prelude;

struct Style { const char* name; int main; int accent; char top; char mid; char bot; };
static const Style STYLES[30] = {
 {"Amethyst",0xF0E0FF,0xB070FF,'s','d','o'}, {"Cosmic",0xE8F0FF,0x80A0FF,'o','*','-'},
 {"Lava",0xFFC040,0xFF6020,'s','v','r'},     {"Ice",0xFFFFFF,0xA0E0FF,'-','*','r'},
 {"Jungle",0xC0FF70,0x40C030,'g','h','r'},   {"Temple",0xFFE070,0xD09020,'c','q','-'},
 {"Circuit",0xB0FFD0,0x30E080,'o','z','-'},  {"Castle",0xD0E0F0,0x7088A8,'h','b','-'},
 {"Candy",0xFFFFFF,0xFF70B0,'-','/','-'},    {"Ocean",0xE0F8FF,0x40B0FF,'o','w','-'},
 {"Industrial",0xFFD030,0xC89010,'-','/','-'},{"Sakura",0xFFF0F8,0xFFA0C0,'o','*','-'},
 {"Desert",0xFFC870,0xD08830,'s','d','-'},   {"Toxic",0xE0FFA0,0x80FF30,'g','d','r'},
 {"Steam",0xF0B060,0xC87828,'-','e','-'},    {"Void",0xB0C0FF,0x8050FF,'o','q','-'},
 {"Neon",0xFF40D0,0x30F0FF,'-','/','-'},     {"Snow",0xFFFFFF,0x90D0FF,'n','/','o'},
 {"Blood",0xFF9090,0xE02030,'-','/','r'},    {"Forest",0xC8FF90,0x60B040,'g','d','g'},
 {"Gothic",0xF0E0E8,0xD02848,'t','a','-'},   {"Matrix",0xB0FFB0,0x20C040,'-','|','-'},
 {"Sunset",0xFFE090,0xFF6040,'-','a','-'},   {"Crypt",0xD0E0B0,0x70A060,'g','t','-'},
 {"Cloudy",0xFFFFFF,0x60C0F0,'n','h','-'},   {"Honey",0xFFD860,0xF0A020,'-','e','r'},
 {"Retro",0xFF60D0,0xFFB030,'-','x','-'},    {"Marble",0xFFFFFF,0xD8C8A0,'-','x','-'},
 {"Thunder",0xFFF8A0,0xFFD020,'o','v','-'},  {"Royal",0xFFE8A0,0xE0A820,'c','q','-'},
};

struct Seg { float x1, y1, x2, y2, w; bool acc; };

static std::vector<Seg> motif(char code) {
    switch (code) {
        case 's': return {{-8,16,-10,25,3,true},{0,16,0,27,3,false},{8,16,10,25,3,true}};
        case 'o': return {{-7,21,-5,21,2,false},{6,24,8,24,2,true}};
        case 'g': return {{-7,16,-10,23,2,true},{0,16,0,25,2,false},{7,16,10,23,2,true}};
        case 'c': return {{-9,18,9,18,4,true},{-6,22,6,22,3,false},{0,23,0,28,3,false}};
        case 'n': return {{-15,17,-7,25,4,false},{-7,25,0,17,4,false},{0,17,8,23,4,false},{8,23,15,17,4,false}};
        case 't': return {{0,16,0,27,2,false},{-4,23,4,23,2,false}};
        case 'h': return {{-10,20,-2,20,2,true},{4,20,12,20,2,true}};
        case 'r': return {{-6,-16,-6,-27,3,true},{7,-16,7,-23,3,false}};
        default: return {};
    }
}

static std::vector<Seg> middle(char code) {
    switch (code) {
        case 'd': return {{-7,0,0,7,3,false},{0,7,7,0,3,false},{7,0,0,-7,3,false},{0,-7,-7,0,3,false}};
        case 'q': return {{-8,0,0,8,2,true},{0,8,8,0,2,true},{8,0,0,-8,2,true},{0,-8,-8,0,2,true},{-2,0,2,0,4,false}};
        case '*': return {{-9,0,9,0,2,false},{0,-9,0,9,2,false},{-6,-6,6,6,2,false},{-6,6,6,-6,2,false}};
        case 'v': return {{-7,9,2,0,3,true},{2,0,-3,-9,3,false},{2,0,9,7,3,true}};
        case 'h': return {{-12,0,6,0,2,true},{8,-5,11,-5,3,false}};
        case 'z': return {{-15,6,-6,6,2,true},{-6,6,3,-4,2,false},{3,-4,15,-4,2,true}};
        case 'b': return {{-15,0,15,0,1,true},{-6,0,-6,13,5,true},{7,-13,7,0,5,true}};
        case '/': return {{-13,-11,-3,11,4,false},{0,-11,10,11,4,true}};
        case 'w': return {{-15,2,-7,7,2,false},{-7,7,0,2,2,false},{0,2,8,7,2,false},{8,7,15,2,2,false},{-15,-6,0,-6,2,true}};
        case 'e': return {{-8,0,8,0,4,true},{0,-8,0,8,4,true},{-6,-6,6,6,4,true},{-6,6,6,-6,4,true},{-3,0,3,0,6,false}};
        case 'a': return {{-9,-10,0,10,3,false},{0,10,9,-10,3,false},{-5,-8,5,-8,6,true}};
        case '|': return {{-10,-9,-10,6,2,true},{-4,-5,-4,10,2,false},{3,-10,3,2,2,true},{9,-4,9,8,2,false}};
        case 't': return {{0,-10,0,10,3,true},{-6,3,6,3,3,true}};
        case 'x': return {{-7,-7,7,7,3,false},{-7,7,7,-7,3,true}};
        default: return {};
    }
}

class StylePicker : public geode::Popup {
protected:
    Function<void(int)> m_pick;

    bool init(Function<void(int)> pick) {
        if (!Popup::init(440.f, 280.f)) return false;
        m_pick = std::move(pick);
        this->setTitle("Choose a style");
        for (int i = 0; i < 30; i++) {
            auto sprite = ButtonSprite::create(STYLES[i].name);
            int c = STYLES[i].main;
            sprite->setColor({ GLubyte(c >> 16), GLubyte(c >> 8), GLubyte(c) });
            sprite->setScale(std::min(.55f, 76.f / sprite->getContentWidth()));
            auto button = CCMenuItemSpriteExtra::create(sprite, this, menu_selector(StylePicker::onPick));
            button->setTag(i);
            button->setPosition({ 52.f + (i % 5) * 84.f, 225.f - (i / 5) * 38.f });
            m_buttonMenu->addChild(button);
        }
        return true;
    }

    void onPick(CCObject* sender) {
        m_pick(static_cast<CCNode*>(sender)->getTag());
        this->onClose(nullptr);
    }

public:
    static StylePicker* create(Function<void(int)> pick) {
        auto ret = new StylePicker();
        if (ret->init(std::move(pick))) { ret->autorelease(); return ret; }
        delete ret;
        return nullptr;
    }
};

class $modify(DecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editor) {
        if (!EditorUI::init(editor)) return false;
        auto button = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Deco"), this, menu_selector(DecoEditorUI::onAutoDeco));
        button->setScale(.6f);
        auto menu = CCMenu::create();
        menu->addChild(button);
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({ size.width - 40.f, size.height / 2 + 40.f });
        menu->setID("auto-deco-menu"_spr);
        this->addChild(menu, 100);
        return true;
    }

    void setChannel(int channel, int rgb) {
        auto action = m_editorLayer->m_effectManager->getColorAction(channel);
        if (!action) return;
        ccColor3B color = { GLubyte(rgb >> 16), GLubyte(rgb >> 8), GLubyte(rgb) };
        action->m_color = color;
        action->m_fromColor = color;
    }

    void draw(Seg const& s, CCPoint origin, int channel) {
        float dx = s.x2 - s.x1, dy = s.y2 - s.y1;
        CCPoint pos = { origin.x + (s.x1 + s.x2) / 2, origin.y + (s.y1 + s.y2) / 2 };
        int id = Mod::get()->getSettingValue<int64_t>("pixel-id");
        auto object = m_editorLayer->createObject(id, pos, false);
        if (!object) return;
        object->updateCustomScaleX(std::sqrt(dx * dx + dy * dy) / 30.f);
        object->updateCustomScaleY(s.w / 30.f);
        object->setRotation(-std::atan2(dy, dx) * 180.f / 3.14159265f);
        object->m_isNoTouch = true;
        if (object->m_baseColor) object->m_baseColor->m_colorID = channel;
    }

    void applyStyle(int index, std::vector<CCPoint> const& positions) {
        auto const& style = STYLES[index];
        int mainCh = 100 + index * 2, accCh = mainCh + 1;
        this->setChannel(mainCh, style.main);
        this->setChannel(accCh, style.accent);

        std::vector<Seg> segs = { {-15,14,15,14,2,false}, {-15,-14,15,-14,2,false} };
        for (auto part : { motif(style.top), middle(style.mid), motif(style.bot) }) {
            segs.insert(segs.end(), part.begin(), part.end());
        }
        for (auto p : positions) {
            for (auto const& s : segs) this->draw(s, p, s.acc ? accCh : mainCh);
        }
        this->updateButtons();
    }

    void onAutoDeco(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto Deco", "Select some blocks first.", "OK")->show();
            return;
        }
        std::vector<CCPoint> positions;
        for (auto object : CCArrayExt<GameObject*>(selected)) positions.push_back(object->getPosition());
        StylePicker::create([this, positions](int i) { this->applyStyle(i, positions); })->show();
    }
};
