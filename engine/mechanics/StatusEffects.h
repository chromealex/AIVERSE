#pragma once
#include "engine/mechanics/Namespace.h"
// Custom status owner for native/host actors (boss-encounters): slow, root, stun and burn instances with
// Independent / Refresh / Reject stacking, immunity by kind or id, periodic damage on exact ticks and view
// events (one per instance, Ground or ModelTop anchor) for status visuals. Inside GameCore games the engine's
// statuses stay authoritative: use gameStatusRules to express the same definition as a rules.json status instead.
#include "engine/core/Fixed.h"
#include "engine/fledge/Encounters.h"
#include "engine/fledge/Perks.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr std::size_t kStatusMaxInstances=256;
enum class StatusKind:uint8_t {Slow,Root,Stun,Burn};
enum class StatusStacking:uint8_t {Independent,Refresh,Reject};
enum class StatusAnchor:uint8_t {Ground,ModelTop};
// speedMilli: movement multiplier while a Slow is active (lowest wins). Burn deals damagePerTick every tickInterval
// ticks, the first one tickInterval after application, the last one on the expiry tick: ceil(duration / interval) hits.
struct StatusEffectDef {int64_t id=0;StatusKind kind=StatusKind::Slow;uint32_t duration=60,tickInterval=10,maxStacks=1;int64_t speedMilli=500,damagePerTick=0;
    StatusStacking stacking=StatusStacking::Refresh;StatusAnchor anchor=StatusAnchor::Ground;};
