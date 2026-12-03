// Optional exact resident rigid-model caster source for the masked Luma route.
// No read of collision proxies, no regeneration of terrain, no ECS mutation.
#pragma once
#include "engine/world/WorldScene.h"
#include "engine/world/TerraWeaveTerrainRuntime.h"
#include "engine/render/GeometryClipmapLumaPublication.h"
#include <memory>

namespace aiverse::terraweave {
// Host must separately provide/certify all other caster owners: vegetation,
// cave volumes, generated buildings, dynamic ECS models, etc. Do not also
// include the WorldScene/terrain rigid casters in its external roster.
// The borrowed owners and their presentation configuration must remain
// immutable until submission of this same view. No callback survives it.
inline render::GeometryClipmapLumaCasterSource makeTerraWeaveWorldLumaCasterSource(
        const world::WorldScene& worldScene,const TerrainMutationCoordinator& terrain,
        const render::Renderer3D& renderer,world::Cell originCell,int originCellSize) {
    return [&worldScene,&terrain,&renderer,originCell,originCellSize](
            const render::GeometryClipmapMaskedPlan& mask,
            render::GeometryClipmapRenderOriginCm origin,
            std::vector<render::GeometryClipmapLumaSceneCaster>& out,size_t limit) {
        if(originCellSize<=0||originCellSize>4096||renderer.modelLodEnabled()||
           worldScene.worldCellSizeMetres()!=terrain.terrainCellSizeMetres()||
           !terrain.lumaCasterGeometryRetained()||!terrain.surfaceGroupReady()||
           terrain.pendingTiles()||terrain.soilRevision()!=mask.window.stamp.revision||
           mask.tileSpanCm!=int64_t(terrain.terrainCellSizeMetres())*100)return false;
        const int64_t factor=int64_t(originCellSize)*100;
        if(origin.x!=int64_t(originCell.x)*factor||origin.y!=int64_t(originCell.y)*factor||
           origin.z!=int64_t(originCell.z)*factor)return false;
        const auto residents=terrain.residentCells();
        if(!worldScene.appendLumaRigidCasters(renderer,originCell,originCellSize,residents,out,limit))
            return false;
        // The mask has already passed the actual runtime suppression barrier.
        // Never collect its potentially high-resolution fallback mesh first.
        for(const auto& cell:residents){
            if(std::binary_search(mask.suppressed.begin(),mask.suppressed.end(),
                                  render::GeometryClipmapTileKey{cell.x,cell.z}))continue;
            const auto* resident=terrain.clipmapResident(cell);
            if(!resident||!resident->appendLumaRigidCasters({origin.x,origin.y,origin.z},out,limit))
                return false;
        }
        return true;
    };
}
// Preferred mixed-roster route. Register the world once before sealing,
// then bind the sealed roster to the existing masked publication request.
// Embedded buildings can be opted into the same actual world submission.
// Other providers MUST be separately included or certified non-casters.
// Do NOT also use makeTerraWeaveWorldLumaCasterSource or a generic tap on world.
inline bool drawTerraWeaveWorldWithLumaMixedCasters(
        world::WorldScene& worldScene,const TerrainMutationCoordinator& terrain,
        render::Renderer3D& renderer,world::Cell originCell,int originCellSize,
        render::LumaMixedCasterRoster& roster,bool otherOwnersComplete,
        bool allowCertifiedSurfaceGroup=false,bool captureEmbeddedBuildings=false,bool captureEmbeddedForest=false,
        bool captureEmbeddedHorizon=false){
    const auto refuseAndDraw=[&]{
        roster.rejectOwner();worldScene.draw(renderer,originCell,originCellSize);return false;
    };
    if(originCellSize<=0||originCellSize>4096||renderer.modelLodEnabled()||
       !(renderer.visibilityMask()&1u)||!otherOwnersComplete||
       worldScene.worldCellSizeMetres()!=terrain.terrainCellSizeMetres()||
       (terrain.surfaceEpoch()&&(!allowCertifiedSurfaceGroup||!terrain.clipmapSurfaceGroupEligible())))
        return refuseAndDraw();
    const int64_t factor=int64_t(originCellSize)*100;
    const render::GeometryClipmapRenderOriginCm origin{
        int64_t(originCell.x)*factor,int64_t(originCell.y)*factor,int64_t(originCell.z)*factor};
    const uint64_t soil=terrain.soilRevision(),epoch=terrain.surfaceEpoch(),
                   visual=terrain.lumaPresentationRevision(),worldRevision=worldScene.lumaAuthoredGeometryRevision();
    const auto buildingRevision=worldScene.lumaEmbeddedBuildingRevision();
    const auto forestRevision=worldScene.lumaEmbeddedForestRevision();
    const auto horizonRevision=worldScene.lumaEmbeddedHorizonRevision();
    std::shared_ptr<const std::vector<world::Cell>> cells;
    try{cells=std::make_shared<const std::vector<world::Cell>>(terrain.residentCells());}
    catch(const std::exception&){return refuseAndDraw();}
    const auto current=[&worldScene,&terrain,&renderer,&roster,cells,origin,soil,epoch,visual,worldRevision,buildingRevision,captureEmbeddedBuildings,forestRevision,captureEmbeddedForest,horizonRevision,captureEmbeddedHorizon]{
        return roster.policyMatches(renderer)&&roster.sameOrigin(origin)&&
               worldScene.lumaAuthoredGeometryRevision()==worldRevision&&
               (!captureEmbeddedBuildings||worldScene.lumaEmbeddedBuildingRevision()==buildingRevision)&&
               (!captureEmbeddedForest||worldScene.lumaEmbeddedForestRevision()==forestRevision)&&
               (!captureEmbeddedHorizon||worldScene.lumaEmbeddedHorizonRevision()==horizonRevision)&&
               worldScene.lumaReplacementCellsMatch(*cells)&&
               terrain.lumaFallbackRosterCurrent(*cells,soil,epoch,visual);
    };
    if(!roster.ownerAppendReady(renderer,origin)||!current())return refuseAndDraw();
    // This call is the actual authored world submission, not a second walk.
    // It draws normally even on refusal; never retry the raster draw.
    if(!worldScene.drawWithLumaMixedCasters(renderer,originCell,originCellSize,*cells,
                                            roster,otherOwnersComplete,captureEmbeddedBuildings,captureEmbeddedForest,
                                            captureEmbeddedHorizon))return false;
    try{
        return roster.setMaskedCpuOwner(&terrain,renderer,origin,
            [&terrain,&renderer,soil,allowCertifiedSurfaceGroup](
                    const render::GeometryClipmapMaskedPlan& mask,
                    render::GeometryClipmapRenderOriginCm presentation,
                    std::vector<render::GeometryClipmapLumaSceneCaster>& out,size_t limit){
                if(!mask.selected()||mask.window.stamp.revision!=soil||
                   mask.tileSpanCm!=int64_t(terrain.terrainCellSizeMetres())*100||
                   mask.suppressed.empty()||mask.suppressed.size()>512u)return false;
                std::vector<world::Cell> suppressed; suppressed.reserve(mask.suppressed.size());
                for(const auto& key:mask.suppressed)suppressed.push_back({key.x,0,key.z});
                return terrain.appendMaskedLumaFallbackCasters(renderer,
                    {presentation.x,presentation.y,presentation.z},suppressed,soil,
                    allowCertifiedSurfaceGroup,out,limit);
            },current);
    }catch(const std::exception&){return roster.rejectOwner();}
}
} // namespace aiverse::terraweave
