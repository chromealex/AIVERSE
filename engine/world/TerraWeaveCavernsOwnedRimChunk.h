#pragma once
#include <array>
#include <span>
#include "engine/render/TerraWeaveCavernsRimPayload.h"
#include "engine/world/TerraWeaveCavernsVolumeCollision.h"
#include "engine/world/TerraWeaveCavernsSeamGate.h"

namespace nemi::terraweave::caverns {
struct CaveOwnedRimRequest {
    ChunkKey3 key{};
    uint64_t entranceId=0;
    Real lowerPlane{};
};
struct CaveOwnedRimChunk {
    CaveCertifiedChunk candidate;
    CaveRimReplacement replacement;
};
// What stays of one or more chunk slots below the plane: `first` has the first triangle of each slot and the number of
// all, and gets the same for the answer. Only the shaft may be above the plane (engine/fledge/cave_body.fdg).
std::vector<world::Triangle> trimCaveShaft(std::span<const world::Triangle> source,std::span<int32_t> first,
    Real plane,Vec3 low,Vec3 high,const Entrance& entrance);
// Whether the whole rim is between two corners and near the shaft.
bool caveRimInside(const CaveSurfaceRim& rim,Vec3 low,Vec3 high,const Entrance& entrance);
// Conservative partition: the source is one existing chunk slot. Every
// triangle that could be removed by the horizontal trim must belong to the
// interior shaft envelope. Unrelated geometry below the plane survives;
// arbitrary disconnected/other above-plane geometry refuses this path.
inline CaveOwnedRimChunk prepareOwnedRimChunk(const CaveCertifiedChunk& source,
        const CaveOwnedRimRequest& request,const CaveSurfaceGroupPlan& group,
        const CaveVolumeSnapshot& snapshot){
    if(source.mesh.key!=request.key||source.sourceRevision!=snapshot.sourceRevision||
       !source.resolution||source.resolution>64||source.spacingCm<=0||
       !group.surfaceEpoch||!group.authorityRevision)
        throw std::invalid_argument("Caverns owned rim chunk identity");
    const auto e=std::find_if(snapshot.entrances.begin(),snapshot.entrances.end(),
        [&](const auto& x){return x.id==request.entranceId;});
    const auto rim=std::find_if(group.rims.begin(),group.rims.end(),
        [&](const auto& x){return x.entranceId==request.entranceId;});
    if(e==snapshot.entrances.end()||rim==group.rims.end())
        throw std::invalid_argument("Caverns owned rim missing entrance");
    const auto original=prepareCaveVolumeCollision(source.mesh,source.resolution,
        source.spacingCm,source.sourceRevision);
    const int64_t spanCm=int64_t(source.resolution)*source.spacingCm;
    const Vec3 origin{Real::fromRatio(source.mesh.key.x*spanCm,100),
        Real::fromRatio(source.mesh.key.y*spanCm,100),Real::fromRatio(source.mesh.key.z*spanCm,100)};
    const auto extent=Real::fromRatio(spanCm,100);
    const Vec3 end{origin.x+extent,origin.y+extent,origin.z+extent};
    if(request.lowerPlane<=origin.y||request.lowerPlane>=end.y)
        throw std::invalid_argument("Caverns rim trim plane outside owning chunk interior");
    if(!caveRimInside(*rim,origin,end,*e))
        throw std::invalid_argument("Caverns rim crosses native chunk boundary");
    std::array<int32_t,2> first{0,int32_t(original.triangles.size())};
    auto replacement=closeCaveRim(*rim,*e,
        trimCaveShaft(original.triangles,first,request.lowerPlane,origin,end,*e),
        request.lowerPlane,group.surfaceEpoch,group.authorityRevision,source.sourceRevision,
        original.cell,origin);
    // Certify every exterior face in native Q16, not rounded cm. This also
    // protects unloaded neighbors whose future source uses the same lattice.
    const auto o=surfaceVertexKey(origin);
    for(unsigned axis=0;axis<3;++axis)for(const auto plane:{o[axis],o[axis]+q16(extent)})
        if(!sameEdgesAt(original.triangles,replacement.collision.triangles,axis,plane))
            throw std::invalid_argument("Caverns rim replacement changes exterior chunk seam");
    CaveOwnedRimChunk result;
    result.candidate=source;
    auto& mesh=result.candidate.mesh;
    mesh.vertices.clear();mesh.indices=replacement.model->indices;
    mesh.vertices.reserve(replacement.model->vertices.size());
    for(const auto& v:replacement.model->vertices)
        mesh.vertices.push_back({v.pos.x,v.pos.y,v.pos.z,v.nrm.x,v.nrm.y,v.nrm.z});
    result.replacement=std::move(replacement);
    return result;
}
} // namespace nemi::terraweave::caverns