using StatusSet=std::map<int64_t,StatusEffectDef>;
inline uint32_t statusKindBit(StatusKind k){return 1u<<uint8_t(k);}
namespace statusDetail {
inline void add(std::vector<int64_t>& to,const StatusEffectDef& d){
    fledge::put(to,d.id,int64_t(d.kind),d.duration,d.tickInterval,d.maxStacks,d.speedMilli,d.damagePerTick,int64_t(d.stacking),int64_t(d.anchor));
}
}
inline bool valid(const StatusEffectDef& d){fledge::PerkRoom room;auto& def=room.row();statusDetail::add(def,d);return fledge::soundStatus(def);}
inline bool valid(const StatusSet& defs){if(defs.size()>4096)return false;for(const auto& [id,d]:defs)if(id!=d.id||!valid(d))return false;return true;}
struct StatusInstance {uint64_t serial=0;int64_t def=0,source=0;uint32_t applied=0,expires=0,nextTick=0;};
// Fledge works on these in place.
static_assert(sizeof(StatusInstance)==40&&offsetof(StatusInstance,source)==16&&offsetof(StatusInstance,applied)==24&&offsetof(StatusInstance,nextTick)==32);
struct StatusActorState {std::vector<StatusInstance> active;uint32_t immuneKinds=0;std::vector<int64_t> immuneDefs;uint64_t nextSerial=1;uint32_t lastTick=0;bool initialized=false;};
enum class StatusApply:uint8_t {Applied,Refreshed,Rejected,Immune,Invalid};
enum class StatusViewKind:uint8_t {Started,Refreshed,Ended};
struct StatusViewEvent {StatusViewKind kind=StatusViewKind::Started;uint64_t serial=0;int64_t def=0;StatusKind status=StatusKind::Slow;StatusAnchor anchor=StatusAnchor::Ground;uint32_t expires=0;};
struct StatusApplyResult {StatusApply result=StatusApply::Invalid;uint64_t serial=0;std::optional<StatusViewEvent> view;};
struct StatusDamage {uint64_t serial=0;int64_t def=0,source=0,amount=0;};
// Aggregate for this tick: movement multiplier (0 when stunned or rooted), whether the actor may attack/cast.
struct StatusTick {int64_t speedMilli=1000;bool stunned=false,rooted=false;std::vector<StatusDamage> damage;std::vector<StatusViewEvent> events;};
inline bool statusImmune(const StatusActorState& s,const StatusEffectDef& d){return (s.immuneKinds&statusKindBit(d.kind))||std::binary_search(s.immuneDefs.begin(),s.immuneDefs.end(),d.id);}
// Immunity (e.g. bosses ignore stun but burn): kinds as a statusKindBit mask, ids sorted unique.
inline bool setStatusImmunity(StatusActorState& s,uint32_t kinds,std::vector<int64_t> ids){
    if(kinds>>4)return false;
    std::sort(ids.begin(),ids.end());
    if(std::adjacent_find(ids.begin(),ids.end())!=ids.end()||(!ids.empty()&&ids.front()<=0))return false;
    s.immuneKinds=kinds;s.immuneDefs=std::move(ids);return true;
}
// Apply on the strike tick (before or after stepStatuses of the same tick; the first effect lands one interval later).
inline StatusApplyResult applyStatus(const StatusSet& defs,StatusActorState& s,uint32_t tick,int64_t def,int64_t source){
    StatusApplyResult r;auto it=defs.find(def);if(it==defs.end())return r;
    const auto& d=it->second;const auto held=s.active.size();fledge::PerkRoom room;auto& row=room.row();statusDetail::add(row,d);
    s.active.emplace_back(); // room for a new one
    const auto told=fledge::applyStatus(row,fledge::memoryOf(s.active),int32_t(held),statusImmune(s,d),source,s.nextSerial,s.initialized?s.lastTick:0,tick);
    r.result=StatusApply(told%8);if(r.result!=StatusApply::Applied)s.active.pop_back();
    if(r.result==StatusApply::Applied||r.result==StatusApply::Refreshed){
        if(r.result==StatusApply::Applied)++s.nextSerial;
        const auto& x=s.active[std::size_t(told/8)];r.serial=x.serial;
        r.view=StatusViewEvent{r.result==StatusApply::Applied?StatusViewKind::Started:StatusViewKind::Refreshed,x.serial,d.id,d.kind,d.anchor,x.expires};
    }
    return r;
}
// Removes every instance (death, cleanse). Ended view events in serial order.
inline std::vector<StatusViewEvent> clearStatuses(const StatusSet& defs,StatusActorState& s){
    std::vector<StatusViewEvent> out;for(const auto& x:s.active){auto it=defs.find(x.def);if(it!=defs.end())out.push_back({StatusViewKind::Ended,x.serial,x.def,it->second.kind,it->second.anchor,x.expires});}
    s.active.clear();return out;
}
// Once per tick: periodic damage (instances in serial order, catching up skipped ticks), then expiry, then aggregates.
inline std::optional<StatusTick> stepStatuses(const StatusSet& defs,StatusActorState& state,uint32_t tick){
    if(defs.size()>4096||(state.initialized&&tick<=state.lastTick))return std::nullopt;
    fledge::PerkRoom room;auto &book=room.row(),&told=room.row();
    for(const auto& [id,d]:defs){if(id!=d.id)return std::nullopt;statusDetail::add(book,d);}
    fledge::stepStatuses(book,fledge::memoryOf(state.active),tick,told);if(told.empty())return std::nullopt;
    state.initialized=true;state.lastTick=tick;state.active.resize(std::size_t(told[0]));
    std::optional<StatusTick> result(std::in_place);auto& out=*result;out.speedMilli=told[1];out.stunned=told[2]&1;out.rooted=told[2]&2;
    const auto harms=4+3*std::size_t(told[3]);out.damage.reserve(std::size_t(told[3]));out.events.reserve((told.size()-harms)/3);
    for(std::size_t i=4;i<told.size();i+=3){
        const auto* d=&book[std::size_t(told[i])];
        if(i<harms)out.damage.push_back({uint64_t(told[i+1]),d[0],told[i+2],d[6]});
        else out.events.push_back({StatusViewKind::Ended,uint64_t(told[i+1]),d[0],StatusKind(d[1]),StatusAnchor(d[8]),uint32_t(told[i+2])});
    }
    return result;
}
// The same definition for games running on the GameCore simulation (engine/game): `status` is a rules.json statuses entry (slow ->
// speed mod, root/stun -> flags, burn -> tick damage; independent or refresh stacking; Reject has no engine
// equivalent and maps to refresh with one stack) and `duration` the seconds for the applying status effect.
struct GameStatusRules {std::string status,duration;};
inline GameStatusRules gameStatusRules(const StatusEffectDef& d,uint32_t ticksPerSecond){
    if(!valid(d)||ticksPerSecond==0)return {};
    auto seconds=[&](uint32_t t){return Real::fromRatio(t,ticksPerSecond).toString();};
    fledge::PerkRoom room;auto& row=room.row();statusDetail::add(row,d);
    return {fledge::gameStatus(row,Real::fromRatio(d.speedMilli,1000).toString(),seconds(d.tickInterval)),seconds(d.duration)};
}
}
