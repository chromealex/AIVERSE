#pragma once
// Stage 20P5a: exact original-face to selected-sidecar correspondence.
// A live alias record is issued only by PortableSource. No RHI ownership,
// history authorization, vertex copies or approximation of simplified faces.
#include "MacroSurfaceRayPlanarModel.h"
#include <map>
#include <span>

namespace aiverse::render::macro {
static_assert(maxSurfaceRayClusterFaces==maxSurfaceRayTriangleVirtualPatchFaces);
using SurfaceRayStrataPatches=std::map<std::pair<uint32_t,uint32_t>,std::shared_ptr<const SurfaceRayTrianglePatch>>;
inline bool buildSurfaceRayStrataLookup(const SurfaceRayTrianglePatch& source,SurfaceRayClusterIndexLookup& lookup)noexcept{
    if(source.faces.empty()||source.faces.size()>maxSurfaceRayClusterSourceFaces||
       source.indexCount!=source.faces.size()*3u)return false;
    std::array<SurfaceRayIndexTriangle,maxSurfaceRayClusterSourceFaces> indices{};
    for(size_t i=0;i<source.faces.size();++i){
        const auto& c=source.faces[i].chart;
        if(c.mesh!=source.mesh||c.primitive!=source.primitive||c.indexCount!=3||
           uint64_t(c.firstIndex)!=uint64_t(source.firstIndex)+3u*i)return false;
        indices[i]=source.faces[i].vertexIndices;
    }
    return lookup.build(std::span<const SurfaceRayIndexTriangle>(indices.data(),source.faces.size()));
}
inline std::shared_ptr<const SurfaceRayTrianglePatch> buildSurfaceRayStrataPatch(
        const SurfaceRayTrianglePatch& source,const SurfaceRayClusterIndexLookup& lookup,
        std::span<const uint32_t> selected,uint32_t logicalFirst)noexcept{
    SurfaceRayClusterIndexMatch match;
    if(!lookup.match(selected,match)||uint64_t(logicalFirst)+selected.size()>UINT32_MAX)return {};
    try{
        auto patch=std::make_shared<SurfaceRayTrianglePatch>();
        patch->mesh=source.mesh;patch->primitive=source.primitive;patch->firstIndex=logicalFirst;
        patch->indexCount=uint32_t(selected.size());patch->faces.reserve(match.count);
        for(uint32_t i=0;i<match.count;++i){
            if(match.sourceFaces[i]>=source.faces.size())return {};
            auto face=source.faces[match.sourceFaces[i]];
            const auto selectedKey=orientedSurfaceRayTriangle({selected[3u*i],selected[3u*i+1],selected[3u*i+2]});
            if(orientedSurfaceRayTriangle(face.vertexIndices)!=selectedKey)return {};
            // Preserve the original chart basis and normals. Logical node
            // offsets, not transient streaming slot offsets, label faces.
            face.chart.firstIndex=logicalFirst+3u*i;patch->faces.push_back(face);
        }
        if(!validSurfaceRayTrianglePatch(*patch))return {};
        return patch;
    }catch(...){return {};}
}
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
    friend class aiverse::render::strata::PortableSource;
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
        const auto& metric=material.macroSurfaceRay->program.metric();
        for(const auto& face:record->patch->faces)
            if(!(std::abs(face.chart.tileMetres.x-metric.tileU)<=metric.tileU*1e-5f&&
                 std::abs(face.chart.tileMetres.y-metric.tileV)<=metric.tileV*1e-5f))return {};
        return record->patch;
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
} // namespace aiverse::render::macro
