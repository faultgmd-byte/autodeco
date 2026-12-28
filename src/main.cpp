#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cmath>
#include <vector>
using namespace geode::prelude;

struct Style { const char* name; int main; int accent; char top; char mid; char bot; };
static const Style STYLES[40] = {
 {"Amethyst",0xF6E3FE,0xB37FF2,'s','d','o'}, {"Cosmic",0xE8F4FE,0x8EABD9,'o','*','-'},
 {"Lava",0xFDE4A8,0xF9D15D,'s','v','r'},     {"Ice",0xE9FEFE,0xAEDFF6,'-','*','r'},
 {"Jungle",0xCBFA8F,0x4CA636,'g','h','r'},   {"Temple",0xFDEC93,0xD49820,'c','q','-'},
 {"Circuit",0xCAFCDA,0x70D595,'o','z','-'},  {"Castle",0xE9F4FE,0x6E829F,'h','b','-'},
 {"Candy",0xFFF4FA,0xF17CB7,'-','/','-'},    {"Ocean",0xC7F6FE,0x60B9E3,'o','w','-'},
 {"Industrial",0xFCEB89,0xE4B629,'-','/','-'},{"Sakura",0xFEEFFB,0xE0ACC3,'o','*','-'},
 {"Desert",0xFCE0A0,0xB38452,'s','d','-'},   {"Toxic",0xDCFDA3,0xA1DE6B,'g','d','r'},
 {"Steam",0xF7D7A1,0xD18A3F,'-','e','-'},    {"Void",0xD7DBFC,0x6B7DD8,'o','q','-'},
 {"Neon",0x3FE8F9,0xF04DC6,'-','/','-'},     {"Snow",0xF6FDFD,0x8FCFF2,'n','/','o'},
 {"Blood",0xF29894,0xD2333D,'-','/','r'},    {"Forest",0xD0F49E,0x58A330,'g','d','g'},
 {"Gothic",0xDACFDB,0xBE2A45,'t','a','-'},   {"Matrix",0xD6FCDA,0x55CB67,'-','|','-'},
 {"Sunset",0xFCDF98,0xE95B46,'-','a','-'},   {"Crypt",0xDCEFCA,0x8DB572,'g','t','-'},
 {"Cloudy",0xF6FEFD,0x97D8FD,'n','h','-'},   {"Honey",0xFDE9A5,0xE8B74F,'-','e','r'},
 {"Retro",0xF060D0,0xF0A830,'-','x','-'},    {"Marble",0xFCFBF1,0xE2D8BC,'-','x','-'},
 {"Thunder",0xF8F8E8,0xE7DA78,'o','v','-'},  {"Royal",0xFAECB3,0xE5C16F,'c','q','-'},
 {"Tidal Wave",0xBFF8FF,0x1FC8E8,'-','-','-'},{"Eon",0xF1E4FF,0x9D5CFF,'-','-','-'},
 {"Acu",0xE4FFF4,0x2FE0A0,'-','-','-'},       {"Glow",0xFFFFFF,0x3DF5FF,'-','-','-'},
 {"Acheron",0xFFB0A8,0xE01020,'-','-','-'},   {"Christmas",0xFFFFFF,0xE5333B,'-','-','-'},
 {"Nullscapes",0xF4F4F4,0x8C8C8C,'-','-','-'},{"Sakura V2",0xFFE3F0,0xFF6FAE,'-','-','-'},
 {"Retray",0xFFF0C8,0xFF8A2A,'-','-','-'},    {"Minecraft",0x7FD34E,0x9B6A40,'-','-','-'},
};

