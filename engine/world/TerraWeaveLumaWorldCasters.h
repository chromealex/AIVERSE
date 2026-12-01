// Optional exact resident rigid-model caster source for the masked Luma route.
// No read of collision proxies, no regeneration of terrain, no ECS mutation.
#pragma once
#include "engine/world/WorldScene.h"
#include "engine/world/TerraWeaveTerrainRuntime.h"
#include "engine/render/GeometryClipmapLumaPublication.h"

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
} // namespace aiverse::terraweave
