#pragma once
#include "engine/mechanics/Namespace.h"
// stepScene: one authoritative tick of the cinematic scene runner (see CinematicScene.h for the model).
// Order inside a tick: options, commands (by seq; seq <= lastCommand ignored), host reports (line finished /
// markers, validated against cue emission and the current tick), then unless paused: start a pending scene
// (triggered on an earlier tick), staging (poses/arrivals, timeouts, fallbacks), QTE judging, sync waits,
// timeline advance by the scene domain's steps. Paused ticks shift every tick-anchored deadline (gap ticks keep
// the previous pause state, the current tick takes the new one).
#include "CinematicScene.h"
#include <cstring>
namespace nemi::lib::mechanics {
namespace detail_scene {
static_assert(sizeof(SceneEvent)==64&&offsetof(SceneEvent,flags)==56&&sizeof(LineReport)==16&&sizeof(MarkerReport)==24&&sizeof(QteInput)==24);
// Scenes that commands and the queue speak of: what is needed to begin one.
struct Others {
    const SceneLibrary& lib;fledge::LifeRow &rows,&people;
    int64_t row(int64_t scene){
        for(std::size_t i=0;i<rows.size();i+=5)if(rows[i]==scene)return int64_t(i/5);
        auto it=lib.scenes.find(scene);if(it==lib.scenes.end())return -1;
        const auto& d=it->second;fledge::rowAdd(rows,scene,d.version,d.checkpointBefore,d.checkpointAfter,d.participants.size());
        for(const auto& [id,p]:d.participants){(void)p;people.push_back(id);}
        return int64_t(rows.size()/5)-1;
    }
};
template<class T> void take(const int64_t*& from,int64_t words,std::vector<T>& out){out.resize(std::size_t(words)*8/sizeof(T));if(words)std::memcpy(static_cast<void*>(out.data()),from,std::size_t(words)*8);from+=words;}
}
inline std::optional<SceneReport> stepScene(const SceneLibrary& lib,SceneState& state,uint32_t tick,const SceneInput& in){
    static const SceneDef none;const SceneDef* def=&none;
    if(state.scene){auto it=lib.scenes.find(state.scene);if(it==lib.scenes.end())return {};def=&it->second;}
    if(in.poses.size()>kSceneMaxActors||in.commands.size()>kSceneMaxInput||!valid(lib))return {};
    fledge::LifeRoom room;fledge::LifePlaces<Real> places;fledge::SceneRows rows(room);fledge::SceneAsked<Real> asked(room,places);
    detail_scene::Others others{lib,asked.others,asked.othersPeople};
    detail_scene::write(state,rows,[&](int64_t scene){return others.row(scene);});
    for(const auto& c:in.commands){
        int64_t scene=c.kind==SceneCommandKind::TriggerScene?c.value:c.kind==SceneCommandKind::TriggerCue?sceneForCue(lib,c.value):0;
        fledge::rowAdd(asked.orders,c.seq,c.kind,c.value,scene,scene?others.row(scene):-1,c.bindings.size());
        for(auto [p,e]:c.bindings)fledge::rowAdd(asked.ties,p,e);
    }
    const auto lines=detail_time::words(in.finished);asked.finished.assign(lines.begin(),lines.end());
    const auto marks=detail_time::words(in.markers);asked.markers.assign(marks.begin(),marks.end());
    const auto keys=detail_time::words(in.qte);asked.keys.assign(keys.begin(),keys.end());
    for(const auto& p:in.poses){asked.standing.push_back(p.participant);fledge::rowAdd(asked.spots,p.position.x,p.position.y,p.position.z);}
    for(auto [d,n]:in.domainSteps)fledge::rowAdd(asked.steps,d,n);
    std::array<int64_t,5> options;if(in.options){options=detail_qte::row(*in.options);asked.options=options;}
    asked.arrived=in.arrived;
    auto& answer=room.row();
    if(!fledge::stepSceneRows<Real>(rows,detail_scene::sheet(*def,room,places),tick,asked,answer))return {};

    SceneReport report;const int64_t* size=answer.data();const int64_t* at=size+12;const int64_t scene=state.scene,changed=size[11];
    detail_scene::take(at,size[0],report.events);
    for(const int64_t* end=at+size[1];at!=end;++at){auto q=lib.presets.at(*at).request;q.tag=scene;report.timeAdd.push_back(q);}
    detail_scene::take(at,size[2],report.timeCancelTags);report.cuesSkipped=uint32_t(size[10]);
    if(changed&1)detail_scene::take(at,size[3],state.essentialDone);
    if(changed&2){
        state.cues.clear();const int64_t* m=at+size[4];
        for(const int64_t *end=m,*last=m+size[5];at!=end;at+=4){
            CueRecord r{uint32_t(at[1]),at[2],at[3]!=0,{}};for(;m!=last&&m[0]==at[0];m+=2)r.markers.push_back(m[1]);
            state.cues.emplace_hint(state.cues.end(),at[0],std::move(r));
        }
        at=m;
    }
    if(changed&4){
        state.participants.clear();
        for(const int64_t* end=at+size[6];at!=end;at+=6)state.participants.emplace_hint(state.participants.end(),at[0],ParticipantState{at[1],at[2],StageStatus(at[3]),uint32_t(at[4]),at[5]!=0});
    }
    if(changed&8){state.results.clear();for(const int64_t* end=at+size[7];at!=end;at+=2)state.results.emplace_hint(state.results.end(),at[0],QteOutcome(at[1]));}
    if(changed&16){
        state.queue.clear();const int64_t* ties=at+size[8];
        for(const int64_t* end=ties;at!=end;at+=4){QueuedScene q{at[0],{}};for(int64_t i=0;i<at[3];++i)q.bindings.push_back({ties[at[2]+2*i],ties[at[2]+2*i+1]});state.queue.push_back(std::move(q));}
    }
    const auto& n=rows.state;auto u=[&](int i){return uint32_t(n[std::size_t(i)]);};
    state.scene=n[0];state.version=n[1];state.phase=ScenePhase(n[2]);state.paused=n[3]!=0;state.skippedScene=n[4]!=0;state.position=u(5);state.cursor=u(6);state.nextStop=u(7);
    state.lastSync=u(8);state.triggeredAt=u(9);state.stopAt=u(10);state.deadline=u(11);state.lastCommand=uint64_t(n[12]);state.lastTick=u(13);state.initialized=n[14]!=0;
    state.lastScene=n[15];state.lastOutcome=SceneOutcome(n[16]);state.qte=detail_qte::progress(n.data()+22);if(in.options)state.options=*in.options;
    return report;
}
}