static const int BG[40] = {0x301653,0x0F1C48,0x3E1406,0x2271AC,0x193E12,0x422E0D,0x0A301B,0x2E394B,0x9E4074,0x0F487F,0x2C2618,0x763A54,0x573416,0x18340E,0x422610,0x181240,0x2B0C45,0x3D88BF,0x3B0A10,0x243312,0x2A1A25,0x09220D,0x602043,0x253020,0x3FA6E1,0x4E3315,0x22154D,0x92959E,0x21223E,0x3A1C58,0x06324F,0x1E0B47,0x06352B,0x0A2A4A,0x2A0205,0x0F3D2A,0x1C1C1C,0x6B2150,0x3A1606,0x5C94E0};
static const int FILL[40] = {0x180828,0x081828,0x180808,0x184878,0x082808,0x281808,0x081808,0x182838,0x6A2850,0x082848,0x080808,0x482838,0x382808,0x082808,0x281808,0x080828,0x080818,0x185888,0x180808,0x181808,0x180818,0x081808,0x381828,0x181818,0x1868A8,0x281808,0x080828,0x889898,0x081818,0x180838,0x04182C,0x0C0422,0x031A14,0x041220,0x0C0000,0x0C2418,0x000000,0x3A0F2C,0x1C0A04,0x5A3C24};
static const int GROUND[40] = {0x120821,0x050A1E,0x160805,0x0F3661,0x0A1B08,0x1A1207,0x04130C,0x161E29,0x5C1F48,0x051E3D,0x11100B,0x3D1C2F,0x261609,0x0A1906,0x1D1008,0x08061B,0x10041C,0x204C79,0x170406,0x0D1808,0x100B12,0x030E06,0x260D2A,0x10150E,0x1D68A9,0x221608,0x0E0824,0x5C606C,0x0C0E1B,0x180A2B,0x031422,0x0D0424,0x03160F,0x05152A,0x120103,0xC8D8E0,0x0A0A0A,0x3B102C,0x1E0B03,0x3F7A2C};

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
    // Tidal Wave: rolling crests
    case 30: for (float x : {-15.f,0.f}) { L(t,x,16,x+8,25,3); L(t,x+8,25,x+13,21,2,true); } for (float y : {6.f,-5.f}) { L(m,-15,y,-5,y+5,2,true); L(m,-5,y+5,5,y-2,2); L(m,5,y-2,15,y,2,true); } D(b,-6,-20,3,true); D(b,7,-23,2); break;
    // Eon: hourglass crystal
    case 31: R(t,0,23,5,true); L(t,-12,16,-6,20,2); L(t,12,16,6,20,2); ring(m,0,0,12,true); L(m,-6,7,6,-7,2); L(m,-6,-7,6,7,2); L(m,-6,7,6,7,2); L(m,-6,-7,6,-7,2); R(b,0,-21,4); break;
    // Acu: sharp chevrons
    case 32: L(t,-11,16,-6,25,3,true); L(t,-6,25,-1,16,3,true); L(t,3,16,7,22,2); L(t,7,22,11,16,2); for (float x : {-9.f,1.f}) { L(m,x,9,x+8,0,3); L(m,x+8,0,x,-9,3,true); } break;
    // Glow: neon core
    case 33: L(t,-15,19,15,19,1,true); D(t,0,24,3); ring(m,0,0,9,true); D(m,0,0,7); D(m,-10,10,2,true); D(m,10,-10,2,true); L(b,-15,-19,15,-19,1,true); break;
    // Acheron: horns and an eye
    case 34: L(t,-12,15,-13,27,4,true); L(t,12,15,13,27,4,true); L(t,0,15,0,21,3); L(m,-11,0,0,7,2); L(m,0,7,11,0,2); L(m,11,0,0,-7,2); L(m,0,-7,-11,0,2); L(m,0,-5,0,5,3,true); L(b,-5,-15,-5,-25,3,true); L(b,7,-15,7,-21,3,true); break;
    // Christmas: snow caps, lights and a tree
    case 35: caps(t); L(m,0,8,-7,0,3); L(m,0,8,7,0,3); L(m,0,2,-10,-8,3); L(m,0,2,10,-8,3); L(m,-10,-8,10,-8,2); L(m,0,-8,0,-13,4,true); D(m,0,11,4,true); D(b,-8,-20,5,true); D(b,8,-20,5); break;
    // Nullscapes: broken glitch lines
    case 36: L(t,-13,18,-3,18,2); L(t,1,21,12,21,1,true); L(m,-13,8,2,8,3); L(m,5,8,11,8,3,true); L(m,-8,1,13,1,1,true); L(m,-12,-6,-7,-6,4,true); L(m,-3,-6,9,-6,2); D(m,11,-11,3); L(b,-9,-19,4,-19,1); break;
    // Sakura V2: five-petal blossom
    case 37: R(t,-7,21,5,true); D(t,6,24,3,true); for (int k = 0; k < 5; k++) { float a = 1.5708f + k*1.2566f; L(m,std::cos(a)*3,std::sin(a)*3,std::cos(a)*10,std::sin(a)*10,5,true); } D(m,0,0,4); R(b,7,-21,4,true); break;
    // Retray: stacked trays
    case 38: L(t,-12,19,12,19,3,true); L(t,-7,24,7,24,2); for (float y : {7.f,-6.f}) { L(m,-11,y,11,y,3); L(m,-11,y,-11,y+5,2,true); L(m,11,y,11,y+5,2,true); } break;
    // Minecraft: grass on dirt pixels
    case 39: L(t,-15,12,15,12,6); for (float x : {-10.f,0.f,10.f}) D(t,x,7,5); for (auto p : {std::pair{-9.f,-1.f}, {4.f,2.f}, {11.f,-7.f}, {-3.f,-9.f}}) D(m,p.first,p.second,5,true); D(m,-11,-11,3,true); break;
    }
    return r;
}

