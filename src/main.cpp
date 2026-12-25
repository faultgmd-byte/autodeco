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

static const int BG[30] = {0x301858,0x101C48,0x3C1406,0x2070A8,0x1C3C10,0x402C08,0x0C3018,0x303848,0xA03C70,0x104880,0x2C2410,0x783850,0x543014,0x1C340C,0x442810,0x181044,0x300C48,0x3888C0,0x400C10,0x243010,0x2C1C24,0x08200C,0x601C40,0x243020,0x40A0E0,0x442C10,0x240C50,0x989CA4,0x1C2040,0x381858};
static const int GROUND[30] = {0x1C0E36,0x0A1030,0x240C04,0x123860,0x102408,0x241804,0x081C10,0x1C222C,0x602448,0x0A2C50,0x1A1608,0x442030,0x2C1A0A,0x101E08,0x281808,0x0C0828,0x1C0830,0x205080,0x28080A,0x141C0A,0x1A1016,0x041408,0x341028,0x141C12,0x2068A8,0x281A08,0x140830,0x60646E,0x101228,0x200E34};

struct Seg { float x1, y1, x2, y2, w; bool acc; };

struct Art {
    std::vector<Seg> top, mid, bot;
};
static void L(std::vector<Seg>& v, float x1, float y1, float x2, float y2, float w, bool a = false) { v.push_back({x1,y1,x2,y2,w,a}); }
static void D(std::vector<Seg>& v, float x, float y, float s, bool a = false) { L(v, x-s/2, y, x+s/2, y, s, a); }
static void R(std::vector<Seg>& v, float x, float y, float s, bool a = false) { float k = s*.354f; L(v, x-k, y-k, x+k, y+k, s, a); }
static void ring(std::vector<Seg>& v, float x, float y, float r, bool a = false) {
    L(v,x-r,y,x,y+r,2,a); L(v,x,y+r,x+r,y,2,a); L(v,x+r,y,x,y-r,2,a); L(v,x,y-r,x-r,y,2,a);
}
static void star(std::vector<Seg>& v, float r, float w) {
    L(v,-r,0,r,0,w); L(v,0,-r,0,r,w); L(v,-r*.7f,-r*.7f,r*.7f,r*.7f,w); L(v,-r*.7f,r*.7f,r*.7f,-r*.7f,w);
}
static void gear(std::vector<Seg>& v, float x, float y, float r) {
    L(v,x-r,y,x+r,y,3,true); L(v,x,y-r,x,y+r,3,true); L(v,x-r*.7f,y-r*.7f,x+r*.7f,y+r*.7f,3,true); L(v,x-r*.7f,y+r*.7f,x+r*.7f,y-r*.7f,3,true);
    R(v,x,y,r,true); D(v,x,y,2);
}
static void caps(std::vector<Seg>& v) {
    L(v,-15,18,15,18,6); R(v,-9,21,8); R(v,3,22,9); R(v,12,20,6);
}

