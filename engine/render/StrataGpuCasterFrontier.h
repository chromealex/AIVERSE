// Complete off-camera STRATA visibility frontier (Metal/Vulkan diagnostic).
// Explicit one-rigid-primitive source, same current pooled vertex/index bytes.
// No CPU selected-index readback or duplicate mesh. Explicit batch for checked Luma.
#pragma once
#include "StrataGpuCulling.h"
#include "GiGpuClusterCasterBatch.h"
#include "MacroAnalytic.h"
#include "ModelCpuPosePrimitive.h"
#include <array>
#include <limits>

namespace aiverse::render::strata {
inline constexpr uint32_t kGpuCasterFrontierMaxClusters=kGiGpuClusterCasterMaxClusters;
using GpuCasterFrontierUniforms=GiGpuClusterCasterUniforms;
static_assert(sizeof(GpuSelectedCluster)==32&&sizeof(GpuSelectionCounters)==16&&sizeof(ModelVertex)==60);
// Borrowed only inside the same source/device/submission barrier.
// The private receipt can only be obtained from the exact complete selector.
class GpuCasterFrontier {
public:
    bool valid()const noexcept{return owner_&&source_&&metadataOwner_&&asset_&&stamp_.valid()&&selection_.valid();}
    uint32_t reservedTriangles()const noexcept{return uniforms_.range[2];}
    uint64_t sceneToken()const noexcept{return stamp_.scene;}
    GiGpuClusterCasterBatch clusterCasterBatch()const;
private:
    bool current(const gfx::Device& dev,uint64_t sceneToken,uint64_t revision)const;
    friend bool prepareGpuCasterFrontier(gfx::Device&,GpuClusterCulling&,const GpuMetadataScene&,
        const std::string&,const Model&,const ModelAsset&,uint32_t,const mat4&,
        const GpuPassConfig&,uint32_t,uint32_t,uint64_t,uint64_t,GpuCasterFrontier&);
    const GpuClusterCulling* owner_=nullptr;
    const GpuMetadataScene* metadataOwner_=nullptr;
    const Model* source_=nullptr;
    const ModelAsset* asset_=nullptr;
    std::string key_;
    gfx::BufferHandle metadata_{},pool_{};
    uint64_t geometryRevision_=0,materialRevision_=0;
    GiGpuCasterFrameStamp stamp_{};
    GpuSelectionSubmission selection_{};
    GpuCasterFrontierUniforms uniforms_{};
};

inline bool gpuCasterFrontierBufferFits(const gfx::Device& dev,gfx::BufferHandle h,uint64_t bytes){
    gfx::BufferInfo info{};
    return h.valid()&&bytes&&dev.bufferInfo(h,info)&&bytes<=info.logicalBytes;
}

// CPU only validates source identities and address spans, NEVER selects a
// frontier. The current GPU selector chooses the actual cluster records.
// The explicit reserve is charged to the global BVH budget by the caller;
// GPU overflow refuses the whole candidate rather than truncating.
inline bool prepareGpuCasterFrontier(gfx::Device& dev,GpuClusterCulling& selector,
        const GpuMetadataScene& metadataOwner,const std::string& key,const Model& source,
        const ModelAsset& asset,uint32_t ordinal,const mat4& world,const GpuPassConfig& view,
        uint32_t instanceToken,uint32_t triangleReserve,uint64_t sceneToken,uint64_t revision,
        GpuCasterFrontier& out){
    if(!giGpuClusterCasterBackendSupported(dev)||!dev.gpuHealthy()||!dev.supportsCompute()||
       !dev.canUpdateSharedBuffers()||!instanceToken||!sceneToken||!revision||
       !dev.frameSerial()||!dev.gpuSubmissionFence()||
       !triangleReserve||triangleReserve>GiGpuBvh::kMaxPagedTriangles||
       !view.maxOutputClusters||view.maxOutputClusters>kGpuCasterFrontierMaxClusters||
       !modelCpuFiniteAffine(world)||!source.geometryPoolPage||!source.vb.valid()||
       source.vb!=source.ib||!source.gpuPoolVertexBytes||
       source.gpuPoolVertexBytes%sizeof(ModelVertex)||source.geometry||
       !source.skins.empty()||!source.clips.empty()||!source.variants.empty()||
       !source.materialTechniques.bySource.empty()||source.morphTex.valid()||source.baked.tex.valid()||
       source.bspVisibility||source.nodes.size()!=1||source.bindWorld.size()!=1||
       source.nodes[0].mesh!=0||source.nodes[0].skin>=0||source.nodes[0].runtimeMutable||
       source.nodes[0].parent!=-1||!source.nodes[0].children.empty()||
       source.meshes.size()!=1||source.meshes[0].deformable||!source.meshes[0].lods.empty()||
       !asset.sourceSeamsCertified||!asset.skipped.empty()||asset.primitives.empty()||
       asset.primitives.size()!=source.meshes[0].primitives.size()||
       asset.primitives.size()>16||ordinal>=asset.primitives.size())return false;
    const auto metadata=metadataOwner.findCasterMetadata(key,source,asset);
    GpuMetadataScene::IndexBinding binding{};
    if(!metadata.valid()||!metadataOwner.indexBinding(key,source,binding)||
       binding.buffer!=source.vb||binding.baseVertex<0||
       uint32_t(binding.baseVertex)!=source.gpuBaseVertex)return false;
    uint64_t offset=0,nodeBase=0,selectedOffset=0,selectedNodeBase=0;
    for(size_t i=0;i<asset.primitives.size();++i){
        const auto& a=asset.primitives[i];const auto& p=source.meshes[0].primitives[i];
        if(a.mesh!=0||a.primitive!=i||p.material<0||uint32_t(p.material)!=a.material||
           a.material>=source.materials.size()||!a.geometry.seamCertified||
           a.geometry.nodes.empty()||!a.geometry.logicalIndexCount()||
           a.geometry.logicalIndexCount()>UINT32_MAX-offset||
           a.geometry.nodes.size()>UINT32_MAX-nodeBase||
           p.morphTargets||!p.jointPalette.empty()||!p.variantMaterial.empty())return false;
        const auto& m=source.materials[a.material];
        if(m.alpha!=AlphaMode::Opaque||m.transparent||m.shaderGraph||
           macro::analyticSurfaceEnabled(m.macro)||macro::heightReliefProfileEnabled(m.macro))return false;
        if(i==ordinal){selectedOffset=offset;selectedNodeBase=nodeBase;}
        offset+=a.geometry.logicalIndexCount();nodeBase+=a.geometry.nodes.size();
    }
    const auto& a=asset.primitives[ordinal];const auto& p=source.meshes[0].primitives[ordinal];
    const uint64_t vertexEnd=uint64_t(p.firstVertex)+p.vertexCount;
    const uint64_t indexEnd=uint64_t(binding.firstIndex)+binding.indexCount;
    const uint64_t poolVertexEnd=uint64_t(source.gpuBaseVertex)+vertexEnd;
    if(!source.materials[a.material].castShadow||!p.vertexCount||!p.indexCount||p.indexCount%3||
       offset!=binding.indexCount||indexEnd>UINT32_MAX||
       vertexEnd>source.gpuPoolVertexBytes/sizeof(ModelVertex)||poolVertexEnd>UINT32_MAX/15u||
       !gpuCasterFrontierBufferFits(dev,binding.buffer,indexEnd*sizeof(uint32_t))||
       !gpuCasterFrontierBufferFits(dev,source.vb,poolVertexEnd*sizeof(ModelVertex)))return false;
    GpuCasterFrontier next;
    next.owner_=&selector;next.metadataOwner_=&metadataOwner;next.source_=&source;next.asset_=&asset;
    next.key_=key;next.metadata_=metadata;next.pool_=binding.buffer;
    next.geometryRevision_=source.geometryRevision;next.materialRevision_=source.materialRevision;
    next.stamp_={dev.frameSerial(),dev.gpuSubmissionFence(),sceneToken,revision};
    next.uniforms_.world=world;
    next.uniforms_.range={view.maxOutputClusters,0,triangleReserve,instanceToken};
    next.uniforms_.identity={ordinal,a.material,uint32_t(selectedNodeBase),uint32_t(a.geometry.nodes.size())};
    next.uniforms_.indices={uint32_t(binding.firstIndex+selectedOffset),
        uint32_t(a.geometry.logicalIndexCount()),source.gpuBaseVertex,p.firstVertex};
    next.uniforms_.vertices={p.vertexCount,0,0,0};
    const auto instance=makeGpuSceneInstance(world,ordinal,instanceToken,true);
    if(!selector.dispatchCompleteCasterFrontier(dev,metadata,instance,view,next.selection_)||
       !selector.ownsCompleteCasterFrontier(dev,next.selection_))return false;
    out=std::move(next);return true;
}

inline bool GpuCasterFrontier::current(const gfx::Device& dev,uint64_t sceneToken,uint64_t revision)const{
    if(!valid()||!stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),sceneToken,revision)||
       !owner_->ownsCompleteCasterFrontier(dev,selection_))return false;
    const auto& m=*source_;
    return m.geometryRevision==geometryRevision_&&m.materialRevision==materialRevision_&&
           m.vb==pool_&&m.ib==pool_&&m.gpuBaseVertex==uniforms_.indices[2]&&
           metadataOwner_->findCasterMetadata(key_,m,*asset_)==metadata_;
}
inline GiGpuClusterCasterBatch GpuCasterFrontier::clusterCasterBatch()const{
    if(!valid())return {};
    try{
        GiGpuClusterCasterBatch batch;
        batch.stamp_=stamp_;batch.uniforms_=uniforms_;
        batch.pool_=pool_;batch.metadata_=metadata_;
        batch.ranges_=selection_.ranges;batch.counters_=selection_.counters;
        batch.offsets_=selection_.casterOffsets;
        batch.ownerCurrent_=[snapshot=*this](const gfx::Device& dev,uint64_t scene,uint64_t revision){
            return snapshot.current(dev,scene,revision);
        };
        return batch;
    }catch(const std::exception&){return {};}
}
// Preserve the previous standalone diagnostic API and shader aliases.
// Live Luma consumes the same generic batch and fixed pipelines.
inline constexpr const char* kGpuCasterFrontierScanMsl=kGiGpuClusterCasterScanMsl;
inline constexpr const char* kGpuCasterFrontierExpandMsl=kGiGpuClusterCasterExpandMsl;
inline bool encodeGpuCasterFrontierMetal(gfx::Device& dev,gfx::ComputeHandle scan,
        gfx::ComputeHandle expand,const GpuCasterFrontier& frontier,uint64_t sceneToken,
        uint64_t revision,gfx::BufferHandle triangles,gfx::BufferHandle status,
        uint32_t firstTriangle,uint32_t totalTriangles){
    return frontier.clusterCasterBatch().encodeMetal(dev,scan,expand,sceneToken,revision,
                                                     triangles,status,firstTriangle,totalTriangles);
}
} // namespace aiverse::render::strata
