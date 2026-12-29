#pragma once
#include "engine/mechanics/Namespace.h"
// Experience pickups (match-progression package): xp orbs dropped by kills, landing delay (falling arc),
// lifetime, per-player pickup radius (the PickupRadius stat), one-shot magnets, optional homing attraction
// (bullet-heaven style; speed 0 = instant ground-plane pickup) and an orb budget that merges values instead of
// growing without bound. Collection totals feed grantXp(..., pickupBonus=true). The owner supplies collector
// positions each tick; the policy never moves units. Fixed math, ascending orb/player ids, ticks strictly increase.
#include "engine/core/Fixed.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/Perks.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr Real kPickupCoordLimit=Real::fromInt(100000);
inline constexpr std::size_t kPickupMaxOrbs=65536,kPickupMaxCollectors=64,kPickupMaxSpawns=65536;
inline constexpr int64_t kPickupMaxValue=1000000000000;

struct PickupConfig {
    Real collectRadius=Real::fromRatio(5,2); // used when a collector reports radius 0
    Real magnetRadius=30_fx,grabRadius=Real::fromRatio(1,2);
    Real attractSpeed{},attractAccel{},maxSpeed=2_fx; // per tick; attractSpeed 0 = collect on contact
    uint32_t lifetime=0,landing=0,maxOrbs=1024;         // lifetime 0 = forever
};
namespace pickupDetail {
inline auto numbers(const PickupConfig& c){return fledge::inPlace<const Real,6>(c.collectRadius);}
inline std::array<int64_t,3> rules(const PickupConfig& c){return {c.lifetime,c.landing,c.maxOrbs};}
}
inline std::string pickupConfigError(const PickupConfig& c){return fledge::pickupRulesWrong<Real>(pickupDetail::numbers(c),pickupDetail::rules(c));}
struct XpOrb {int64_t id=0,owner=0,value=0;Vec3 position{};uint32_t spawnedAt=0,readyAt=0;int64_t target=0;Real speed{};}; // owner 0 = anyone
struct PickupState {std::vector<XpOrb> orbs;int64_t nextId=1;uint32_t lastTick=0;bool initialized=false;};
struct XpCollector {int64_t player=0;Vec3 position{};Real radius{};bool magnet=false,active=true;};
struct OrbSpawn {int64_t owner=0,value=0;Vec3 position{};};
struct PickupInput {std::vector<OrbSpawn> spawns;std::vector<XpCollector> collectors;};
enum class PickupEventKind:uint8_t {Spawned,Merged,Evicted,Expired,Attracted,Released,Collected};
struct PickupEvent {PickupEventKind kind=PickupEventKind::Spawned;int64_t orb=0,player=0,value=0;};
struct PickupReport {std::vector<PickupEvent> events;std::vector<std::pair<int64_t,int64_t>> collected;}; // (player, xp) ascending

// pickups.fdg reads these where they lie.
static_assert(sizeof(XpOrb)==72&&sizeof(XpCollector)==48&&sizeof(OrbSpawn)==40&&offsetof(XpOrb,spawnedAt)==48&&offsetof(XpOrb,speed)==64&&offsetof(XpCollector,magnet)==40&&offsetof(XpCollector,active)==41);
inline bool valid(const PickupState& s){return s.orbs.size()<=kPickupMaxOrbs&&fledge::soundPickups<Real>(s.orbs.data(),s.orbs.size(),s.nextId);}
inline std::optional<PickupReport> stepPickups(const PickupConfig& c,PickupState& state,uint32_t tick,const PickupInput& in){
    if((state.initialized&&tick<=state.lastTick)||in.spawns.size()>kPickupMaxSpawns||in.collectors.size()>kPickupMaxCollectors)return std::nullopt;
    std::vector<XpOrb> orbs;orbs.reserve(state.orbs.size()+in.spawns.size());orbs=state.orbs;orbs.resize(state.orbs.size()+in.spawns.size());
    const auto told=fledge::stepOrbs<Real>(pickupDetail::numbers(c),pickupDetail::rules(c),{orbs.data(),state.orbs.size(),orbs.size(),in.spawns.data(),in.spawns.size(),in.collectors.data(),in.collectors.size()},state.nextId,tick);
    if(told.empty())return std::nullopt;
    orbs.resize(std::size_t(told[0]));state.orbs=std::move(orbs);state.nextId=told[1];state.lastTick=tick;state.initialized=true;
    PickupReport r;std::size_t i=3;
    for(auto n=told[2];n>0;--n,i+=2)r.collected.push_back({told[i],told[i+1]});
    r.events.reserve((told.size()-i)/4);for(;i<told.size();i+=4)r.events.push_back({PickupEventKind(told[i]),told[i+1],told[i+2],told[i+3]});
    return r;
}
}