static bool isOneOf(int id, std::initializer_list<int> ids) {
    for (int x : ids) if (x == id) return true;
    return false;
}

// 0 block, 1 spike, 2 slope, 3 portal, 4 orb, 5 pad
static int kindOf(GameObject* o) {
    int id = o->m_objectID;
    if (isOneOf(id, {10,11,12,13,45,46,47,99,101,111,200,201,202,203,286,287,660,745,747,749,1331,1334,1933})) return 3;
    if (isOneOf(id, {36,84,141,1022,1330,1333,1594,1704,1751,3004,3027})) return 4;
    if (isOneOf(id, {35,67,140,1332,3005})) return 5;
    if (o->m_objectType == GameObjectType::Slope) return 2;
    if (o->m_objectType == GameObjectType::Hazard) return 1;
    return 0;
}

static ccColor4F colorOf(int rgb) {
    return ccc4FFromccc3B({ GLubyte(rgb >> 16), GLubyte(rgb >> 8), GLubyte(rgb) });
}

static void box(CCDrawNode* draw, float x1, float y1, float x2, float y2, int rgb) {
    CCPoint points[4] = { {x1,y1}, {x2,y1}, {x2,y2}, {x1,y2} };
    draw->drawPolygon(points, 4, colorOf(rgb), 0.f, colorOf(rgb));
}

