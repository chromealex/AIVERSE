#pragma once
#include "engine/mechanics/Namespace.h"
// physical-interactions: pick up / carry / throw. Held objects follow a hold point in front of the carrier
// with a swept move (blocked -> dropped), carriers get a mass speed penalty, throws convert a charged impulse
// into a ballistic flight integrated by stepFlight; previewThrow uses the same integrator, so preview points
// equal the simulated positions tick by tick. Landing is a swept test against the owner's collision.
#include "InteractionConfig.h"
namespace nemi::lib::mechanics {
struct CarryableDef {int64_t id=0;uint32_t collider=0;Real mass=5_fx;Vec3 half{Real::fromRatio(1,4),Real::fromRatio(1,4),Real::fromRatio(1,4)};bool throwable=true;};
using Carryables=std::map<int64_t,CarryableDef>;
namespace detail_carry {
inline std::array<int64_t,4> words(int64_t key,const CarryableDef& d){return {key,d.collider,d.throwable,key!=d.id};}
inline std::array<Real,4> numbers(const CarryableDef& d){return {d.mass,d.half.x,d.half.y,d.half.z};}
inline fledge::HandRows<Real> rows(PhysRoom& room,const Carryables& defs){
    auto r=room.rows();auto* w=fledge::rowEnd(r.words,4*defs.size());auto* n=fledge::rowEnd(r.numbers,4*defs.size());
    for(const auto& [id,d]:defs){w=std::ranges::copy(words(id,d),w).out;n=std::ranges::copy(numbers(d),n).out;}
    return r;
}
}
inline bool valid(const CarryableDef& d){return fledge::soundCarried<Real>(detail_carry::words(d.id,d),detail_carry::numbers(d));}
inline bool valid(const Carryables& defs){if(defs.size()>kPhysMaxObjects)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}

struct HeldObject {int64_t object=0;Vec3 position{};uint32_t since=0,chargeStart=0;bool charging=false;};
struct FlightState {int64_t thrower=0;uint32_t throwerCollider=0;Vec3 position{},velocity{};uint32_t age=0;};
// held: by carrier id; flights: by object id. An object is in at most one of them.
struct CarryState {std::map<int64_t,HeldObject> held;std::map<int64_t,FlightState> flights;uint32_t lastTick=0;bool initialized=false;};

// Per-tick carrier report from the owner. charge is a held level: rising starts charging a throw, falling throws.
struct CarrierInput {int64_t carrier=0;uint32_t collider=0;Vec3 position{},velocity{};Real yaw{},pitch{};int64_t pickUp=0;bool drop=false,charge=false;};
struct CarryObjectPose {int64_t id=0;Vec3 position{};}; // current pose of a free (not held, not flying) object
struct CarryInput {std::vector<CarrierInput> carriers;std::vector<CarryObjectPose> objects;};
struct CarrierStatus {int64_t carrier=0,object=0;Vec3 position{},holdPoint{};int64_t speedMilli=1000,chargeMilli=0;};
struct CarryReport {std::vector<CarrierStatus> carriers;std::vector<InteractionEvent> events;};

inline Vec3 carryHoldPoint(const InteractionConfig& c,const CarrierInput& carrier){
    std::array<Real,5> n{carrier.position.x,carrier.position.y,carrier.position.z,carrier.yaw,carrier.pitch};fledge::holdPlace<Real>(interactionLaws(c),n);return physAt(n.data());
}
inline int64_t carrySpeedMilli(const InteractionConfig& c,const CarryableDef& d){return fledge::carrySpeed(interactionLaws(c),d.mass);}
inline int64_t carryChargeMilli(const InteractionConfig& c,const HeldObject& h,uint32_t tick){return fledge::carryCharge(interactionLaws(c).counts,h.charging,h.chargeStart,tick);}
inline Real throwImpulse(const InteractionConfig& c,int64_t chargeMilli){return fledge::throwForce(interactionLaws(c),chargeMilli);}
inline Vec3 throwVelocity(const InteractionConfig& c,const CarryableDef& d,const CarrierInput& carrier,int64_t chargeMilli){
    std::array<Real,6> n{carrier.velocity.x,carrier.velocity.y,carrier.velocity.z,carrier.yaw,carrier.pitch,d.mass};fledge::throwSpeed<Real>(interactionLaws(c),n,chargeMilli);return physAt(n.data());
}

// Arc preview: points[k] is the object position after k+1 flight ticks, exactly as stepCarry will move it.
struct ThrowPreview {std::vector<Vec3> points;bool landed=false;InteractionHit landing{};Vec3 landingPosition{};uint32_t ticks=0;};
template<class Collision> ThrowPreview previewThrow(const InteractionConfig& c,const CarryableDef& d,Vec3 start,Vec3 velocity,uint32_t throwerCollider,
    const Collision& collision,Real dt,uint32_t maxPoints=240){
    ThrowPreview out;PhysWorld<Collision> world(collision);PhysRoom room;auto& places=room.places();places.resize(3*std::size_t(std::min(maxPoints,c.maxFlightTicks)));
    std::array<int64_t,4> flight{d.id,0,throwerCollider,0};std::array<Real,6> flies{start.x,start.y,start.z,velocity.x,velocity.y,velocity.z};std::array<int64_t,2> told{};
    const auto many=fledge::foreseeThrow<Real>(interactionLaws(c),detail_carry::words(d.id,d),detail_carry::numbers(d),flight,flies,world,dt,places,told);
    out.points.reserve(many);for(std::size_t i=0;i<many;++i)out.points.push_back(physAt(places.data()+3*i));
    out.ticks=uint32_t(many);
    if(told[0]){out.landed=true;out.landing={true,uint32_t(told[1]),world.ask[9],{world.ask[10],world.ask[11],world.ask[12]}};out.landingPosition=out.points.back();}
    return out;
}

// The owner destroyed or teleported an object: forget it in hands and in flight.
inline void releaseCarried(CarryState& s,int64_t object){
    s.flights.erase(object);for(auto it=s.held.begin();it!=s.held.end();)if(it->second.object==object)it=s.held.erase(it);else ++it;
}

// One authoritative tick. Order: flights (ascending object id), then carriers (ascending id): drop, throw on
// charge release, pickup, hold update. Carriers absent from the input are frozen. Invalid config/defs/state/input
// or a repeated/backwards tick return nullopt and leave the state untouched.
// The rules are in engine/fledge/carrying.fdg.
template<class Collision> std::optional<CarryReport> stepCarry(const InteractionConfig& c,const Carryables& defs,CarryState& state,uint32_t tick,Real dt,
    const CarryInput& input,const Collision& collision){
    std::optional<CarryReport> out;
    if(!physTickOk(state.initialized,state.lastTick,tick)||input.carriers.size()>kPhysMaxCommands||input.objects.size()>kPhysMaxObjects)return out;
    PhysRoom room;const auto things=detail_carry::rows(room,defs),held=room.rows(),flying=room.rows(),who=room.rows(),free=room.rows(),does=room.rows();
    std::array<int32_t,2> many{int32_t(state.held.size()),int32_t(state.flights.size())};const std::size_t hands=input.carriers.size();
    auto* w=fledge::rowEnd(held.words,5*(state.held.size()+hands));auto* n=fledge::rowEnd(held.numbers,3*(state.held.size()+hands));
    for(const auto& [carrier,h]:state.held){fledge::rowWrite(w,carrier,h.object,h.since,h.chargeStart,h.charging);physWriteAt(n,h.position);}
    w=fledge::rowEnd(flying.words,4*(state.flights.size()+hands));n=fledge::rowEnd(flying.numbers,6*(state.flights.size()+hands));
    for(const auto& [object,f]:state.flights){fledge::rowWrite(w,object,f.thrower,f.throwerCollider,f.age);physWriteAt(n,f.position,f.velocity);}
    std::vector<const CarrierInput*> order;order.reserve(hands);for(const auto& x:input.carriers)order.push_back(&x);
    std::sort(order.begin(),order.end(),[](const auto* a,const auto* b){return a->carrier<b->carrier;});
    w=fledge::rowEnd(who.words,5*hands);n=fledge::rowEnd(who.numbers,8*hands);
    for(const auto* x:order){fledge::rowWrite(w,x->carrier,x->collider,x->pickUp,x->drop,x->charge);physWriteAt(n,x->position,x->velocity);fledge::rowWrite(n,x->yaw,x->pitch);}
    std::vector<const CarryObjectPose*> lies;lies.reserve(input.objects.size());for(const auto& o:input.objects)lies.push_back(&o);
    std::sort(lies.begin(),lies.end(),[](const auto* a,const auto* b){return a->id<b->id;});
    w=fledge::rowEnd(free.words,lies.size());n=fledge::rowEnd(free.numbers,3*lies.size());for(const auto* o:lies){fledge::rowWrite(w,o->id);physWriteAt(n,o->position);}
    does.words.resize(3*hands);does.numbers.resize(6*hands);
    fledge::HandTold<Real> told{room.row(),room.places()};told.room(state.flights.size()+2*hands);
    PhysWorld<Collision> world(collision);
    if(!fledge::stepCarried(interactionLaws(c),things,held,flying,many,state.lastTick,tick,dt,who,free,world,does,told))return out;
    auto& r=out.emplace();physEvents(r.events,told);r.carriers.reserve(hands);
    for(std::size_t i=0;i<hands;++i){const int64_t* w=does.words.data()+3*i;const Real* n=does.numbers.data()+6*i;r.carriers.push_back({order[i]->carrier,w[0],physAt(n),physAt(n+3),w[1],w[2]});}
    const auto holds=[&](std::size_t i){const int64_t* w=held.words.data()+5*i;return HeldObject{w[1],physAt(held.numbers.data()+3*i),uint32_t(w[2]),uint32_t(w[3]),w[4]!=0};};
    const auto flies=[&](std::size_t i){const int64_t* w=flying.words.data()+4*i;const Real* n=flying.numbers.data()+6*i;return FlightState{w[1],uint32_t(w[2]),physAt(n),physAt(n+3),uint32_t(w[3])};};
    std::size_t i=0;
    for(auto it=state.held.begin();it!=state.held.end();++i){if(held.words[5*i+1]){it->second=holds(i);++it;}else it=state.held.erase(it);}
    for(;i<std::size_t(many[0]);++i)if(held.words[5*i+1])state.held.emplace(held.words[5*i],holds(i));
    i=0;
    for(auto it=state.flights.begin();it!=state.flights.end();++i){if(flying.words[4*i+3]>=0){it->second=flies(i);++it;}else it=state.flights.erase(it);}
    for(;i<std::size_t(many[1]);++i)state.flights.emplace(flying.words[4*i],flies(i));
    state.lastTick=tick;state.initialized=true;return out;
}
}
