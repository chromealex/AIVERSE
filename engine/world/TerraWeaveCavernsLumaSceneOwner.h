#pragma once
// Explicit flat-world native Caverns -> existing checked mixed scene owner.
// No regeneration from collision triangles, no second GI/BVH owner, no
// simulation writes. Use the actual committed GeometryScene shards.
#include "engine/world/TerraWeaveCavernsRuntimeFrame.h"
#include "engine/world/TerraWeaveCavernsTerrainBinding.h"
#include "engine/render/LumaMixedSceneOwners.h"

namespace aiverse::terraweave::caverns {

// Borrow one real native runtime and its paired immutable surface group.
// Only the canonical TerrainMutationCoordinator resident fallback owns the
// cut terrain/rim triangles. Cave volume/transition collar is untagged.
inline bool caveLumaSurfaceGroupCurrent(const CaveGameplayRuntimeFrame& runtime,
        const CaveTerrainSurfaceBinding& binding,const TerrainMutationCoordinator& terrain,
        const std::shared_ptr<const CaveSurfaceGroupPlan>& plan,
        uint64_t epoch,uint64_t soil) {
    if(!plan||!epoch||plan->surfaceEpoch!=epoch||plan->soilRevision!=soil||
       terrain.surfaceEpoch()!=epoch||terrain.soilRevision()!=soil||
       binding.groupPlan()!=plan||runtime.host().frozenRimGroup()!=plan||
       binding.requestedAuthorityRevision()!=plan->authorityRevision||
       !binding.surfaceReady(terrain)||!terrain.clipmapSurfaceGroupEligible()||
       !runtime.lumaCasterSourcesCurrent()||!runtime.host().rimVolumeCommitted(*plan)||
       plan->patches.size()!=terrain.residentTiles())return false;
    for(const auto& [cell,patch]:plan->patches){
        const auto* resident=terrain.clipmapResident(cell);
        if(!resident||!resident->resident()||resident->surfaceEpoch()!=epoch||
           resident->revision()!=soil||patch.surfaceEpoch!=epoch||patch.sourceRevision!=soil)return false;
        // A cave-cut tile must stay a protected fallback; never restore a
        // full heightfield through the hole, even with matching soil bytes.
        if((patch.clippedSurface||!patch.surfaceHoles.empty())&&
           resident->clipmapCertificate().kind==render::GeometryClipmapSurfaceKind::Heightfield)return false;
    }
    return true;
}

// Configure runtime.configureLumaCasterGeometry(true) BEFORE openWorld.
// Retention is an opt-in source-loading policy, not retroactive proof of a
// GPU scene. A null result means the caller must use its normal legacy host.
// Otherwise submit only this named owner (never also drawCommitted()).
// Caller owns actual scene/device lifetime and exclusion through publication;
// its existing remaining-owner proof still certifies complete coverage of
// the view, including external native providers and absence of duplicate
// ground. A valid callback object is NOT evidence that its proof is true.
inline std::optional<render::LumaMixedSceneOwner> makeCaveLumaSceneOwner(
        CaveGameplayRuntimeFrame& runtime,const TerrainMutationCoordinator& terrain,
        const CaveTerrainSurfaceBinding* binding=nullptr){
    if(!runtime.host().geometry().lumaCasterGeometryRetained())return {};
    const auto revision=runtime.host().geometry().lumaPresentationRevision();
    const auto epoch=terrain.surfaceEpoch(),soil=terrain.soilRevision();
    const auto plan=binding?binding->groupPlan():std::shared_ptr<const CaveSurfaceGroupPlan>{};
    render::LumaMixedSceneOwner result;
    result.identity=&runtime;
    result.route=render::LumaMixedSceneOwnerRoute::CheckedGeometry;
    result.current=[&runtime,&terrain,binding,revision,epoch,soil,plan]{
        if(runtime.host().geometry().lumaPresentationRevision()!=revision||
           terrain.surfaceEpoch()!=epoch||terrain.soilRevision()!=soil||
           !runtime.lumaCasterSourcesCurrent())return false;
        if(!epoch)return !plan&&!runtime.host().frozenRimGroup();
        return binding&&caveLumaSurfaceGroupCurrent(runtime,*binding,terrain,plan,epoch,soil);
    };
    result.submit=[&runtime](render::Renderer3D& renderer,render::GeometryClipmapRenderOriginCm origin){
        runtime.drawCommittedTranslated(renderer,origin);
    };
    result.submitChecked=[&runtime](render::Renderer3D& renderer,render::GeometryClipmapRenderOriginCm origin,
            render::LumaMixedCasterRoster& roster){
        return runtime.drawCommittedWithLumaMixedCasters(renderer,roster,origin);
    };
    if(epoch){
        result.surfaceGroupCurrent=[&runtime,&terrain,binding,plan,epoch,soil](uint64_t currentEpoch,uint64_t currentSoil){
            return binding&&currentEpoch==epoch&&currentSoil==soil&&
                   caveLumaSurfaceGroupCurrent(runtime,*binding,terrain,plan,currentEpoch,currentSoil);
        };
    }
    return result;
}
} // namespace aiverse::terraweave::caverns
