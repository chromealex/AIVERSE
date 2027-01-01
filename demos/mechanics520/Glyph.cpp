#include "Lab.h"
#include "nemilib/systems/Glyph.h"
#include <cmath>

namespace lab {
namespace rune_gate {
using namespace nemi::lib::systems;

constexpr GlyphVocabulary words{1,{1,2}};
constexpr GlyphPhrase phrase{1,2};
constexpr GlyphRule toggle{1,2,BuiltinInteraction::ToggleLock};
struct Puzzle {
    Entity pupil{},gate{};
    uint64_t observation=0;
    int selected=0;
    bool refused=false;
    int glow=0;
};
struct Threshold {
    // This room has just one occupied cell. The gate handler owns every
    // block edit. No navigation or path solver is required in this scene.
    int blockers=1;
    int motion=0;
    bool inside(int x,int y)const{return x==0 && y==0;}
    void block(int x,int y,int width,int height,int delta) {
        if(inside(x,y) && width==1 && height==1)blockers+=delta;
    }
    void cellChanged(int,int){motion=27;}
};

void setup(Simulation& s) {
    s.setCommandAccess(glyphGateAccess().write<Threshold>().writeResource<Puzzle>().stage("input"));
    auto& w=s.world();
    auto& p=w.setResource<Puzzle>();
    p.pupil=w.create();p.gate=w.create();
    w.add<GlyphBook>(p.pupil,GlyphBook{1,1});
    w.add<Owner>(p.pupil,Owner{1});w.add<Owner>(p.gate,Owner{1});
    w.add<game::Unit>(p.gate);
    w.add<game::Footprint>(p.gate,game::Footprint{0,0,1,1});
    w.add<game::BridgeLaid>(p.gate);
    w.add<Threshold>(p.gate);
    s.addSystem(SystemAccess::named("lab.glyph.motion").writeResource<Puzzle>()
        .write<Threshold>().stage("presentation"),[](Simulation& sim) {
            auto* p=sim.world().resource<Puzzle>();
            auto& tile=sim.world().get<Threshold>(p->gate);
            if(tile.motion)--tile.motion;
            if(p->glow)--p->glow;
        });
}

void act(Simulation& s,int action) {
    auto& w=s.world();
    auto& p=*w.resource<Puzzle>();
    if(action==0) {
        uint8_t sign=uint8_t(p.observation%2+1);
        if(observeGlyph(w,p.pupil,words,p.observation+1,sign,words.meanings[sign-1])) {
            ++p.observation;
            p.selected=sign;p.glow=52;p.refused=false;
        }
    } else if(action==1) {
        auto cmd=glyphCommand(w,p.pupil,1,words,phrase,toggle,p.gate,kNullEntity,
            [&](Entity who,const Command& c) {
                return w.tryGetConst<Owner>(who)->player==c.player && c.type==game::kCmdLock &&
                       c.units.size()==1 && c.units.front()==p.gate;
            });
        p.selected=0;p.glow=52;p.refused=!cmd;
        if(!cmd)return;
        game::UnitType type{};
        type.mech.gate=1;
        game::applyGateLockCommand(w,w.get<Threshold>(p.gate),{&type,1},*cmd);
    }
}

std::string status(const World& w,bool ru) {
    const auto& p=*w.resourceConst<Puzzle>();
    const auto& h=w.tryGetConst<GlyphBook>(p.pupil)->entries;
    if(p.refused)return ru?"Не все знаки знакомы. Изучите оба.":"Unknown phrase. Study both signs.";
    if(p.selected==1)return ru?"Первый знак означает «двигать»":"The first sign means 'move'";
    if(p.selected==2)return ru?"Второй знак означает «ворота»":"The second sign means 'gate'";
    if(!h[0].possible)return ru?"Знаки пока неизвестны":"The signs are unknown";
    return w.tryGetConst<game::BridgeLaid>(p.gate)->laid?
        (ru?"Ворота открыты":"Gate open"):(ru?"Ворота закрыты":"Gate closed");
}

void draw(const World& w,Set& s) {
    const auto& p=*w.resourceConst<Puzzle>();
    const auto& book=*w.tryGetConst<GlyphBook>(p.pupil);
    const auto& tile=*w.tryGetConst<Threshold>(p.gate);
    s.add(nemi_demos_lab_glyph(float(tile.motion),tile.blockers==0,p.refused,book.entries[0].possible!=0,book.entries[1].possible!=0,
        int(p.selected),int(p.glow)));
}
} // namespace rune_gate
const Exhibit glyph{"glyph",{"Язык рун","Rune language"},
    {"Изучите два знака. Повторите фразу, чтобы открыть или закрыть ворота.",
     "Study both signs. Speak the phrase to open or close the gate."},
    {"Изучить знак","Study sign"},{"Произнести фразу","Speak phrase"},
    rune_gate::setup,rune_gate::act,rune_gate::status,rune_gate::draw};
} // namespace lab