static Art art(int i) {
    Art r; auto& t = r.top; auto& m = r.mid; auto& b = r.bot;
    switch (i) {
    case 0: L(t,-9,16,-11,23,3,true); L(t,0,16,0,25,4); L(t,9,16,11,23,3,true); R(m,-6,3,6); R(m,0,0,3); R(m,6,-3,6); D(m,8,7,2); D(m,-8,-7,2); R(b,-6,-19,4,true); R(b,6,-19,3,true); break;
    case 1: D(t,-6,23,2); D(t,6,25,1.5f,true); star(m,9,1.5f); D(m,10,-9,2); D(m,-10,9,2,true); break;
    case 2: L(t,-9,15,-4,21,2,true); L(t,6,15,11,21,2); L(m,-10,7,0,-5,3,true); L(m,0,-5,6,6,3); L(m,6,6,11,-2,3,true); L(b,-7,-15,-7,-24,4,true); L(b,6,-15,6,-28,4); break;
    case 3: L(t,-13,17,13,17,2,true); star(m,9,2); L(b,-7,-15,-7,-22,3); L(b,7,-15,7,-27,3,true); break;
    case 4: L(t,-9,15,-12,25,2,true); L(t,-2,15,0,27,2); L(t,7,15,11,24,2,true); L(m,-15,2,15,2,2,true); R(m,-5,5,5,true); R(m,6,-5,5); L(b,0,-15,0,-24,2,true); R(b,0,-26,4); break;
    case 5: L(t,-10,18,10,18,5,true); L(t,-7,22,7,22,4); L(t,-3,26,3,26,4); L(m,-8,7,8,7,3,true); L(m,-8,-7,8,-7,3,true); L(m,-8,-7,-8,7,3,true); L(m,8,-7,8,7,3,true); L(m,-3,0,3,0,5); break;
    case 6: D(t,-8,19,4,true); L(m,-15,1,-7,1,2,true); L(m,-7,1,3,8,2,true); L(m,3,8,15,1,2,true); D(m,-7,1,4); D(m,3,8,4); L(m,4,-12,4,-5,2,true); D(m,4,-4,4); break;
    case 7: L(t,-12,21,-3,21,2,true); L(t,3,21,12,21,2,true); L(m,-15,0,15,0,1,true); L(m,-7,0,-7,12,6,true); L(m,6,-12,6,0,6,true); L(m,13,0,13,12,1,true); L(m,-13,-12,-13,0,1,true); break;
    case 8: L(t,-15,16,15,16,7); L(m,-13,-13,0,13,7,true); L(m,1,-13,14,13,6); break;
    case 9: R(t,-7,22,4); D(t,7,24,2,true); for (float y : {5.f,-6.f}) { L(m,-15,y,-7,y+4,2); L(m,-7,y+4,0,y,2,true); L(m,0,y,8,y+4,2); L(m,8,y+4,15,y,2,true); } break;
    case 10: L(t,-15,18,15,18,3); L(m,-14,-15,0,15,4); L(m,0,-15,14,15,4,true); L(m,-15,6,15,6,1,true); L(m,-15,-6,15,-6,1,true); R(m,6,-1,4); break;
    case 11: R(t,-7,22,4); D(t,7,25,2,true); star(m,7,4); break;
    case 12: L(t,-15,16,0,22,3,true); L(t,0,22,15,16,3,true); L(m,-15,7,15,7,1,true); L(m,-15,-7,15,-7,1,true); ring(m,0,0,5,true); D(m,0,0,3); break;
    case 13: L(t,-8,15,-8,21,3,true); L(t,0,15,0,26,4); L(t,8,15,8,19,3,true); D(t,-8,25,2); R(m,-7,3,6); D(m,0,0,3); R(m,7,-4,5,true); L(b,-6,-15,-6,-24,3,true); L(b,6,-15,6,-28,3); break;
    case 14: L(t,-14,18,14,18,4,true); gear(m,0,0,8); D(m,-12,10,2); D(m,12,-10,2); break;
    case 15: R(t,0,24,4,true); ring(m,0,0,10); ring(m,0,0,5,true); D(m,0,0,2); break;
    case 16: L(m,-12,-13,-3,13,3); L(m,-5,-13,4,13,3,true); L(m,4,-13,13,13,3); break;
    case 17: caps(t); L(m,-11,-13,-4,13,5); L(m,4,-13,11,13,3,true); R(b,-6,-19,4); R(b,6,-19,4); break;
    case 18: L(t,-12,15,-5,25,2,true); L(t,2,15,9,25,2,true); L(m,-13,-13,-1,13,3,true); L(m,1,-13,13,13,3); L(b,-7,-15,-7,-22,2,true); L(b,7,-15,7,-27,3,true); break;
    case 19: L(t,-15,17,15,17,3,true); for (float x : {-11.f,-4.f,3.f,10.f}) L(t,x,18,x+2,24,1.5f); R(m,-6,3,4); D(m,3,-3,2); L(b,-6,-15,-10,-24,2,true); L(b,6,-15,10,-24,2,true); break;
    case 20: L(t,0,16,0,27,2); L(t,-5,23,5,23,2); L(m,-6,-14,6,-14,1); L(m,0,-9,0,4,11,true); L(m,-8,-14,-8,4,2); L(m,8,-14,8,4,2); L(m,-8,4,0,12,2); L(m,8,4,0,12,2); L(m,0,-14,0,8,1); break;
    case 21: for (int k = 0; k < 7; k++) { float x = -12.f + k*4; float h = (k*5)%7; L(m,x,-4-h,x,3+h,2,true); D(m,x,-5-h,2); } break;
    case 22: L(t,-15,16,15,16,3); L(m,-12,-10,0,10,3); L(m,0,10,12,-10,3); R(m,0,0,7); L(m,-13,-10,13,-10,6,true); break;
    case 23: L(t,-10,15,-12,21,2,true); L(t,8,15,10,21,2,true); L(m,0,-10,0,10,4,true); L(m,-6,4,6,4,4,true); L(m,-12,-12,-5,-6,2); break;
    case 24: caps(t); L(m,-15,-6,15,-6,6,true); L(m,-15,-11,15,-11,1); break;
    case 25: L(t,-15,17,15,17,4,true); gear(m,-6,2,5); gear(m,7,-3,4); L(b,0,-15,0,-23,3,true); R(b,0,-25,5); break;
    case 26: L(m,-12,-1,-4,7,3,true); L(m,-12,7,-4,-1,3,true); L(m,3,-7,11,1,3); L(m,3,1,11,-7,3); break;
    case 27: L(t,-15,17,15,17,3,true); L(m,-13,-13,13,13,3); L(m,-13,13,13,-13,3); L(m,-15,8,0,-6,1,true); break;
    case 28: D(t,0,23,3); L(m,4,12,-4,1,4,true); L(m,-4,1,4,1,3,true); L(m,4,1,-4,-12,4,true); break;
    case 29: L(t,-11,18,11,18,4,true); L(t,-9,18,-9,25,3,true); L(t,9,18,9,25,3,true); L(t,0,18,0,28,4); D(t,0,29,3); L(m,-8,-13,-8,7,3,true); L(m,8,-13,8,7,3,true); L(m,-9,7,9,7,3,true); R(m,0,-3,7); break;
    }
    return r;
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

    void draw(Seg const& s, CCPoint origin, int channel, int order = 2) {
        float dx = s.x2 - s.x1, dy = s.y2 - s.y1;
        CCPoint pos = { origin.x + (s.x1 + s.x2) / 2, origin.y + (s.y1 + s.y2) / 2 };
        int id = Mod::get()->getSettingValue<int64_t>("pixel-id");
        auto object = m_editorLayer->createObject(id, pos, false);
        if (!object) return;
        object->updateCustomScaleX(std::sqrt(dx * dx + dy * dy) / 30.f);
        object->updateCustomScaleY(s.w / 30.f);
        object->setRotation(-std::atan2(dy, dx) * 180.f / 3.14159265f);
        object->m_isNoTouch = true;
        object->m_zLayer = ZLayer::T1;
        object->m_zOrder = order;
        if (object->m_baseColor) object->m_baseColor->m_colorID = channel;
    }

    void applyStyle(int index, std::vector<CCPoint> const& positions) {
        auto const& style = STYLES[index];
        int mainCh = 100 + index * 3, accCh = mainCh + 1, fillCh = mainCh + 2;
        this->setChannel(mainCh, style.main);
        this->setChannel(accCh, style.accent);
        int fill = (style.accent >> 2) & 0x3F3F3F;
        if (index == 17) fill = 0x205080;
        if (index == 24) fill = 0x1C6CA8;
        this->setChannel(fillCh, fill);

        // Match the level colors to the style
        this->setChannel(1000, BG[index]);      // background
        this->setChannel(1001, GROUND[index]);  // ground
        this->setChannel(1009, GROUND[index]);  // ground 2
        this->setChannel(1002, style.main);     // ground line

        auto has = [&](CCPoint p, float dx, float dy) {
            for (auto q : positions) {
                if (std::abs(q.x - p.x - dx) < 1.f && std::abs(q.y - p.y - dy) < 1.f) return true;
            }
            return false;
        };
        auto drawAll = [&](std::vector<Seg> const& segs, CCPoint p) {
            for (auto const& seg : segs) this->draw(seg, p, seg.acc ? accCh : mainCh);
        };

        Art const look = art(index);

        // Fill first, so it sits under the details
        for (auto p : positions) this->draw({-15,0,15,0,30,false}, p, fillCh, 1);

        for (auto p : positions) {
            drawAll(look.mid, p);
            // Borders only on the outside of the group
            if (!has(p, 0, 30)) {
                drawAll({{-15,15,15,15,3,true},{-15,12,15,12,1,false}}, p);
                drawAll(look.top, p);
            }
            if (!has(p, 0, -30)) {
                drawAll({{-15,-15,15,-15,3,true},{-15,-12,15,-12,1,false}}, p);
                drawAll(look.bot, p);
            }
            if (!has(p, -30, 0)) drawAll({{-15,-15,-15,15,3,true},{-12,-15,-12,15,1,false}}, p);
            if (!has(p, 30, 0)) drawAll({{15,-15,15,15,3,true},{12,-15,12,15,1,false}}, p);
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
        std::vector<Ref<GameObject>> blocks;
        for (auto object : CCArrayExt<GameObject*>(selected)) {
            positions.push_back(object->getPosition());
            blocks.push_back(object);
        }
        StylePicker::create([this, positions, blocks](int i) {
            this->applyStyle(i, positions);
            // Invisible while playing, but still solid
            for (auto const& block : blocks) block->m_isHide = true;
        })->show();
    }
};
