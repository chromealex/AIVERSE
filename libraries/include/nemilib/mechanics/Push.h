#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: push/pull heavy objects, free (continuous) or on a grid. Forces of all actors
// pushing one object add up; motion starts only when the horizontal force exceeds friction*mass*gravity.
// Free mode integrates velocity (capped, kinetic friction slows it) with a swept move that slides along
// walls; grid mode moves exactly one cell over gridMoveTicks after a swept clearance test. No falling:
// pushables stay at their height (the owner keeps them on the ground).
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
struct PushableDef {int64_t id=0;uint32_t collider=0;Real mass=50_fx;Vec3 half{Real::fromRatio(1,2),Real::fromRatio(1,2),Real::fromRatio(1,2)};
    int64_t frictionMilli=600;bool grid=false,pullable=true;Real cell=1_fx;};
using Pushables=std::map<int64_t,PushableDef>;
namespace detail_push {
inline std::array<int64_t,6> words(int64_t key,const PushableDef& d){return {key,d.collider,d.frictionMilli,d.grid,d.pullable,key!=d.id};}
inline std::array<Real,5> numbers(const PushableDef& d){return {d.mass,d.half.x,d.half.y,d.half.z,d.cell};}
}
inline bool valid(const PushableDef& d){return fledge::soundPushed<Real>(detail_push::words(d.id,d),detail_push::numbers(d));}
inline bool valid(const Pushables& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

struct PushBody {Vec3 position{},velocity{},from{},to{};int64_t actor=0;uint32_t moveStart=0;bool moving=false,blocked=false,resisted=false;};
struct PushState {std::map<int64_t,PushBody> bodies;uint32_t lastTick=0;bool initialized=false;};
// direction: horizontal push direction (normalized here; y ignored). pull=true means the actor drags the object
// toward itself along direction; it requires a pullable object. force in newtons.
struct PushCommand {int64_t actor=0,object=0;Vec3 direction{};Real force{};bool pull=false;};
struct PushReport {std::vector<InteractionEvent> events;};

inline bool addPushable(PushState& s,const PushableDef& d,Vec3 position){
    if(!valid(d)||!physBounded(position)||s.bodies.size()>=kPhysMaxObjects)return false;
    return s.bodies.emplace(d.id,PushBody{position,{},position,position}).second;
}
inline Real pushResistance(const InteractionConfig& c,const PushableDef& d){return fledge::pushedBack(interactionLaws(c),d.mass,d.frictionMilli);}

// One tick: commands are grouped per object (ascending object id, then actor id); bodies update in ascending id.
// Events: PushStarted/PushStopped (free speed leaves/returns to zero), PushBlocked (rising edge, collider set),
// PushResisted (rising edge: force too weak, or pull on a non-pullable object), PushArrived (grid cell reached).
// The rules are in engine/fledge/pushing.fdg.
template<class Collision> std::optional<PushReport> stepPush(const InteractionConfig& c,const Pushables& defs,PushState& state,uint32_t tick,Real dt,
    std::span<const PushCommand> commands,const Collision& collision){
    std::optional<PushReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPhysMaxCommands)return out;
    PhysRoom room;const auto things=room.rows(),now=room.rows(),who=room.rows();
    {auto* w=fledge::rowEnd(things.words,6*defs.size());auto* n=fledge::rowEnd(things.numbers,5*defs.size());
    for(const auto& [id,d]:defs){w=std::ranges::copy(detail_push::words(id,d),w).out;n=std::ranges::copy(detail_push::numbers(d),n).out;}}
    {auto* w=fledge::rowEnd(now.words,6*state.bodies.size());auto* n=fledge::rowEnd(now.numbers,12*state.bodies.size());
    for(const auto& [id,b]:state.bodies){fledge::rowWrite(w,id,b.actor,b.moveStart,b.moving,b.blocked,b.resisted);physWriteAt(n,b.position,b.velocity,b.from,b.to);}}
    std::vector<const PushCommand*> order;order.reserve(commands.size());for(const auto& x:commands)order.push_back(&x);
    std::stable_sort(order.begin(),order.end(),[](const auto* a,const auto* b){return a->object!=b->object?a->object<b->object:a->actor<b->actor;});
    for(const auto* x:order){fledge::rowAdd(who.words,x->actor,x->object,x->pull);physPut(who.numbers,x->direction);who.numbers.push_back(x->force);}
    fledge::HandTold<Real> told{room.row(),room.places()};told.room(3*state.bodies.size());
    PhysWorld<Collision> world(collision);
    if(!fledge::stepPushed(interactionLaws(c),things,now,state.lastTick,tick,dt,who,world,told))return out;
    physEvents(out.emplace().events,told);const int64_t* w=now.words.data();const Real* n=now.numbers.data();
    for(auto& [id,b]:state.bodies){(void)id;b={physAt(n),physAt(n+3),physAt(n+6),physAt(n+9),w[1],uint32_t(w[2]),w[3]!=0,w[4]!=0,w[5]!=0};w+=6;n+=12;}
    state.lastTick=tick;state.initialized=true;return out;
}
}
