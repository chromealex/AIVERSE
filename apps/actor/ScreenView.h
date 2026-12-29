#pragma once
// Draws what engine/fledge/actor_screen.fdg puts on the screen of the character client, and gives it the numbers of the
// snapshot. Reads only: presentation never writes the simulation.
#include "engine/fledge/ActorHands.h"
#include "engine/fledge/ActorScreen.h"
#include "engine/i18n/Localization.h"
#include "engine/net/authority/Session.h"
#include "engine/render/Renderer3D.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include "third_party/imgui/imgui.h"
#include <algorithm>
#include <cstdio>
#include <string>
namespace nemi::actor::view {
namespace screen=nemi::fledge::screen;
// The text of a mark. `weapon` gives the name of a weapon by its number.
template<class Weapon>
std::string markText(const i18n::Localization& lang,const screen::Mark& m,Weapon weapon){
    using W=screen::With;const auto& words=screen::texts()[size_t(m.text)];
    if(words.key.empty())return weapon(m.with[0]);
    i18n::Args args;
    for(size_t i=0;i<words.with.size();++i){
        const auto& [kind,name]=words.with[i];const int n=m.with[i];
        switch(kind){
            case W::Number:args.num(name,n);break;
            case W::Time:{char b[24];std::snprintf(b,sizeof b,"%d:%02d",n/60,n%60);args.str(name,b);break;}
            case W::Weapon:args.str(name,weapon(n));break;
            case W::Item:args.str(name,lang.tr("actor.item."+std::to_string(n)));break;
        }
    }
    return lang.tr(words.key,args);
}
template<class Weapon>
void drawMarks(ImDrawList* draw,const i18n::Localization& lang,std::span<const screen::Mark> marks,Weapon weapon){
    using K=screen::Kind;std::string before;
    for(const auto& m:marks)switch(m.kind){
        case K::Rect:draw->AddRectFilled({m.x0,m.y0},{m.x1,m.y1},m.color,m.w);break;
        case K::Frame:draw->AddRect({m.x0,m.y0},{m.x1,m.y1},m.color,0,0,m.w);break;
        case K::Disc:draw->AddCircleFilled({m.x0,m.y0},m.x1,m.color,m.with[0]);break;
        case K::Ring:draw->AddCircle({m.x0,m.y0},m.x1,m.color,m.with[0],m.w);break;
        case K::Triangle:draw->AddTriangleFilled({m.x0,m.y0},{m.x1,m.y1},{m.x2,m.y2},m.color);break;
        case K::Quad:draw->AddQuadFilled({m.x0,m.y0},{m.x1,m.y1},{m.x2,m.y2},{m.w,m.z},m.color);break;
        case K::Line:draw->AddLine({m.x0,m.y0},{m.x1,m.y1},m.color,m.w);break;
        case K::Clip:draw->PushClipRect({m.x0,m.y0},{m.x1,m.y1},true);break;
        case K::Unclip:draw->PopClipRect();break;
        case K::Join:before=markText(lang,m,weapon)+"   ";break;
        case K::Text:{
            auto text=markText(lang,m,weapon);if(!before.empty()){text.insert(0,before);before.clear();}
            auto size=ImGui::CalcTextSize(text.c_str());size.x*=m.w;size.y*=m.w;const float x=m.x0-size.x*m.x1;
            if(m.back)draw->AddRectFilled({x-m.x2,m.y0-m.y2},{x+size.x+m.x2,m.y0+size.y+m.y2},m.back,m.z);
            draw->AddText(ImGui::GetFont(),ImGui::GetFontSize()*m.w,{x,m.y0},m.color,text.c_str());break;
        }
        default:break;
    }
}
// `measure` gets the text that sets the size of the letters on a touch screen.
template<class Weapon,class Measure>
void drawPanel(const i18n::Localization& lang,std::span<const screen::Mark> marks,Weapon weapon,Measure measure){
    for(const auto& m:marks){
        const auto text=markText(lang,m,weapon);
        if(m.kind==screen::Kind::Measure){measure(text);continue;}
        if(m.w>0)ImGui::PushTextWrapPos(580);
        if(m.color)ImGui::PushStyleColor(ImGuiCol_Text,m.color);
        ImGui::TextUnformatted(text.c_str());
        if(m.color)ImGui::PopStyleColor();
        if(m.w>0)ImGui::PopTextWrapPos();
    }
}
inline screen::Circle circleOf(const lib::mechanics::LastStandingCircle& c){return {c.center.x.toDouble(),c.center.y.toDouble(),c.radius.toDouble()};}
inline screen::Zone zoneOf(const LastStandingView& v,const CharacterSnapshot& self,const Config& config){
    screen::Zone z;if(!v.enabled||!config.lastStanding)return z;
    const auto& b=config.lastStanding->bounds;
    z.minX=b.min.x.toDouble();z.minZ=b.min.y.toDouble();z.maxX=b.max.x.toDouble();z.maxZ=b.max.y.toDouble();
    z.circle=circleOf(v.circle);z.target=circleOf(v.target);z.bombs=circleOf(v.bombArea);
    z.carrierX=v.carrier.x.toDouble();z.carrierZ=v.carrier.z.toDouble();z.x=self.pos.x.toDouble();z.z=self.pos.z.toDouble();z.yaw=self.yaw.toDouble();
    z.health=self.health;z.slot=self.slot;z.stage=v.stage;z.phase=v.phase;z.dive=v.divePhase;z.seconds=int(v.ticksLeft/std::max(1u,config.tickRate));
    z.alive=v.alive;z.teamsIn=v.teamsIn;z.kills=v.kills;z.place=v.placement;z.teams=v.teams;
    z.enabled=true;z.bombing=v.bombardment;z.door=v.doorOpen;z.outside=v.outside;z.finished=v.finished;
    return z;
}
inline void drawScreen(const i18n::Localization& lang,const screen::Hand& hand,const LastStandingView& v,const CharacterSnapshot& self,const Config& config){
    static thread_local std::vector<screen::Event> feed;static thread_local std::vector<double> crates;feed.clear();crates.clear();
    const auto zone=zoneOf(v,self,config);
    if(zone.enabled){
        using K=lib::mechanics::KillFeedKind;
        for(const auto& e:v.feed)feed.push_back({e.kind<=K::TeamOut?int(e.kind):-1,int(e.subject),int(e.actor),int(e.value)});
        for(auto c:v.crates){crates.push_back(c.x.toDouble());crates.push_back(c.z.toDouble());}
    }
    const auto size=ImGui::GetIO().DisplaySize;
    drawMarks(ImGui::GetForegroundDrawList(),lang,screen::over(hand,zone,feed,crates,size.x,size.y,ImGui::GetFontSize()),[](int){return std::string();});
}
// Wall segments of the current circle within `reach` metres of the viewer (the rest is too far to matter).
template<class Visual>
void drawZoneWall(render::Renderer3D& renderer,const render::Mesh& cube,const LastStandingView& v,Vec3 viewer,world::Cell origin,Visual visual,float reach=400){
    if(!v.enabled)return;
    for(const auto& w:screen::wall(circleOf(v.circle),viewer.x.toDouble(),viewer.z.toDouble(),reach)){
        const Vec3 at{Real::fromRatio(int64_t(w.x*1000),1000),viewer.y-20_fx,Real::fromRatio(int64_t(w.z*1000),1000)};
        renderer.drawMesh(cube,render::mat4::translate(visual(world::relativeTo(at,origin,32)))*render::mat4::rotateY(w.turn)*render::mat4::scale({0.2f,80.f,w.length}),{0.25f,0.55f,1.f,1});
    }
}
}
