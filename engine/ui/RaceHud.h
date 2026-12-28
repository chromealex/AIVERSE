#pragma once
// The race HUD of every client (any project with a map "race", docs/races.md): start countdown, place, lap, the
// standings, "wrong way" and the result. Reads only a lib::mechanics::RaceView (presentation never writes the sim).
#include "engine/i18n/Localization.h"
#include "engine/mechanics/RaceSession.h"
#include "engine/platform/Platform.h"
#include "third_party/imgui/imgui.h"
#include <algorithm>
#include <cfloat>
#include <string>
namespace aiverse::ui {
inline void drawRaceHud(const i18n::Localization& lang,const lib::mechanics::RaceView& v,uint32_t tick,uint32_t tickRate,
                        const platform::Insets& safe={},float listBottom=0){
    if(!v.enabled)return;
    auto* draw=ImGui::GetForegroundDrawList();auto size=ImGui::GetIO().DisplaySize;float w=size.x,h=size.y;
    const float right=w-safe.right,top=safe.top;
    auto big=[&](const std::string& text,float y,ImU32 color,float scale){
        auto* font=ImGui::GetFont();float px=ImGui::GetFontSize()*scale;auto ext=font->CalcTextSizeA(px,FLT_MAX,0,text.c_str());
        draw->AddRectFilled({w/2-ext.x/2-14,y-6},{w/2+ext.x/2+14,y+ext.y+6},IM_COL32(10,14,18,170),6);
        draw->AddText(font,px,{w/2-ext.x/2,y},color,text.c_str());};
    // Place and lap (top right).
    if(v.place){
        auto place=lang.tr("race.place",i18n::Args().num("place",v.place).num("racers",v.racers));
        auto lap=lang.tr("race.lap",i18n::Args().num("lap",std::max<int>(1,v.lap)).num("laps",v.laps));
        auto* font=ImGui::GetFont();float px=ImGui::GetFontSize()*2.2f;auto e1=font->CalcTextSizeA(px,FLT_MAX,0,place.c_str());
        e1.x=std::max(e1.x,font->CalcTextSizeA(px*0.55f,FLT_MAX,0,lap.c_str()).x);
        draw->AddRectFilled({right-e1.x-40,top+14},{right-14,top+14+px*2+18},IM_COL32(10,14,18,170),6);
        draw->AddText(font,px,{right-e1.x-27,top+20},IM_COL32(255,214,90,255),place.c_str());
        draw->AddText(font,px*0.55f,{right-e1.x-27,top+24+px},IM_COL32(220,228,236,255),lap.c_str());
    }
    // Standings (left, under the status window; listBottom: they end above it, for on-screen controls).
    const size_t rows=std::min<size_t>(v.order.size(),8);
    float y=h*0.32f,px=ImGui::GetFontSize();
    if(listBottom>0&&rows){
        px=std::clamp((listBottom-top-16)/float(rows)-3,8.f,px);
        y=std::max(top+16,std::min(y,listBottom-float(rows)*(px+3)));
    }
    for(size_t i=0;i<rows;++i){
        auto line=lang.tr("race.row",i18n::Args().num("place",int(i+1)).num("slot",int(v.order[i])));
        bool own=v.order[i]==v.racer;draw->AddText(ImGui::GetFont(),px,{18+safe.left,y},own?IM_COL32(255,214,90,255):IM_COL32(200,208,216,255),line.c_str());y+=px+3;
    }
    // Centre messages: countdown, go, wrong way, results.
    auto rate=std::max(1u,tickRate);
    if(v.phase==0&&v.countdownTicks>0)big(std::to_string((v.countdownTicks+rate-1)/rate),h*0.28f,IM_COL32(255,236,120,255),4.f);
    else if(v.phase==1&&v.countdownTicks==0&&v.lap<=1&&v.checkpoint==0&&!v.finished&&tick%(rate*2)<rate)big(lang.tr("race.go"),h*0.28f,IM_COL32(120,255,140,255),3.f);
    if(v.wrongWay&&!v.finished)big(lang.tr("race.wrongWay"),h*0.4f,IM_COL32(255,90,70,255),2.4f);
    if(v.phase==2){
        auto text=v.winner==v.racer&&v.racer?lang.tr("race.won"):lang.tr("race.result",i18n::Args().num("place",v.place).num("racers",v.racers));
        big(text,h*0.22f,IM_COL32(255,236,120,255),2.6f);
    }else if(v.finished)big(lang.tr("race.finished",i18n::Args().num("place",v.place)),h*0.22f,IM_COL32(255,236,120,255),2.2f);
}
}
