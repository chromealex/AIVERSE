#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: breakable objects. Health with per damage type scale (milli, 0 = immune) and
// threshold (hits whose scaled damage is below it are ignored), ordered damage stages reached when health
// drops to a stage's health, and debris spawn requests as data (kind, count, position, seed). Damage events
// carry ids strictly increasing per object; a repeated or older id is ignored, so delayed duplicates never
// apply twice. No presentation: a Box3D world may simulate the requested debris as non-authoritative visuals.
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
struct DamageRule {int64_t type=0,scaleMilli=1000,threshold=0;};
struct DebrisSpec {int64_t kind=0;uint32_t count=1;};
struct BreakStage {int64_t stage=0,health=0;std::vector<DebrisSpec> debris;}; // reached when health <= this.health
// damage sorted by type; stages: ascending stage id with strictly decreasing health in (0, health).
struct BreakableDef {int64_t id=0,health=100,defaultScaleMilli=1000;std::vector<DamageRule> damage;std::vector<BreakStage> stages;std::vector<DebrisSpec> brokenDebris;};
using BreakableDefs=std::map<int64_t,BreakableDef>;
namespace detail_breakables {
inline fledge::BreakRows rows(PhysRoom& room){auto &things=room.row(),&rules=room.row(),&steps=room.row(),&pieces=room.row();return {things,rules,steps,pieces};}
inline void put(const fledge::BreakRows& r,int64_t key,const BreakableDef& d){
    const auto falls=[&](const std::vector<DebrisSpec>& list){auto* w=fledge::rowEnd(r.pieces,2*list.size());for(const auto& x:list)fledge::rowWrite(w,x.kind,x.count);return int64_t(r.pieces.size()/2);};
    const auto rule=int64_t(r.rules.size()/3),step=int64_t(r.steps.size()/4);
    {auto* w=fledge::rowEnd(r.rules,3*d.damage.size());for(const auto& x:d.damage)fledge::rowWrite(w,x.type,x.scaleMilli,x.threshold);}
    for(const auto& x:d.stages){const auto from=int64_t(r.pieces.size()/2);fledge::rowAdd(r.steps,x.stage,x.health,from,falls(x.debris));}
    const auto from=int64_t(r.pieces.size()/2);
    fledge::rowAdd(r.things,key,d.health,d.defaultScaleMilli,key!=d.id,rule,int64_t(r.rules.size()/3),step,int64_t(r.steps.size()/4),from,falls(d.brokenDebris));
}
}
inline bool valid(const BreakableDef& d){PhysRoom room;const auto r=detail_breakables::rows(room);detail_breakables::put(r,d.id,d);return fledge::soundBreaking(r);}
inline bool valid(const BreakableDefs& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

struct BreakableInstance {int64_t health=0,stage=0,lastDamage=0;bool broken=false;};
struct BreakableState {std::map<int64_t,BreakableInstance> objects;uint32_t lastTick=0;bool initialized=false;};
struct DamageInput {int64_t id=0,object=0,type=0,amount=0,source=0;Vec3 position{};};
// stage 0 = final break debris. seed: deterministic per (object, stage, damage id) for presentation scatter.
struct DebrisRequest {int64_t object=0,stage=0,kind=0;uint32_t count=0;Vec3 position{};uint64_t seed=0;};
struct BreakableReport {std::vector<InteractionEvent> events;std::vector<DebrisRequest> debris;};

inline bool addBreakable(BreakableState& s,const BreakableDef& d){return valid(d)&&s.objects.size()<kPhysMaxObjects&&s.objects.emplace(d.id,BreakableInstance{d.health,0,0,false}).second;}
inline int64_t breakableScaled(const BreakableDef& d,const DamageInput& x){PhysRoom room;const auto r=detail_breakables::rows(room);detail_breakables::put(r,d.id,d);return fledge::harmDone(r.things,r.rules,x.type,x.amount);}
inline int64_t breakableThreshold(const BreakableDef& d,int64_t type){PhysRoom room;const auto r=detail_breakables::rows(room);detail_breakables::put(r,d.id,d);return fledge::harmNeeded(r.things,r.rules,type);}

// One tick: damage in ascending (object, id). Events: Damaged (value = applied), DamageIgnored (value = reason),
// StageReached (value = stage id), Broken. Unknown objects, non-positive ids/types or negative amounts reject the tick.
// The rules are in engine/fledge/breaking_things.fdg.
inline std::optional<BreakableReport> stepBreakables(const BreakableDefs& defs,BreakableState& state,uint32_t tick,std::span<const DamageInput> damage){
    std::optional<BreakableReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||damage.size()>kPhysMaxCommands)return out;
    PhysRoom room;const auto things=detail_breakables::rows(room);auto &now=room.row(),&blows=room.row(),&events=room.row(),&falls=room.row();
    for(const auto& [id,d]:defs)detail_breakables::put(things,id,d);
    {auto* w=fledge::rowEnd(now,5*state.objects.size());for(const auto& [id,x]:state.objects)fledge::rowWrite(w,id,x.health,x.stage,x.lastDamage,x.broken);}
    std::vector<const DamageInput*> order;order.reserve(damage.size());for(const auto& x:damage)order.push_back(&x);
    std::stable_sort(order.begin(),order.end(),[](const auto* a,const auto* b){return a->object!=b->object?a->object<b->object:a->id<b->id;});
    {auto* w=fledge::rowEnd(blows,5*order.size());for(const auto* x:order)fledge::rowWrite(w,x->id,x->object,x->type,x->amount,!physBounded(x->position));}
    if(!fledge::stepBreaking(things,now,blows,events,falls))return out;
    auto& r=out.emplace();r.events.reserve(events.size()/3);r.debris.reserve(falls.size()/5);
    for(std::size_t i=0;i<events.size();i+=3){const auto& x=*order[std::size_t(events[i+1])];r.events.push_back({InteractionEventKind(events[i]),x.object,x.source,events[i+2],0,x.position});}
    for(std::size_t i=0;i<falls.size();i+=5){const auto& x=*order[std::size_t(falls[i])];r.debris.push_back({x.object,falls[i+1],falls[i+2],uint32_t(falls[i+3]),x.position,uint64_t(falls[i+4])});}
    const int64_t* w=now.data();for(auto& [id,x]:state.objects){(void)id;x={w[1],w[2],w[3],w[4]!=0};w+=5;}
    state.lastTick=tick;state.initialized=true;return out;
}
}
