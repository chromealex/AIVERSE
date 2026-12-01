// Complete off-camera STRATA visibility frontier (Metal diagnostic).
// Explicit one-rigid-primitive source, same current pooled vertex/index bytes.
// No CPU selected-index readback, duplicate mesh, or live Luma publication.
#pragma once
#include "StrataGpuCulling.h"
#include "GiGpuCasterRefitTopology.h"
#include "GiGpuCasterStatus.h"
#include "MacroAnalytic.h"
#include "ModelCpuPosePrimitive.h"
#include <array>
#include <limits>

namespace aiverse::render::strata {
inline constexpr uint32_t kGpuCasterFrontierMaxClusters=2048;
struct alignas(16) GpuCasterFrontierUniforms {
    mat4 world{};
    std::array<uint32_t,4> range{}; // cluster cap, destination first, reserved triangles, instance token
    std::array<uint32_t,4> identity{}; // primitive ordinal, material, global node base, node count
    std::array<uint32_t,4> indices{}; // absolute primitive sidecar first, count, pooled base vertex, vertex span first
    std::array<uint32_t,4> vertices{}; // primitive vertex count, reserved
};
static_assert(sizeof(GpuCasterFrontierUniforms)==128);

// Borrowed only inside the same source/device/submission barrier.
// The private receipt can only be obtained from the exact complete selector.
class GpuCasterFrontier {
public:
    bool valid()const noexcept{return owner_&&source_&&metadataOwner_&&asset_&&stamp_.valid()&&selection_.valid();}
    uint32_t reservedTriangles()const noexcept{return uniforms_.range[2];}
    uint64_t sceneToken()const noexcept{return stamp_.scene;}
private:
    friend bool prepareGpuCasterFrontier(gfx::Device&,GpuClusterCulling&,const GpuMetadataScene&,
        const std::string&,const Model&,const ModelAsset&,uint32_t,const mat4&,
        const GpuPassConfig&,uint32_t,uint32_t,uint64_t,uint64_t,GpuCasterFrontier&);
    friend bool encodeGpuCasterFrontierMetal(gfx::Device&,gfx::ComputeHandle,gfx::ComputeHandle,
        const GpuCasterFrontier&,uint64_t,uint64_t,gfx::BufferHandle,gfx::BufferHandle,uint32_t,uint32_t);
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
    if(dev.info().backend!=gfx::Backend::Metal||!dev.gpuHealthy()||!dev.supportsCompute()||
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

// The existing selector guarantees one traversal of a validated immutable
// hierarchy. Validate its exact output counters, primitive/range identity,
// and aggregate count before the parallel triangle expansion. Prefix offsets
// live in the selector's dedicated scratch, not the raster command stream.
inline constexpr const char* kGpuCasterFrontierScanMsl=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Selected { uint token,first,count,material,node,primitive,local,reserved; };
struct Params { float4x4 world; uint4 range,identity,indices,vertices; };
kernel void cs_main(device const Selected* selected [[buffer(0)]],
    device const uint* counters [[buffer(1)]],device uint* offsets [[buffer(2)]],
    device atomic_uint* status [[buffer(3)]],constant Params& p [[buffer(8)]],
    uint id [[thread_position_in_grid]]){
    if(id!=0u)return;
    offsets[0]=0u;
    uint count=counters[0],sum=0u;
    if(counters[1]!=0u||counters[3]!=0u||count==0u||count>p.range.x){
        atomic_fetch_or_explicit(status,1u,memory_order_relaxed);return;
    }
    for(uint i=0u;i<count;++i){
        Selected s=selected[i];
        if(s.token!=p.range.w||s.primitive!=p.identity.x||s.material!=p.identity.y||
           s.node<p.identity.z||s.node-p.identity.z>=p.identity.w||
           s.reserved!=0u||s.count==0u||s.count%3u!=0u||
           s.local>=p.indices.y||s.count>p.indices.y-s.local||
           s.first!=p.indices.x+s.local||s.count/3u>p.range.z-sum){
            atomic_fetch_or_explicit(status,1u,memory_order_relaxed);return;
        }
        sum+=s.count/3u;offsets[i+1u]=sum;
    }
}
)MSL";
inline constexpr const char* kGpuCasterFrontierExpandMsl=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Selected { uint token,first,count,material,node,primitive,local,reserved; };
struct Tri { float4 a,b,c,albedo; };
struct Params { float4x4 world; uint4 range,identity,indices,vertices; };
kernel void cs_main(device Tri* tris [[buffer(0)]],device const uint* pool [[buffer(1)]],
    device const Selected* selected [[buffer(2)]],device const uint* counters [[buffer(3)]],
    device const uint* offsets [[buffer(4)]],device atomic_uint* status [[buffer(5)]],
    constant Params& p [[buffer(8)]],uint id [[thread_position_in_grid]]){
    if(id>=p.range.z)return;
    Tri t;t.a=t.b=t.c=t.albedo=float4(0.f);
    // Every reserved slot gets initialized even if scan failed. Degenerate
    // padding never intersects a ray; the caller must still gate refit/rays
    // on the shared exact complete/error status. No invented casters.
    if(atomic_load_explicit(status,memory_order_relaxed)==0u){
        uint count=counters[0];
        if(count>0u&&count<=p.range.x&&id<offsets[count]){
            uint lo=0u,hi=count;
            while(lo+1u<hi){uint mid=lo+(hi-lo)/2u;if(offsets[mid]<=id)lo=mid;else hi=mid;}
            Selected s=selected[lo];
            uint first=s.first+(id-offsets[lo])*3u;
            float4 v[3];bool good=true;
            for(uint k=0u;k<3u;++k){
                uint index=pool[first+k];
                if(index<p.indices.w||index-p.indices.w>=p.vertices.x){good=false;break;}
                uint at=(p.indices.z+index)*15u;
                float4 w=p.world*float4(as_type<float>(pool[at]),as_type<float>(pool[at+1u]),
                                      as_type<float>(pool[at+2u]),1.f);
                if(!all(isfinite(w))||any(abs(w.xyz)>float3(50000000.f))){good=false;break;}
                v[k]=float4(w.xyz,0.f);
            }
            if(good){t.a=v[0];t.b=v[1];t.c=v[2];}
            else atomic_fetch_or_explicit(status,1u,memory_order_relaxed);
        }
    }
    tris[p.range.y+id]=t;
}
)MSL";

// Standalone candidate stage: caller owns private destination buffers, the
// trusted scan/expand pipelines, and initializes status exactly once before
// ALL caster expansions. On refusal/partial encoding quarantine by fence.
// This does NOT set the complete bit, build/refit the BVH or publish to Luma.
inline bool encodeGpuCasterFrontierMetal(gfx::Device& dev,gfx::ComputeHandle scan,
        gfx::ComputeHandle expand,const GpuCasterFrontier& frontier,uint64_t sceneToken,
        uint64_t revision,gfx::BufferHandle triangles,gfx::BufferHandle status,
        uint32_t firstTriangle,uint32_t totalTriangles){
    if(!frontier.valid()||!dev.gpuHealthy()||!dev.canUpdateSharedBuffers()||
       !frontier.stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),sceneToken,revision)||
       !frontier.owner_->ownsCompleteCasterFrontier(dev,frontier.selection_)||
       !scan.valid()||!expand.valid()||scan==expand||triangles==status||
       !totalTriangles||totalTriangles>GiGpuBvh::kMaxPagedTriangles||
       firstTriangle>totalTriangles||frontier.reservedTriangles()>totalTriangles-firstTriangle)return false;
    const auto& m=*frontier.source_;
    if(m.geometryRevision!=frontier.geometryRevision_||m.materialRevision!=frontier.materialRevision_||
       m.vb!=frontier.pool_||m.ib!=frontier.pool_||m.gpuBaseVertex!=frontier.uniforms_.indices[2]||
       frontier.metadataOwner_->findCasterMetadata(frontier.key_,m,*frontier.asset_)!=frontier.metadata_)return false;
    const auto& s=frontier.selection_;
    for(auto h:{frontier.pool_,frontier.metadata_,s.ranges,s.counters,s.casterOffsets})
        if(h==triangles||h==status)return false;
    if(!gpuCasterFrontierBufferFits(dev,triangles,uint64_t(totalTriangles)*sizeof(GiGpuBvhTri))||
       !gpuCasterFrontierBufferFits(dev,status,sizeof(uint32_t))||
       !gpuCasterFrontierBufferFits(dev,s.ranges,uint64_t(s.capacity)*sizeof(GpuSelectedCluster))||
       !gpuCasterFrontierBufferFits(dev,s.counters,sizeof(GpuSelectionCounters))||
       !gpuCasterFrontierBufferFits(dev,s.casterOffsets,(uint64_t(s.capacity)+1)*sizeof(uint32_t)))return false;
    auto u=frontier.uniforms_;u.range[1]=firstTriangle;
    if(!dev.beginCompute(scan))return false;
    dev.setComputeBuffer(0,s.ranges);dev.setComputeBuffer(1,s.counters);
    dev.setComputeBuffer(2,s.casterOffsets);dev.setComputeBuffer(3,status);
    dev.setComputeUniforms(&u,sizeof(u));
    const bool scanned=dev.dispatchChecked(1);dev.endCompute();
    if(!scanned||!dev.gpuHealthy())return false;
    if(!dev.beginCompute(expand))return false;
    dev.setComputeBuffer(0,triangles);dev.setComputeBuffer(1,frontier.pool_);
    dev.setComputeBuffer(2,s.ranges);dev.setComputeBuffer(3,s.counters);
    dev.setComputeBuffer(4,s.casterOffsets);dev.setComputeBuffer(5,status);
    dev.setComputeUniforms(&u,sizeof(u));
    const bool encoded=dev.dispatchChecked(u.range[2]);dev.endCompute();
    return encoded&&dev.gpuHealthy();
}
} // namespace aiverse::render::strata
