#pragma once
#include "engine/mechanics/Namespace.h"
// Cinematic time-scale domains (authoritative). A domain (world, player, ui, cinematic or a custom id) advances
// in whole domain steps per authoritative tick at an exact integer ratio: every scale is held in 1/720720 step
// units and a per-domain integer accumulator carries the remainder, so 1/2 speed advances exactly one step every
// second tick forever (no float drift). Requests stack per domain in (priority, id) order: Override replaces the
// running value, Multiply scales it; a child domain is multiplied by its parent. Durations are authoritative ticks
// (never domain steps), so a hit-stop (scale 0) always ends. Presentation reads DomainTick, it never writes here.
#include "engine/mechanics/fledge/Cinema.h"
#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <vector>
namespace nemi::lib::mechanics {
inline constexpr int64_t kTimeUnit=720720;   // lcm(1..16): any ratio whose denominator divides this is exact
inline constexpr int64_t kTimeMaxScale=16;   // at most 16 domain steps per tick
inline constexpr int64_t kDomainWorld=1,kDomainPlayer=2,kDomainUi=3,kDomainCinematic=4;
inline constexpr std::size_t kTimeMaxDomains=32,kTimeMaxRequests=256;
inline constexpr uint32_t kTimeMaxDuration=10000000;
inline constexpr int32_t kTimeMaxPriority=1000000;

enum class TimeBlend:uint8_t {Override,Multiply};
struct TimeRatio {int64_t num=1,den=1;};
// Scale in 1/kTimeUnit step units; nullopt unless 0 <= num/den <= 16 and den divides kTimeUnit.
inline std::optional<int64_t> timeUnits(TimeRatio r){
    const auto units=fledge::clockPace(r.num,r.den);
    if(units<0)return {};
    return units;
}
struct TimeDomainDef {int64_t id=0,parent=0;TimeRatio base{};std::string name;}; // parent 0 = root; parent < id
struct TimeConfig {std::map<int64_t,TimeDomainDef> domains;};
inline TimeConfig defaultTimeConfig(){
    TimeConfig c;c.domains[kDomainWorld]={kDomainWorld,0,{1,1},"world"};c.domains[kDomainPlayer]={kDomainPlayer,kDomainWorld,{1,1},"player"};
    c.domains[kDomainUi]={kDomainUi,0,{1,1},"ui"};c.domains[kDomainCinematic]={kDomainCinematic,0,{1,1},"cinematic"};return c;
}
namespace detail_time {
inline void domainRows(const TimeConfig& c,fledge::LifeRow& out){for(const auto& [id,d]:c.domains)fledge::rowAdd(out,id,d.id,d.parent,d.base.num,d.base.den,d.name.size());}
}
inline std::string timeConfigError(const TimeConfig& c){
    fledge::LifeRoom room;auto& rows=room.row();detail_time::domainRows(c,rows);
    return fledge::clocksFault(rows);
}
inline bool valid(const TimeConfig& c){return timeConfigError(c).empty();}

// tag: owner correlation (e.g. the scene id) so a group can be cancelled together. duration 0 = until cancelled.
struct TimeRequest {int64_t tag=0,domain=0;TimeRatio scale{};int32_t priority=0;uint32_t duration=0;TimeBlend blend=TimeBlend::Override;};
struct ActiveTimeRequest {int64_t id=0;TimeRequest request;uint32_t start=0;};
struct DomainClock {int64_t accumulator=0,units=kTimeUnit;uint64_t local=0;}; // units: effective scale of the last tick
struct TimeState {std::map<int64_t,DomainClock> clocks;std::vector<ActiveTimeRequest> requests;int64_t nextRequest=1;uint32_t lastTick=0;bool initialized=false;};
struct TimeInput {std::vector<TimeRequest> add;std::vector<int64_t> cancel,cancelTags;};
enum class TimeEventKind:uint8_t {Started,Expired,Cancelled,Rejected};
struct TimeEvent {TimeEventKind kind=TimeEventKind::Started;int64_t request=0,tag=0,domain=0;};
struct DomainTick {int64_t domain=0;uint64_t steps=0;int64_t units=0;uint64_t local=0;};
struct TimeReport {std::vector<DomainTick> domains;std::vector<TimeEvent> events;};
namespace detail_time {
static_assert(sizeof(TimeRequest)==48&&sizeof(ActiveTimeRequest)==64&&sizeof(TimeEvent)==32&&sizeof(DomainTick)==32); // read and written where they lie
template<class T> std::span<int64_t> words(std::vector<T>& v){return {reinterpret_cast<int64_t*>(v.data()),v.size()*(sizeof(T)/8)};}
template<class T> std::span<const int64_t> words(const std::vector<T>& v){return {reinterpret_cast<const int64_t*>(v.data()),v.size()*(sizeof(T)/8)};}
inline void clockRows(const TimeState& s,fledge::LifeRow& out){for(const auto& [id,k]:s.clocks)fledge::rowAdd(out,id,k.accumulator,k.units,k.local);}
}

inline TimeRequest hitStop(int64_t domain,uint32_t ticks,int32_t priority=1000){return {0,domain,{0,1},priority,ticks,TimeBlend::Override};}
inline TimeRequest slowMotion(int64_t domain,TimeRatio scale,uint32_t ticks,int32_t priority=500){return {0,domain,scale,priority,ticks,TimeBlend::Override};}

inline bool validRequest(const TimeConfig& c,const TimeRequest& r){
    fledge::LifeRoom room;auto& rows=room.row();detail_time::domainRows(c,rows);
    return fledge::soundClockAsk(rows,std::span<const int64_t,6>(reinterpret_cast<const int64_t*>(&r),6));
}
inline bool valid(const TimeState& s){
    fledge::LifeRoom room;auto& clocks=room.row();detail_time::clockRows(s,clocks);
    return fledge::soundClocks(clocks,detail_time::words(s.requests),s.nextRequest,s.lastTick,s.initialized);
}
inline bool compatible(const TimeConfig& c,const TimeState& s){
    fledge::LifeRoom room;auto& rows=room.row();auto& clocks=room.row();detail_time::domainRows(c,rows);detail_time::clockRows(s,clocks);
    return fledge::clocksFit(rows,clocks,detail_time::words(s.requests),s.nextRequest,s.lastTick,s.initialized);
}
// Advance every domain once per authoritative tick (strictly increasing; gaps are integrated exactly, with
// expiries inside the gap honoured). Order at `tick`: cancel ids, cancel tags, expire, add (ids assigned in input
// order, active from this tick for `duration` ticks), evaluate, accumulate. Invalid config/state/request or a
// repeated/backwards tick returns nullopt and leaves the state untouched.
inline std::optional<TimeReport> stepTime(const TimeConfig& c,TimeState& state,uint32_t tick,const TimeInput& in){
    const std::size_t had=state.requests.size();
    if((!state.initialized&&!state.clocks.empty())||in.add.size()>kTimeMaxRequests||had>kTimeMaxRequests)return {};
    fledge::LifeRoom room;auto& rows=room.row();auto& clocks=room.row();
    detail_time::domainRows(c,rows);
    if(state.initialized)detail_time::clockRows(state,clocks);else for(const auto& [id,d]:c.domains){(void)d;fledge::rowAdd(clocks,id,0,0,0);}
    TimeReport report;report.domains.resize(c.domains.size());report.events.resize(had+in.add.size());state.requests.resize(had+in.add.size());
    std::array<int64_t,3> told;
    if(!fledge::stepClocks({rows,clocks,detail_time::words(state.requests),int32_t(had),state.nextRequest,state.lastTick,state.initialized,tick,detail_time::words(in.add),
        in.cancel,in.cancelTags,detail_time::words(report.events),detail_time::words(report.domains)},told)){state.requests.resize(had);return {};}
    state.requests.resize(std::size_t(told[0]));report.events.resize(std::size_t(told[1]));state.nextRequest=told[2];state.lastTick=tick;state.initialized=true;
    for(const auto* k=clocks.data(),*end=k+clocks.size();k!=end;k+=4)state.clocks[k[0]]={k[1],k[2],uint64_t(k[3])};
    return report;
}
inline uint64_t domainSteps(const TimeReport& r,int64_t domain){for(const auto& d:r.domains)if(d.domain==domain)return d.steps;return 0;}
inline int64_t domainUnits(const TimeState& s,int64_t domain){auto it=s.clocks.find(domain);return it==s.clocks.end()?kTimeUnit:it->second.units;}
}
