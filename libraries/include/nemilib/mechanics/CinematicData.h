#pragma once
#include "engine/mechanics/Namespace.h"
// JSON scene library for cinematic-gameplay (example: examples/libraries/mechanics/scene.json):
// {"domains":[{"id":1,"name":"world","parent":0,"scale":[1,1]}],              optional, default world/player/ui/cinematic
//  "timePresets":[{"id":1,"domain":1,"scale":[0,1],"ticks":6,"priority":1000,"blend":"override"}],
//  "scenes":[{"id":10,"version":1,"trigger":5001,"domain":4,"length":300,"skippable":true,"checkpointBefore":true,
//    "checkpointAfter":true,"marks":[{"id":1,"position":[0,0,2000],"toleranceMilli":500}],
//    "participants":[{"id":1,"mark":1,"lockInput":true,"timeout":120,"fallback":"teleport"}],
//    "cues":[{"id":1,"track":1,"at":0,"kind":"dialogue","ref":9001,"actor":1,"duration":60}],
//    "syncs":[{"id":1,"at":60,"timeout":180,"checkpoint":true,"wait":[{"kind":"lineFinished","cue":1}]}],
//    "qtes":[{"id":1,"at":120,"kind":"press","button":1,"open":10,"close":30,"perfect":[15,20],"onFail":1}]}]}
// Positions are milli-metres, times are ticks (scene positions: steps of the scene's time domain). Unknown keys,
// wrong types, out-of-range integers and broken references throw JsonError("cinematic.<path>: ...").
#include "CinematicScene.h"
#include "engine/data/Json.h"
namespace nemi::lib::mechanics {
inline SceneLibrary readSceneLibrary(const Json& j){
    fledge::LifeRoom room;auto& row=room.row();fledge::readScenes(j,row);const int64_t* at=row.data();
    auto n=[&]{return *at++;};auto u=[&]{return uint32_t(*at++);};
    auto list=[&](auto&& one){for(const int64_t* end=at+1+at[0],*x=(++at,at);x!=end;x=at)one();};
    SceneLibrary lib;
    if(n()){
        lib.time.domains.clear();std::vector<std::size_t> letters;
        list([&]{const int64_t id=n();auto& d=lib.time.domains[id];d.id=n();d.parent=n();d.base.num=n();d.base.den=n();letters.push_back(std::size_t(n()));});
        std::size_t i=0;for(auto& [id,d]:lib.time.domains){(void)id;d.name.assign(at,at+letters[i]);at+=letters[i++];}
    }
    list([&]{
        TimePreset p;const int64_t id=n();p.id=n();p.request.tag=n();p.request.domain=n();p.request.scale.num=n();p.request.scale.den=n();
        const int64_t both=n();p.request.priority=int32_t(both);p.request.duration=uint32_t(uint64_t(both)>>32);p.request.blend=TimeBlend(n());lib.presets.emplace(id,p);
    });
    for(int64_t many=n();many>0;--many){
        SceneDef d;d.id=n();d.version=n();d.trigger=n();d.domain=n();d.length=u();d.skippable=n()!=0;d.checkpointBefore=n()!=0;d.checkpointAfter=n()!=0;
        list([&]{CueDef c;c.id=n();c.track=n();const int64_t when=n();c.at=uint32_t(when);c.kind=CueKind(when>>32);c.ref=n();c.actor=n();const int64_t last=n();c.duration=uint32_t(last);c.essential=last>>32!=0;d.cues.push_back(c);});
        std::vector<std::pair<int64_t,int64_t>> waits;
        list([&]{SyncDef s;s.id=n();s.at=u();s.timeout=u();s.checkpoint=n()!=0;const int64_t first=n()/5,count=n();waits.push_back({first,count});d.syncs.push_back(std::move(s));});
        std::vector<WaitDef> all;std::vector<std::pair<int64_t,int64_t>> people;
        list([&]{WaitDef w;w.kind=WaitKind(n());w.cue=n();w.marker=n();const int64_t first=n(),count=n();people.push_back({first,count});all.push_back(w);});
        const int64_t* listed=at+1;at=listed+at[0];
        for(std::size_t i=0;i<all.size();++i)all[i].participants.assign(listed+people[i].first,listed+people[i].first+people[i].second);
        for(std::size_t i=0;i<d.syncs.size();++i)d.syncs[i].waits.assign(all.begin()+waits[i].first,all.begin()+waits[i].first+waits[i].second);
        std::vector<std::pair<int64_t,int64_t>> steps;
        list([&]{
            QteDef q;q.id=n();q.at=u();q.kind=QteKind(n());q.button=n();q.open=u();q.close=u();q.perfectOpen=u();q.perfectClose=u();q.count=u();q.hold=u();
            q.strict=n()!=0;q.onSuccess=n();q.onFail=n();q.failAborts=n()!=0;const int64_t first=n(),count=n();steps.push_back({first,count});d.qtes.push_back(std::move(q));
        });
        const int64_t* keys=at+1;at=keys+at[0];
        for(std::size_t i=0;i<d.qtes.size();++i)for(int64_t k=0;k<steps[i].second;++k)d.qtes[i].steps.push_back({keys[steps[i].first+2*k],uint32_t(keys[steps[i].first+2*k+1])});
        std::vector<int64_t> marks;list([&]{marks.push_back(n());n();});
        for(auto id:marks){MarkDef m;m.id=id;auto c=[&]{return Real::fromRatio(n(),1000);};m.position.x=c();m.position.y=c();m.position.z=c();m.tolerance=c();d.marks.emplace(id,m);}
        list([&]{ParticipantDef p;const int64_t id=n();p.id=n();p.mark=n();p.lockInput=n()!=0;p.timeout=u();p.fallback=StagingFallback(n());d.participants.emplace(id,p);});
        if(d.trigger)lib.triggers.emplace(d.trigger,d.id);
        const int64_t id=d.id;lib.scenes.emplace(id,std::move(d));
    }
    return lib;
}
}
