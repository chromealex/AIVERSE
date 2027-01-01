#pragma once
// CPU payload only. Existing native owners must replace the isolated
// original shaft section as one transaction, not draw/insert both.
#include "engine/world/TerraWeaveCavernsRimTransition.h"
#include "engine/world/TerraWeaveCavernsShadowOwners.h"
#include "engine/render/TerraWeaveCavernsGeometryScene.h"
#include <set>
#include <span>
#include <memory>

namespace nemi::terraweave::caverns {
struct CaveRimReplacement {
    uint64_t entranceId=0,surfaceEpoch=0,authorityRevision=0;
    CaveRimTransition collar;
    CaveCollisionPrepared collision;
    std::unique_ptr<render::Model> model;
};
// Render vertices of the triangles relative to origin, which float must hold exactly; also completes collision.body
// (engine/fledge/cave_body.fdg).
CaveMesh exactCaveMesh(CaveCollisionPrepared& collision,Vec3 origin,uint32_t userData=0);
// Whether each terrain edge of the collar has one of the triangles, and each volume edge two.
bool caveRimCloses(std::span<const world::Triangle> triangles,const CaveRimTransition& collar);
// Shared exact per-slot render/physics conversion, including empty slots.
inline std::unique_ptr<render::Model> buildExactCavePayload(
        CaveCollisionPrepared& collision,Vec3 origin,uint32_t userData=0){
    const auto mesh=exactCaveMesh(collision,origin,userData);
    return mesh.indices.empty()?nullptr:makeCaveGeometryModel(mesh);
}
// The walls that stay and a collar that fits them.
inline CaveRimReplacement closeCaveRim(
        const CaveSurfaceRim& rim,const Entrance& entrance,std::vector<world::Triangle> retained,
        Real plane,uint64_t surfaceEpoch,uint64_t authorityRevision,uint64_t nativeRevision,
        world::Cell ownerCell,Vec3 origin,uint32_t userData=0){
    CaveRimReplacement out;
    out.collar=buildCaveRimTransition(rim,entrance,retained,plane,surfaceEpoch,authorityRevision);
    if(retained.size()+out.collar.triangles.size()>65534)
        throw std::length_error("Caverns rim replacement triangle budget");
    out.entranceId=entrance.id;out.surfaceEpoch=surfaceEpoch;out.authorityRevision=authorityRevision;
    out.collision.revision=nativeRevision;out.collision.cell=ownerCell;
    out.collision.triangles=std::move(retained);
    out.collision.triangles.insert(out.collision.triangles.end(),
        out.collar.triangles.begin(),out.collar.triangles.end());
    out.model=buildExactCavePayload(out.collision,origin,userData);
    return out;
}
inline CaveRimReplacement prepareCaveRimReplacement(
        const CaveSurfaceRim& rim,const Entrance& entrance,
        std::span<const world::Triangle> isolatedSource,Real plane,
        uint64_t surfaceEpoch,uint64_t authorityRevision,uint64_t nativeRevision,
        world::Cell ownerCell,Vec3 origin,uint32_t userData=0){
    if(!nativeRevision)throw std::invalid_argument("Caverns rim native revision");
    return closeCaveRim(rim,entrance,trimOwnedSdfShaft(isolatedSource,plane),plane,
        surfaceEpoch,authorityRevision,nativeRevision,ownerCell,origin,userData);
}
// Prepare-time verification against the actual combined triangle soup.
// Does not prove that an owner has installed it or retired its old walls.
inline bool preparedRimMatchesGroup(const CaveSurfaceGroupPlan& group,
        std::span<const CaveRimReplacement> replacements){
    if(replacements.size()!=group.rims.size())return false;
    std::set<uint64_t> seen;
    for(const auto& r:replacements){
        if(!r.model||!r.collision.revision||r.surfaceEpoch!=group.surfaceEpoch||
           r.authorityRevision!=group.authorityRevision||r.collar.entranceId!=r.entranceId||
           r.collar.surfaceEpoch!=group.surfaceEpoch||r.collar.authorityRevision!=group.authorityRevision||
           !seen.insert(r.entranceId).second)return false;
        const auto it=std::find_if(group.rims.begin(),group.rims.end(),
            [&](const auto& rim){return rim.entranceId==r.entranceId;});
        if(it==group.rims.end()||!matchesCaveSurfaceRim(*it,r.collar.terrainBoundary))return false;
        if(!caveRimCloses(r.collision.triangles,r.collar))return false;
    }
    return true;
}
} // namespace nemi::terraweave::caverns
