#pragma once
// Stage 20P5a: exact original-face to selected-sidecar correspondence.
// A live alias record is issued only by PortableSource. No RHI ownership,
// history authorization, vertex copies or approximation of simplified faces.
#include "MacroSurfaceRayPlanarModel.h"
#include <map>
#include <span>

namespace nemi::render::macro {
static_assert(maxSurfaceRayClusterFaces==maxSurfaceRayTriangleVirtualPatchFaces);
using SurfaceRayStrataPatches=std::map<std::pair<uint32_t,uint32_t>,std::shared_ptr<const SurfaceRayTrianglePatch>>;
bool buildSurfaceRayStrataLookup(const SurfaceRayTrianglePatch& source,SurfaceRayClusterIndexLookup& lookup)noexcept;
std::shared_ptr<const SurfaceRayTrianglePatch> buildSurfaceRayStrataPatch(
        const SurfaceRayTrianglePatch& source,const SurfaceRayClusterIndexLookup& lookup,
        std::span<const uint32_t> selected,uint32_t logicalFirst)noexcept;
inline bool liveSurfaceRayStrataSource(const Model& source,const SurfaceRayPlanarCatalog& c)noexcept{
    return !source.hasPortableImageAlias()&&!source.geometry&&source.vb.valid()&&source.ib.valid()&&
        c.geometryRevision==source.geometryRevision&&c.vertex==source.vb&&c.index==source.ib&&
        c.gpuFirstIndex==source.gpuFirstIndex&&c.gpuBaseVertex==source.gpuBaseVertex;
}
struct SurfaceRayStrataDrawRecord {
    uint32_t mesh=0,primitive=0,firstIndex=0,indexCount=0,material=0;
    uint32_t assetPrimitive=0,node=0;
    std::shared_ptr<const SurfaceRayTrianglePatch> patch;
};
class SurfaceRayStrataAliasCatalog final {
    friend class nemi::render::strata::PortableSource;
    SurfaceRayStrataAliasCatalog()=default;
    std::weak_ptr<const PortableImageAliasProof> sourceProof_;
    std::weak_ptr<const uint8_t> residencyEpoch_;
    uint64_t geometryRevision_=0,materialRevision_=0;
    gfx::BufferHandle vertex_{},index_{};
    uint32_t gpuFirstIndex_=0,gpuBaseVertex_=0;
    std::vector<SurfaceRayStrataDrawRecord> records_;
public:
    // Range-only proof is also useful for exact current-frame replay of
    // a neighbour whose simplified faces have no immutable chart patch.
    // Do NOT hold the residency epoch beyond this synchronous inspection.
    const SurfaceRayStrataDrawRecord* liveDraw(const gfx::Device& dev,const Model& alias,
            const Material& material,uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
            gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)const noexcept{
        if(!surfaceRayStrataReplayOptIn()||residencyEpoch_.expired()||!alias.hasPortableImageAlias()||
           alias.macroSurfaceRayStrataAliasCatalog.get()!=this||alias.geometry||!dev.gpuHealthy())return nullptr;
        const auto proof=sourceProof_.lock();
        if(!proof||alias.portableImageAliasProof.lock()!=proof)return nullptr;
        const auto* original=proof->source(&dev);
        if(!original||!original->macroSurfaceRayPlanarCatalog||
           !liveSurfaceRayStrataSource(*original,*original->macroSurfaceRayPlanarCatalog)||
           original->geometryRevision!=geometryRevision_||original->materialRevision!=materialRevision_||
           alias.geometryRevision!=geometryRevision_||alias.materialRevision!=materialRevision_||
           vertex!=vertex_||index!=index_||vertex!=alias.vb||index!=alias.ib||
           alias.gpuFirstIndex!=gpuFirstIndex_||alias.gpuBaseVertex!=gpuBaseVertex_||
           uint64_t(first)+gpuFirstIndex_!=gpuFirst||gpuBase<0||uint32_t(gpuBase)!=gpuBaseVertex_||
           mesh>=alias.meshes.size()||primitive>=alias.meshes[mesh].primitives.size())return nullptr;
        const auto& p=alias.meshes[mesh].primitives[primitive];
        if(!count||count%3u||p.firstIndex!=first||p.indexCount!=count||
           p.material<0||size_t(p.material)>=alias.materials.size()||
           &material!=&alias.materials[size_t(p.material)])return nullptr;
        for(const auto& record:records_)
            if(record.mesh==mesh&&record.primitive==primitive&&record.firstIndex==first&&
               record.indexCount==count&&record.material==uint32_t(p.material))return &record;
        return nullptr;
    }
    std::shared_ptr<const SurfaceRayTrianglePatch> selected(const gfx::Device& dev,const Model& alias,
            const Material& material,uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
            gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)const noexcept{
        const auto* record=liveDraw(dev,alias,material,mesh,primitive,first,count,vertex,index,gpuFirst,gpuBase);
        if(!record||!material.macroSurfaceRay||!surfaceRayIdentityUv(material)||
           !record->patch||!validSurfaceRayTrianglePatch(*record->patch)||record->patch->indexCount!=count)return {};
        return sameSurfaceRayTiles(record->patch->faces,material.macroSurfaceRay->program)?record->patch:nullptr;
    }
    size_t records()const noexcept{return records_.size();}
};
inline std::shared_ptr<const SurfaceRayTrianglePatch> selectedSurfaceRayStrataPatch(const gfx::Device& dev,
        const Model& alias,const Material& material,uint32_t mesh,uint32_t primitive,uint32_t first,uint32_t count,
        gfx::BufferHandle vertex,gfx::BufferHandle index,uint32_t gpuFirst,int32_t gpuBase)noexcept{
    const auto& catalog=alias.macroSurfaceRayStrataAliasCatalog;
    return catalog?catalog->selected(dev,alias,material,mesh,primitive,first,count,vertex,index,gpuFirst,gpuBase):
        std::shared_ptr<const SurfaceRayTrianglePatch>{};
}
} // namespace nemi::render::macro