// A small picture of one style, built from the same shapes as the real deco
static CCNode* makeCard(int i) {
    auto const& style = STYLES[i];
    auto node = CCNode::create();
    node->setContentSize({ 86.f, 40.f });
    auto draw = CCDrawNode::create();
    draw->setBlendFunc({ GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
    node->addChild(draw);

    box(draw, 0, 0, 86, 40, style.accent);
    box(draw, 1, 1, 85, 39, GROUND[i]);
    box(draw, 1, 11, 85, 39, BG[i]);

    float const k = .55f, y = 17.f, left = 10.f, right = left + 4 * 30 * k;
    box(draw, left, y - 15 * k, right, y + 15 * k, FILL[i]);
    Art const look = art(i);
    for (int b = 0; b < 4; b++) {
        float x = left + (b + .5f) * 30 * k;
        for (auto const* group : { &look.top, &look.mid, &look.bot }) {
            for (auto const& g : *group) {
                draw->drawSegment({ x + g.x1 * k, y + g.y1 * k }, { x + g.x2 * k, y + g.y2 * k },
                    g.w * k / 2, colorOf(g.acc ? style.accent : style.main));
            }
        }
    }
    for (float edge : { y - 15 * k, y + 15 * k }) draw->drawSegment({ left, edge }, { right, edge }, .7f, colorOf(style.main));
    for (float edge : { left, right }) draw->drawSegment({ edge, y - 15 * k }, { edge, y + 15 * k }, .7f, colorOf(style.main));

    auto label = CCLabelBMFont::create(fmt::format("{} {}", i + 1, style.name).c_str(), "goldFont.fnt");
    label->setScale(.3f);
    label->setAnchorPoint({ 0.f, .5f });
    label->setPosition({ 3.f, 34.f });
    node->addChild(label);
    return node;
}

class StylePicker : public geode::Popup {
protected:
    Function<void(int)> m_pick;

    bool init(Function<void(int)> pick) {
        if (!Popup::init(460.f, 300.f)) return false;
        m_pick = std::move(pick);
        this->setTitle("Choose a style");
        for (int i = 0; i < 40; i++) {
            auto button = CCMenuItemSpriteExtra::create(makeCard(i), this, menu_selector(StylePicker::onPick));
            button->setTag(i);
            button->setScale(.75f);
            button->m_baseScale = .75f;
            button->setPosition({ 52.f + (i % 5) * 89.f, 250.f - (i / 5) * 33.f });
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
        menu->setPosition({ size.width * .19f, size.height * .79f });
        menu->setID("auto-deco-menu"_spr);
        this->addChild(menu, 100);
        return true;
    }

    void setChannel(int channel, int rgb) {
        ccColor3B color = { GLubyte(rgb >> 16), GLubyte(rgb >> 8), GLubyte(rgb) };
        // The level settings copy is the one that gets saved with the level
        GJEffectManager* managers[] = { m_editorLayer->m_levelSettings->m_effectManager, m_editorLayer->m_effectManager };
        for (auto manager : managers) {
            if (!manager) continue;
            auto action = manager->getColorAction(channel);
            if (!action) continue;
            action->m_color = color;
            action->m_fromColor = color;
            action->m_toColor = color;
        }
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

    void decorate(GameObject* o, int mainCh, int accCh) {
        int kind = kindOf(o);
        float w = o->getContentSize().width / 2, h = o->getContentSize().height / 2;
        std::vector<Seg> segs;
        if (kind == 1) segs = {{-15,-15,0,15,3,false},{0,15,15,-15,3,false},{-15,-15,15,-15,3,false},{-6,-11,0,2,2,true},{0,2,6,-11,2,true}};
        if (kind == 2) segs = {{-w,-h,w,h,3,false},{-w,-h,w,-h,2,false},{w,-h,w,h,2,false},{-w*.3f,-h*.7f,w*.7f,h*.3f,2,true}};
        if (kind == 3) segs = {{-20,-42,-26,0,4,false},{-26,0,-20,42,4,false},{20,-42,26,0,4,false},{26,0,20,42,4,false},{-12,48,12,48,3,true},{-12,-48,12,-48,3,true}};
        if (kind == 4) segs = {{-24,0,0,24,2,false},{0,24,24,0,2,false},{24,0,0,-24,2,false},{0,-24,-24,0,2,false},{-22,20,-18,20,4,true},{18,20,22,20,4,true},{-22,-20,-18,-20,4,true},{18,-20,22,-20,4,true}};
        if (kind == 5) segs = {{-16,-5,16,-5,3,false},{-10,5,-10,14,2,true},{0,7,0,19,2,true},{10,5,10,14,2,true}};

        // Follow the object's flip, size and rotation
        float sx = std::abs(o->getScaleX()) * (o->isFlipX() ? -1.f : 1.f);
        float sy = std::abs(o->getScaleY()) * (o->isFlipY() ? -1.f : 1.f);
        float a = -o->getRotation() * 3.14159265f / 180.f;
        float c = std::cos(a), n = std::sin(a);
        auto origin = o->getPosition();
        for (auto seg : segs) {
            float x1 = seg.x1 * sx, y1 = seg.y1 * sy, x2 = seg.x2 * sx, y2 = seg.y2 * sy;
            Seg turned = { x1*c - y1*n, x1*n + y1*c, x2*c - y2*n, x2*n + y2*c, seg.w, seg.acc };
            this->draw(turned, origin, seg.acc ? accCh : mainCh, 3);
        }
    }

    void applyStyle(int index, std::vector<CCPoint> const& positions, std::vector<Ref<GameObject>> const& others) {
        auto const& style = STYLES[index];
        int mainCh = 100 + index * 3, accCh = mainCh + 1, fillCh = mainCh + 2;
        this->setChannel(mainCh, style.main);
        this->setChannel(accCh, style.accent);
        int fill = FILL[index];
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
            if (!has(p, -30, 0)) drawAll({{-15,-15,-15,15,3,true},{-12,-15,-12,1
