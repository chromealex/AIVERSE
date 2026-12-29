#pragma once
// The race HUD of every client (any project with a map "race", docs/races.md): start countdown, place, lap, the
// standings, "wrong way" and the result. Reads only a lib::mechanics::RaceView (presentation never writes the sim).
#include "engine/i18n/Localization.h"
#include "engine/mechanics/RaceSession.h"
#include "engine/platform/Platform.h"
#include "engine/render/FlatDraw.h"
#include <algorithm>
#include <string>
namespace nemi::ui {
inline void drawRaceHud(render::FlatDraw& over,const i18n::Localization& lang,const lib::mechanics::RaceView& v,uint32_t tick,uint32_t tickRate,
                        const platform::Insets& safe={},float listBottom=0){
    if(!v.enabled)return;
    using render::rgba;const float w=over.width(),h=over.height();
    const float right=w-safe.right,top=safe.top;
    auto big=[&](const std::string& text,float y,uint32_t color,float scale){
        const float px=over.fontSize()*scale;const auto ext=over.textSize(px,text);
        over.rect(w/2-ext.x/2-14,y-6,w/2+ext.x/2+14,y+ext.y+6,rgba(10,14,18,170),6);
        over.text(px,w/2-ext.x/2,y,color,text);};
    // Place and lap (top right).
    if(v.place){
        auto place=lang.tr("race.place",i18n::Args().num("place",v.place).num("racers",v.racers));
        auto lap=lang.tr("race.lap",i18n::Args().num("lap",std::max<int>(1,v.lap)).num("laps",v.laps));
        const float px=over.fontSize()*2.2f,wide=std::max(over.textSize(px,place).x,over.textSize(px*0.55f,lap).x);
        over.rect(right-wide-40,top+14,right-14,top+14+px*2+18,rgba(10,14,18,170),6);
        over.text(px,right-wide-27,top+20,rgba(255,214,90,255),place);
        over.text(px*0.55f,right-wide-27,top+24+px,rgba(220,228,236,255),lap);
    }
    // Standings (left, under the status window; listBottom: they end above it, for on-screen controls).
    const size_t rows=std::min<size_t>(v.order.size(),8);
    float y=h*0.32f,px=over.fontSize();
    if(listBottom>0&&rows){
        px=std::clamp((listBottom-top-16)/float(rows)-3,8.f,px);
        y=std::max(top+16,std::min(y,listBottom-float(rows)*(px+3)));
    }
    for(size_t i=0;i<rows;++i){
        auto line=lang.tr("race.row",i18n::Args().num("place",int(i+1)).num("slot",int(v.order[i])));
        bool own=v.order[i]==v.racer;over.text(px,18+safe.left,y,own?rgba(255,214,90,255):rgba(200,208,216,255),line);y+=px+3;
    }
    // Centre messages: countdown, go, wrong way, results.
    auto rate=std::max(1u,tickRate);
    if(v.phase==0&&v.countdownTicks>0)big(std::to_string((v.countdownTicks+rate-1)/rate),h*0.28f,rgba(255,236,120,255),4.f);
    else if(v.phase==1&&v.countdownTicks==0&&v.lap<=1&&v.checkpoint==0&&!v.finished&&tick%(rate*2)<rate)big(lang.tr("race.go"),h*0.28f,rgba(120,255,140,255),3.f);
    if(v.wrongWay&&!v.finished)big(lang.tr("race.wrongWay"),h*0.4f,rgba(255,90,70,255),2.4f);
    if(v.phase==2){
        auto text=v.winner==v.racer&&v.racer?lang.tr("race.won"):lang.tr("race.result",i18n::Args().num("place",v.place).num("racers",v.racers));
        big(text,h*0.22f,rgba(255,236,120,255),2.6f);
    }else if(v.finished)big(lang.tr("race.finished",i18n::Args().num("place",v.place)),h*0.22f,rgba(255,236,120,255),2.2f);
}
}
