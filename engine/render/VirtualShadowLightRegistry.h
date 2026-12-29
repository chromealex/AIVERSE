// Per-primary-view local-light selection. No GPU allocations, no ECS
// dependency, no lighting changes. Stable table layers for retained maps.
// The choice is engine/fledge/lamp_choice.fdg.
#pragma once
#include "Lights.h"
#include "LumaWeaveLights.h"
#include "VirtualShadowLocalRaster.h"

namespace nemi::render {
struct VirtualShadowLightRegistryStats {
    size_t submitted=0,eligible=0,selectedLights=0,selectedFaces=0;
    size_t duplicateKeys=0,invalid=0,budgetDeclined=0,retainedFaces=0;
};
struct VirtualShadowLightSource {
    ShadowSourceIdentity identity{};
    VirtualShadowLightKind kind=VirtualShadowLightKind::Spot;
    float3 position{},direction{},color{};
    float radius=0,intensity=0,rank=-1,priority=0,cosOuter=0;
};
class VirtualShadowLightRegistry {
public:
    bool prepare(std::span<const PointLight> lights,float3 focus,uint64_t worldEpoch,
                 size_t faceBudget=kLocalShadowLayers){
        if(lights.size()>LightSystem::kMaxLights){clear();stats_={};return false;}
        std::vector<VirtualShadowLightSource> sources;
        sources.reserve(lights.size());
        for(const auto& l:lights){
            // Preserve all keys for duplicate detection, even if not opted in.
            const bool eligible=shadowModeWantsMap(l.shadowMode)&&l.sourceRadius==0&&l.halfLength==0;
            sources.push_back({{ShadowSourceOwner::Legacy,l.key,eligible?l.virtualShadowLifetime:0},
                l.spot()?VirtualShadowLightKind::Spot:VirtualShadowLightKind::Point,
                l.pos,l.dir,l.color,l.radius,l.intensity,l.rank,l.priority,l.cosOuter});
        }
        return prepareSources(sources,focus,worldEpoch,faceBudget);
    }
    bool prepare(const LumaWeaveRegistry& luma,float3 focus,uint64_t worldEpoch,
                 size_t faceBudget=kLocalShadowLayers){
        std::vector<VirtualShadowLightSource> sources;
        sources.reserve(luma.lights().size());
        for(const auto& l:luma.lights()){
            const bool eligible=l.castsShadows&&shadowModeWantsMap(l.shadowMode)&&
                (l.kind==LumaLightKind::Spot||l.kind==LumaLightKind::Point);
            sources.push_back({{ShadowSourceOwner::Luma,l.key,eligible?l.virtualShadowLifetime:0},
                l.kind==LumaLightKind::Spot?VirtualShadowLightKind::Spot:VirtualShadowLightKind::Point,
                l.position,l.direction,l.color,l.radius,l.intensity,-1,l.importanceBias-1,l.cosOuter});
        }
        return prepareSources(sources,focus,worldEpoch,faceBudget);
    }
    bool prepareSources(std::span<const VirtualShadowLightSource> lights,float3 focus,uint64_t worldEpoch,
                 size_t faceBudget=kLocalShadowLayers);
    void clear(){set_={};worldEpoch_=0;} // never reset projection revision
    const LocalShadowProjectionSet& projections()const{return set_;}
    const VirtualShadowLightRegistryStats& stats()const{return stats_;}
private:
    LocalShadowProjectionSet set_{};
    uint64_t worldEpoch_=0,revision_=0;
    VirtualShadowLightRegistryStats stats_{};
};
} // namespace nemi::render
