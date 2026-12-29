#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: kinematic doors. Hinged doors rotate the closed panel box around a vertical pivot
// (conservative AABB of the rotated panel), sliding doors translate it. Opening takes openTicks, closing
// closeTicks (exact integer progress). Each tick the next pose is tested against the owner's bodies; a
// blocked closing door reverses (autoReverse) or holds, a blocked opening door holds. Locks open with a
// matching key (and unlock), one-way doors open only from one side; scripted commands bypass both.
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
enum class DoorKind:uint8_t {Hinged,Sliding};
enum class DoorPhase:uint8_t {Closed,Opening,Open,Closing};
enum class DoorAction:uint8_t {Toggle,Open,Close,Lock,Unlock};
// panelMin/panelMax: closed panel box. Hinged: pivot (only x/z used) and openAngle in turns (sign = direction,
// positive rotates +Z toward +X). Sliding: slide = offset when fully open. oneWay: +1/-1 = the only side
// (along the panel's thinner horizontal axis, relative to the panel centre) that may open it; 0 = both.
// key: 0 = lock only by scripted commands. autoCloseTicks: 0 = stays open.
struct DoorDef {int64_t id=0;uint32_t collider=0;DoorKind kind=DoorKind::Hinged;Vec3 panelMin{},panelMax{},pivot{},slide{};Real openAngle=Real::fromRatio(1,4);
    uint32_t openTicks=30,closeTicks=30,autoCloseTicks=0;bool locked=false,autoReverse=true;int64_t key=0;int8_t oneWay=0;};
using DoorDefs=std::map<int64_t,DoorDef>;
namespace detail_doors {
inline std::array<int64_t,10> words(int64_t key,const DoorDef& d){return {key,d.collider,int64_t(d.kind),d.openTicks,d.closeTicks,d.autoCloseTicks,d.autoReverse,d.key,d.oneWay,key!=d.id};}
inline std::array<Real,13> numbers(const DoorDef& d){return {d.panelMin.x,d.panelMin.y,d.panelMin.z,d.panelMax.x,d.panelMax.y,d.panelMax.z,d.pivot.x,d.pivot.y,d.pivot.z,d.slide.x,d.slide.y,d.slide.z,d.openAngle};}
}
inline bool valid(const DoorDef& d){return fledge::soundDoor<Real>(detail_doors::words(d.id,d),detail_doors::numbers(d));}
inline bool valid(const DoorDefs& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

// openness: 0 (closed) .. openTicks*closeTicks (open); opening adds closeTicks per tick, closing removes openTicks.
struct DoorInstance {DoorPhase phase=DoorPhase::Closed;int64_t openness=0;uint32_t openedAt=0;int64_t actor=0;bool locked=false,blocked=false;};
struct DoorState {std::map<int64_t,DoorInstance> doors;uint32_t lastTick=0;bool initialized=false;};
struct DoorCommand {int64_t actor=0,door=0;DoorAction action=DoorAction::Toggle;std::vector<int64_t> keys;Vec3 position{};bool scripted=false;};
struct DoorStatus {int64_t door=0;DoorPhase phase=DoorPhase::Closed;int64_t opennessMilli=0;world::Bounds bounds{};bool locked=false,blocked=false;};
struct DoorReport {std::vector<DoorStatus> doors;std::vector<InteractionEvent> events;};

inline DoorInstance makeDoor(const DoorDef& d){DoorInstance x;x.locked=d.locked;return x;}
inline bool addDoor(DoorState& s,const DoorDef& d){return valid(d)&&s.doors.size()<kPhysMaxObjects&&s.doors.emplace(d.id,makeDoor(d)).second;}
// Panel bounds at a given openness: owner updates the door collider from this after each tick.
inline world::Bounds doorBoundsAt(const DoorDef& d,int64_t openness){const auto b=fledge::doorBox<Real>(detail_doors::words(d.id,d),detail_doors::numbers(d),openness);return {physAt(b.data()),physAt(b.data()+3)};}
inline world::Bounds doorBounds(const DoorDef& d,const DoorInstance& x){return doorBoundsAt(d,x.openness);}
// -1/0/+1: side of position along the closed panel's thinner horizontal axis.
inline int doorSide(const DoorDef& d,Vec3 position){return fledge::doorSideOf<Real>(detail_doors::numbers(d),std::array<Real,3>{position.x,position.y,position.z});}

// One tick: commands (ascending door, then actor; input order kept), then doors in ascending id.
// The rules are in engine/fledge/door_moves.fdg.
template<class Collision> std::optional<DoorReport> stepDoors(const InteractionConfig& c,const DoorDefs& defs,DoorState& state,uint32_t tick,
    std::span<const DoorCommand> commands,const Collision& collision){
    std::optional<DoorReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||commands.size()>kPhysMaxCommands)return out;
    PhysRoom room;const auto doors=room.rows(),orders=room.rows();auto &now=room.row(),&keys=room.row(),&shown=room.row();auto& boxes=room.places();
    {auto* w=fledge::rowEnd(doors.words,10*defs.size());auto* n=fledge::rowEnd(doors.numbers,13*defs.size());
    for(const auto& [id,d]:defs){w=std::ranges::copy(detail_doors::words(id,d),w).out;n=std::ranges::copy(detail_doors::numbers(d),n).out;}}
    {auto* w=fledge::rowEnd(now,7*state.doors.size());for(const auto& [id,x]:state.doors)fledge::rowWrite(w,id,int64_t(x.phase),x.openness,x.openedAt,x.actor,x.locked,x.blocked);}
    std::vector<const DoorCommand*> order;order.reserve(commands.size());for(const auto& x:commands)order.push_back(&x);
    std::stable_sort(order.begin(),order.end(),[](const auto* a,const auto* b){return a->door!=b->door?a->door<b->door:a->actor<b->actor;});
    for(const auto* x:order){const auto from=int64_t(keys.size());if(x->keys.size()>kPhysMaxKeys)return out;keys.insert(keys.end(),x->keys.begin(),x->keys.end());
        fledge::rowAdd(orders.words,x->actor,x->door,int64_t(x->action),x->scripted,from,int64_t(keys.size()));physPut(orders.numbers,x->position);}
    shown.resize(state.doors.size());boxes.resize(6*state.doors.size());fledge::HandTold<Real> told{room.row(),room.places()};told.room(2*(order.size()+state.doors.size()));
    PhysWorld<Collision,true> world(collision);
    if(!fledge::stepDoorRows(interactionLaws(c),doors,now,state.lastTick,tick,orders,keys,world,shown,boxes,told))return out;
    auto& r=out.emplace();physEvents(r.events,told);r.doors.reserve(state.doors.size());const int64_t *w=now.data(),*open=shown.data();const Real* b=boxes.data();
    for(auto& [id,x]:state.doors){x={DoorPhase(w[1]),w[2],uint32_t(w[3]),w[4],w[5]!=0,w[6]!=0};r.doors.push_back({id,x.phase,*open,{physAt(b),physAt(b+3)},x.locked,x.blocked});w+=7;++open;b+=6;}
    state.lastTick=tick;state.initialized=true;return out;
}
}
