#pragma once
// Explicit footprint rasterization for any load producer: a foot, tyre,
// crawler pad or arbitrary supported object. The owner resolves real
// contact geometry and splits charts/cells; this code never invents a
// contact from a transform, velocity, camera or visual particle.
#include "PhysisSnowContacts.h"
#include <span>

namespace nemi::physis {
struct SnowContactRectangle {
    Entity column=kNullEntity;
    // Half-open local normalized cell rectangle, Q16 [0,1].
    // This is a uniform-pressure chart footprint, not an oriented mesh.
    uint32_t u0=0,v0=0,u1=0,v1=0;
    uint64_t normalLoadMilliN=0;
};
constexpr size_t snowContactMaxFootprintBins=256;
inline std::optional<std::vector<SnowLoadContact>> rasterizeSnowContactRectangle(
        const SnowContactRectangle& rect,uint64_t parentAreaCm2,uint64_t tick,
        const SnowContactConfig& c){
    if(!rect.column.valid())return {};
    std::array<uint64_t,3*snowContactMaxFootprintBins> parts;
    const auto many=fledge::trackFootprint({rect.u0,rect.v0,rect.u1,rect.v1},rect.normalLoadMilliN,parentAreaCm2,snowContactRules(c),parts);
    if(many<=0)return {};
    std::vector<SnowLoadContact> out(static_cast<size_t>(many));
    for(size_t i=0;i<out.size();++i)
        out[i]={{rect.column,uint16_t(parts[3*i]),uint16_t(parts[3*i]>>16)},tick,parts[3*i+1],parts[3*i+2],true};
    return out;
}

// Commit a complete producer batch into preallocated ECS sample entities.
// The caller owns slot lifetime and schedules this after actual contacts,
// before the snow contact system. Unused slots become inactive. One call
// per producer; never share slot ownership between different producers.
inline bool publishSnowContactSamples(World& world,uint64_t tick,
        std::span<const Entity> slots,std::span<const SnowLoadContact> loads){
    const auto* state=world.resourceConst<SnowContactState>();
    if(!state||!validSnowContactConfig(state->config)||state->lastTick==UINT64_MAX||
       tick!=state->lastTick+1||loads.size()>slots.size()||slots.size()>snowContactMaxSamples)return false;
    std::set<uint64_t> unique;
    for(Entity e:slots)
        if(!world.alive(e)||!world.has<SnowLoadContact>(e)||!unique.insert(e.packed()).second)return false;
    for(const auto& load:loads)
        if(!load.active||load.completedTick!=tick||!validSnowLoadContact(load,state->config)||
           !world.alive(load.site.column))return false;
    // All value writes target existing components; no structural churn or
    // whole-World copy per individual foot/wheel. Caller holds its ECS
    // serial producer barrier. The later snow pass validates actual bins.
    if(!slots.empty()&&!world.prepareExistingWrite<SnowLoadContact>())return false;
    for(size_t i=0;i<slots.size();++i)
        world.get<SnowLoadContact>(slots[i])=i<loads.size()?loads[i]:SnowLoadContact{};
    return true;
}
} // namespace nemi::physis
