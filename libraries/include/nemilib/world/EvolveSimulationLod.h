// Advisory region work only. The canonical EVOLVE pressure integrator and
// TerraWeave forest lifecycle still run according to their owning schedules.
#pragma once
#include "EvolveArea.h"
#include "engine/mechanics/world/SimulationLod.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::evolve {
struct RegionWorkDecision {
    Entity region=kNullEntity;
    world::SimulationLodDecision lod{};
};
struct RegionWorkPlan {
    std::vector<RegionWorkDecision> regions;
    world::SimulationLodDiagnostics diagnostics{};
};
// EVOLVE is planar: choose the nearest point of the rectangle in XZ cell
// space, not its center. Project away observer height. Half-open max bounds
// become inclusive integer centimetres before quantization.
// Observer cells must use the same caller-selected cellSizeCm.
inline world::SimulationLodDecision regionWorkDecision(
        const world::SimulationLodConfig& config,const Extent& extent,
        std::span<const world::Cell> observers,int32_t cellSizeCm,
        uint32_t tick,bool critical=false) noexcept {
    if(!extent.region.valid())return {};
    std::vector<int32_t> flat;
    flat.reserve(2*observers.size());
    for(const auto& observer:observers){flat.push_back(observer.x);flat.push_back(observer.z);}
    const std::array<int64_t,4> box{extent.minXcm,extent.minZcm,extent.maxXcm,extent.maxZcm};
    std::array<int32_t,2> at{};
    const auto nearest=fledge::nearestObserver(box,flat,cellSizeCm,at);
    if(nearest<0)return {};
    const world::Cell point{at[0],0,at[1]},focus{observers[size_t(nearest)].x,0,observers[size_t(nearest)].z};
    return world::simulationLodDecision(config,point,
        std::span<const world::Cell>(&focus,1),extent.region.packed()+1,tick,critical);
}
// A read-only, stable-ID ordered plan. Regions without valid Area are kept
// hot rather than silently lost. Critical predicate is owner-provided and
// must read authoritative state only. No observer cache or extra clock.
template<class Critical>
inline RegionWorkPlan planRegionWork(const World& ecs,
        const world::SimulationLodConfig& config,
        std::span<const world::Cell> observers,int32_t cellSizeCm,
        uint32_t tick,Critical critical){
    RegionWorkPlan plan;
    plan.diagnostics.tick=tick;
    const auto areas=extents(ecs);
    ecs.eachExistingConst<Region>([&](Entity e,const Region& region){
        if(!ecs.alive(e)||!region.enabled||!valid(region))return;
        auto it=std::lower_bound(areas.begin(),areas.end(),e.packed(),
            [](const Extent& x,uint64_t id){return x.region.packed()<id;});
        world::SimulationLodDecision lod{};
        if(it!=areas.end()&&it->region==e)
            lod=regionWorkDecision(config,*it,observers,cellSizeCm,tick,critical(e));
        plan.regions.push_back({e,lod});
        auto& d=plan.diagnostics;
        switch(lod.tier){
            case world::SimulationLodTier::Hot:++d.hot;break;
            case world::SimulationLodTier::Warm:++d.warm;break;
            case world::SimulationLodTier::Cold:++d.cold;break;
        }
        // executed means due/planned, not proof a callback completed.
        if(lod.due)++d.executed;else ++d.deferred;
    });
    std::sort(plan.regions.begin(),plan.regions.end(),[](const auto& a,const auto& b){
        return a.region.packed()<b.region.packed();
    });
    return plan;
}
inline RegionWorkPlan planRegionWork(const World& ecs,
        const world::SimulationLodConfig& config,
        std::span<const world::Cell> observers,int32_t cellSizeCm,uint32_t tick){
    return planRegionWork(ecs,config,observers,cellSizeCm,tick,[](Entity){return false;});
}
} // namespace nemi::evolve
