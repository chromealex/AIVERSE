// NEREID Stage 37 — deterministic local flow continuity at linked cascades.
// A read-only sampling policy. It does not transfer mass, integrate motion,
// modify the canonical water body, or depend on a game/PHYSIS/Box3D.
#pragma once
#include "NereidCascades.h"
#include "NereidVortices.h"
#include <algorithm>
#include <array>
#include <cstdint>

namespace nemi::lib::nereid {

inline bool validWaterCascadeFlowPolicy(
        const WaterCascadeFlowPolicyComponent& policy) {
    return policy.enabled && policy.radius>=Real::fromRatio(1,10) &&
           policy.radius<=1000_fx && policy.blend>=0_fx &&
           policy.blend<=1_fx && policy.speedLimit>0_fx &&
           policy.speedLimit<=1000_fx;
}

inline Vec2 cascadeDownstreamDirection(
        const WaterCascadeComponent& cascade,bool atFoot) {
    if(cascade.points.size()<2)return {};
    return WaterMath::heading(cascadeNumbers(cascade),cascade.widthAxis.x,cascade.widthAxis.y,atFoot);
}

struct WaterCascadeFlowContribution {
    uint64_t cascadeId=0;
    Vec2 desired{};
    Real weight{};
};

// Shared deterministic mouth kernel used by authoritative ECS queries and
// the optional read-only scene presentation current. No dynamic allocations.
inline WaterCascadeFlowContribution waterCascadeMouthContribution(
        uint64_t id,const WaterCascadeComponent& cascade,
        const WaterCascadeFlowPolicyComponent& policy,bool atOutlet,
        Vec3 position,Real upstreamSpeed=Real{}) {
    WaterCascadeFlowContribution out;
    if(!validWaterCascadeFlowPolicy(policy) || !validWaterCascade(cascade))
        return out;
    const Vec3 anchor=atOutlet?cascade.points.back().position:
                              cascade.points.front().position;
    const Vec2 from=position.xz()-anchor.xz();
    const Real weight=WaterMath::mouth(from.x,from.y,policy.radius,policy.blend);
    if(weight<=Real{})return out;
    const Vec2 heading=cascadeDownstreamDirection(cascade,atOutlet);
    if(heading.lengthSq()<=Real{})return out;
    Real speed=cascade.speed;
    if(atOutlet)speed=fxMax(speed,upstreamSpeed);
    speed=fxClamp(speed,Real{},policy.speedLimit);
    return {id,heading*speed,weight};
}

template<size_t N>
inline Vec3 blendWaterCascadeContributions(
        Vec3 base,std::array<WaterCascadeFlowContribution,N>& entries,
        size_t used) {
    used=std::min(used,N);
    std::array<Real,4*N> mouths;
    std::array<uint64_t,N> names;
    for(size_t i=0;i<used;++i) {
        const Real mouth[]={entries[i].desired.x,entries[i].desired.y,entries[i].weight,1000_fx};
        std::copy_n(mouth,4,mouths.data()+4*i);
        names[i]=entries[i].cascadeId;
    }
    if(used)WaterMath::mix(base,{mouths.data(),4*used},{names.data(),used});
    return base;
}

// After regular water body / current / vortex sampling, near a waterfall
// mouth steer the local WaterSample.flow toward its linked channel. Multiple
// waterfalls are combined in stable Entity-ID order, independent of pool
// insertion order; at most 64 nearest-by-ID eligible connections participate.
inline void applyWaterCascadeFlow(const World& world,Vec3 position,
                                  WaterSample& sample) {
    if(!sample.found || !sample.submerged || sample.body==kNullEntity ||
       world.countExisting<WaterCascadeFlowPolicyComponent>()==0)
        return;
    constexpr size_t kMaxContributions=64;
    std::array<WaterCascadeFlowContribution,kMaxContributions> contributions{};
    size_t used=0;
    world.eachExistingConst<WaterCascadeFlowPolicyComponent>(
        [&](Entity e,const WaterCascadeFlowPolicyComponent& policy) {
            if(!world.alive(e) || !validWaterCascadeFlowPolicy(policy))
                return;
            const auto* links=world.tryGetConst<WaterCascadeConnectionsComponent>(e);
            const auto* cascade=world.tryGetConst<WaterCascadeComponent>(e);
            if(!links || !links->enabled || !cascade ||
               !validWaterCascade(*cascade))return;
            const bool atOutlet=sample.body==links->outlet;
            const bool atInlet=sample.body==links->inlet && !atOutlet;
            if(!atOutlet && !atInlet)return;
            Real upstreamSpeed{};
            if(atOutlet && links->inlet!=kNullEntity &&
               world.alive(links->inlet)) {
                const auto* inlet=world.tryGetConst<WaterBodyComponent>(links->inlet);
                if(inlet && validWaterBody(*inlet)) {
                    const auto* geometry=world.tryGetConst<WaterGeometryComponent>(links->inlet);
                    const auto* current=world.tryGetConst<WaterCurrentFieldComponent>(links->inlet);
                    const auto* vortices=world.tryGetConst<WaterVortexFieldComponent>(links->inlet);
                    const Vec3 upstream=waterCurrentWithVortices(
                        *inlet,geometry,current,vortices,
                        cascade->points.front().position);
                    upstreamSpeed=upstream.xz().length();
                }
            }
            const WaterCascadeFlowContribution contribution=
                waterCascadeMouthContribution(uint64_t(e.packed()),
                    *cascade,policy,atOutlet,position,upstreamSpeed);
            if(contribution.weight<=Real{})return;
            if(used<kMaxContributions) {
                contributions[used++]=contribution;
            }else{
                // Stable bounded selection even with different ECS pool
                // orders: retain the 64 lowest generation-safe IDs.
                size_t largest=0;
                for(size_t i=1;i<used;++i)
                    if(contributions[i].cascadeId>
                       contributions[largest].cascadeId)largest=i;
                if(contribution.cascadeId<contributions[largest].cascadeId)
                    contributions[largest]=contribution;
            }
        });
    sample.flow=blendWaterCascadeContributions(
        sample.flow,contributions,used);
}
} // namespace nemi::lib::nereid
