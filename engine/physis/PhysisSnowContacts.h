#pragma once
// Shared ECS pressure sample and sparse, persistent local snow imprints.
// No game, movement, renderer, or physics-scene dependency. Host supplies
// real contact normal loads and sampled covered areas at a completed tick.
#include "PhysisSnowContactKernel.h"
#include "../core/Archive.h"
#include <algorithm>
#include <array>
#include <map>
#include <optional>
#include <set>
#include <tuple>
#include <vector>

namespace nemi::physis {
enum class SnowContactTopology : uint8_t { Plane,Planet };
struct SnowContactSite {
    Entity column=kNullEntity;
    uint16_t u=0,v=0;
    bool operator==(const SnowContactSite&)const=default;
    bool operator<(const SnowContactSite& b)const noexcept{
        return std::tuple{column.packed(),v,u}<std::tuple{b.column.packed(),b.v,b.u};
    }
};
struct SnowLoadContact {
    SnowContactSite site{};
    uint64_t completedTick=0,normalLoadMilliN=0,coveredAreaCm2=0;
    bool active=false;
};
struct SnowContactTrack {
    SnowContactSite site{};
    SnowContactIndent indent{};
    bool operator==(const SnowContactTrack&)const=default;
};
struct SnowContactRemainder {
    Entity column=kNullEntity;
    uint64_t volume=0; // plane only: depth rounding remainder < parent area
};
struct SnowContactState {
    SnowContactConfig config{};
    SnowContactTopology topology=SnowContactTopology::Plane;
    uint64_t lastTick=0;
    std::vector<SnowContactTrack> tracks;
    std::vector<SnowContactRemainder> remainders;
};
inline bool validSnowContactSite(SnowContactSite site,const SnowContactConfig& c)noexcept{
    return site.column.valid()&&site.u<c.subdivisions&&site.v<c.subdivisions;
}
inline bool validSnowLoadContact(const SnowLoadContact& c,const SnowContactConfig& cfg)noexcept{
    return !c.active||(validSnowContactSite(c.site,cfg)&&c.coveredAreaCm2>0&&
        c.coveredAreaCm2<=snowMaxAreaCm2&&c.normalLoadMilliN<=snowContactMaxForceMilliN);
}
// The lists of snow_tracks.fdg: a site is its column and v*65536+u.
static_assert(sizeof(SnowContactTrack)==5*sizeof(uint32_t)&&sizeof(SnowContactRemainder)==2*sizeof(uint64_t));
inline std::span<const uint32_t> snowTrackWords(const std::vector<SnowContactTrack>& t)noexcept{
    return {reinterpret_cast<const uint32_t*>(t.data()),t.size()*5};
}
inline std::span<const uint64_t> snowRemainderWords(const std::vector<SnowContactRemainder>& r)noexcept{
    return {reinterpret_cast<const uint64_t*>(r.data()),r.size()*2};
}
inline uint32_t snowPlaceWord(SnowContactSite s)noexcept{return uint32_t(s.v)<<16|s.u;}
inline bool validSnowContactState(const SnowContactState& s)noexcept{
    return (s.topology==SnowContactTopology::Plane||s.topology==SnowContactTopology::Planet)&&
        fledge::soundTracks(snowTrackWords(s.tracks),snowRemainderWords(s.remainders),
                            s.topology==SnowContactTopology::Planet,snowContactRules(s.config));
}
inline void io(Archive& a,SnowContactConfig& c){
    a(c.subdivisions,c.yieldPa,c.fullPa,c.indentationMmPerSecond,c.maxIndentationMm,c.fillPermille,c.tickRate);
}
inline void io(Archive& a,SnowContactSite& c){a(c.column,c.u,c.v);}
inline void io(Archive& a,SnowLoadContact& c){
    a(c.site,c.completedTick,c.normalLoadMilliN,c.coveredAreaCm2,c.active);
}
inline void io(Archive& a,SnowContactTrack& c){a(c.site,c.indent.depthRaw,c.indent.rateCarry);}
inline void io(Archive& a,SnowContactRemainder& c){a(c.column,c.volume);}
inline void io(Archive& a,SnowContactState& s){
    a(s.config,s.topology,s.lastTick);
    const auto tracks=a.count(s.tracks.size(),20);
    if(!a.ok()||tracks>snowContactMaxTracks){a.fail();return;}
    if(!a.writing())s.tracks.resize(tracks);
    for(auto& t:s.tracks)a(t);
    const auto remainders=a.count(s.remainders.size(),16);
    if(!a.ok()||remainders>snowContactMaxColumns){a.fail();return;}
    if(!a.writing())s.remainders.resize(remainders);
    for(auto& r:s.remainders)a(r);
    if(!validSnowContactState(s))a.fail();
}

struct SnowContactColumnInput {
    SnowContactBulk bulk{};
    uint32_t freshDepthRaw=0; // actual accepted fresh snowfall, not intensity
    bool active=true;
};
struct SnowContactColumnChange {
    Entity column=kNullEntity;
    uint64_t area=0,bulk=0,originalBulk=0;
};
struct SnowContactPlan {
    SnowContactState next;
    std::vector<SnowContactColumnChange> columns;
    uint32_t compactedBins=0;
};
// Reader(Entity,SnowContactColumnInput&) resolves the existing authoritative
// column and current tick. No mutation during planning. Stale input samples
// are ignored; future samples and invalid current sites reject the batch.
// Dead old tracks are retired; a current contact to a dead column rejects.
// Inactive planar cells retain their old track and do not accept new load.
template<class Reader>
inline std::optional<SnowContactPlan> planSnowContactTick(
        const World& world,uint64_t tick,SnowContactTopology topology,Reader&& reader){
    const auto* old=world.resourceConst<SnowContactState>();
    if(!old||!validSnowContactState(*old)||old->topology!=topology||
       old->lastTick==UINT64_MAX||tick!=old->lastTick+1||
       world.countExisting<SnowLoadContact>()>snowContactMaxSamples)return {};
    const auto& cfg=old->config;
    SnowContactPlan out;out.next.config=cfg;out.next.topology=topology;out.next.lastTick=tick;
    std::vector<uint64_t> named; // columns that have something to do
    const auto name=[&](Entity e){
        if(world.alive(e)&&(named.empty()||named.back()!=e.packed()))named.push_back(e.packed());
    };
    for(const auto& t:old->tracks)name(t.site.column);
    for(const auto& r:old->remainders)name(r.column);
    std::vector<std::array<uint64_t,4>> loads;
    bool valid=true;
    world.eachExistingConst<SnowLoadContact>([&](Entity e,const SnowLoadContact& c){
        if(!valid||!world.alive(e)||!c.active||c.completedTick<tick)return;
        if(c.completedTick!=tick||!validSnowLoadContact(c,cfg)||!world.alive(c.site.column)){valid=false;return;}
        name(c.site.column);
        loads.push_back({c.site.column.packed(),snowPlaceWord(c.site),c.normalLoadMilliN,c.coveredAreaCm2});
    });
    if(!valid)return {};
    std::sort(loads.begin(),loads.end());
    std::sort(named.begin(),named.end());
    named.erase(std::unique(named.begin(),named.end()),named.end());
    if(named.size()>snowContactMaxColumns)return {};
    std::vector<std::array<uint64_t,6>> columns;
    columns.reserve(named.size());
    for(const auto packed:named){
        SnowContactColumnInput v;
        if(!reader(Entity::fromPacked(packed),v))return {};
        columns.push_back({packed,v.bulk.area,v.bulk.bulk,v.bulk.minimum,v.freshDepthRaw,v.active});
    }
    const auto original=columns;
    out.next.tracks.resize(old->tracks.size()+loads.size());
    out.next.remainders.resize(columns.size());
    const auto flat=[](auto& list){return std::span(list.empty()?nullptr:list.front().data(),list.size()*std::tuple_size_v<std::remove_reference_t<decltype(list.front())>>);};
    fledge::TracksTick work{snowTrackWords(old->tracks),snowRemainderWords(old->remainders),flat(columns),flat(loads),
        {reinterpret_cast<uint32_t*>(out.next.tracks.data()),out.next.tracks.size()*5},
        {reinterpret_cast<uint64_t*>(out.next.remainders.data()),columns.size()*2},{}};
    if(!fledge::tickTracks(work,topology==SnowContactTopology::Planet,snowContactRules(cfg)))return {};
    out.next.tracks.resize(size_t(work.counts[0]));
    out.next.remainders.resize(size_t(work.counts[1]));
    out.compactedBins=uint32_t(work.counts[2]);
    for(size_t i=0;i<columns.size();++i)
        if(columns[i][5]&&columns[i][2]!=original[i][2])
            out.columns.push_back({Entity::fromPacked(columns[i][0]),columns[i][1],columns[i][2],original[i][2]});
    return out;
}

inline uint32_t snowTrackDepthRaw(const SnowContactState& s,SnowContactSite site)noexcept{
    return fledge::trackDepth(snowTrackWords(s.tracks),site.column.packed(),snowPlaceWord(site));
}
} // namespace nemi::physis
