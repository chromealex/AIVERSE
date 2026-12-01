// Explicit Metal GPU caster candidate from actual indexed 60-byte vertex
// overrides. No new mesh, GPU buffer owner, readback or independent LOD.
// Caller owns candidate buffers and pipelines and keeps source resources
// frozen through the same submission. This is NOT a checked Luma publication:
// an encoded receipt alone cannot certify GPU status or native parity.
// A GPU consumer must require the complete bit and no error/unknown bits.
#pragma once
#include "GiGpuCasterRefitTopology.h"
#include "GiGpuCasterStatus.h"
#include "ModelCpuPosePrimitive.h"
#include "ModelVertexStreamOverride.h"
#include "MacroAnalytic.h"
#include "Renderer3D.h"

namespace aiverse::render {
struct GiGpuVertexCasterRange {
    const Model* model=nullptr; // borrowed until synchronous encoding
    gfx::BufferHandle vertices{},indices{};
    uint64_t frameSerial=0,fence=0,sceneToken=0,geometryRevision=0,materialRevision=0;
    uint32_t node=0,primitive=0,firstIndex=0,indexCount=0;
    uint32_t firstVertex=0,vertexCount=0,streamVertexCount=0;
    mat4 world{};
};
inline bool giGpuCasterBufferFits(const gfx::Device& dev,gfx::BufferHandle h,uint64_t bytes){
    gfx::BufferInfo info{};
    return h.valid()&&bytes&&dev.bufferInfo(h,info)&&bytes<=info.logicalBytes;
}
inline bool giGpuCasterRangeCurrent(const gfx::Device& dev,const GiGpuVertexCasterRange& r,uint64_t sceneToken){
    const auto* m=r.model;
    if(!m||!sceneToken||r.sceneToken!=sceneToken||!r.frameSerial||
       r.frameSerial!=dev.frameSerial()||!r.fence||r.fence!=dev.gpuSubmissionFence()||
       m->geometryRevision!=r.geometryRevision||m->materialRevision!=r.materialRevision||
       m->ib!=r.indices||r.vertices==r.indices||
       !m->skins.empty()||r.node>=m->nodes.size()||m->nodes[r.node].skin>=0||
       modelVertexOverrideStatus(*m,r.vertices,r.streamVertexCount)!=ModelVertexOverrideStatus::Ready||
       r.streamVertexCount>UINT32_MAX/15u||!modelCpuFiniteAffine(r.world))return false;
    const auto mesh=m->nodes[r.node].mesh;
    if(mesh<0||size_t(mesh)>=m->meshes.size()||r.primitive>=m->meshes[size_t(mesh)].primitives.size())
        return false;
    const auto& p=m->meshes[size_t(mesh)].primitives[r.primitive];
    return p.jointPalette.empty()&&r.firstIndex==p.firstIndex&&r.indexCount==p.indexCount&&
           r.firstVertex==p.firstVertex&&r.vertexCount==p.vertexCount&&r.indexCount&&
           !(r.indexCount%3)&&r.vertexCount&&uint64_t(r.firstVertex)+r.vertexCount<=r.streamVertexCount&&
           uint64_t(r.firstIndex)+r.indexCount<=UINT32_MAX&&
           giGpuCasterBufferFits(dev,r.vertices,uint64_t(r.streamVertexCount)*sizeof(ModelVertex))&&
           giGpuCasterBufferFits(dev,r.indices,(uint64_t(r.firstIndex)+r.indexCount)*sizeof(uint32_t));
}
// Call from the exact GPU override ModelDraw owner at the immutable draw
// barrier. Only non-skinned dedicated streams: raster does not apply its
// legacy morph shader to vertexOverride, but still skins skinned draws.
// Reject those until a producer supplies the final skinned stream.
inline bool appendGiGpuVertexOverrideCasters(const gfx::Device& dev,const ModelDraw& d,
        uint32_t visibilityMask,uint64_t sceneToken,
        std::vector<GiGpuVertexCasterRange>& out,size_t limit){
    if(!sceneToken||!dev.frameSerial()||!dev.gpuSubmissionFence()||
       dev.info().backend!=gfx::Backend::Metal||!dev.gpuHealthy()||
       !dev.supportsCompute()||!limit||limit>GiGpuBvh::kMaxPagedTriangles)return false;
    const auto* m=d.model;
    if(!m||!(d.layers&visibilityMask)||(d.flags&kDrawNoCastShadow)||
       (d.flags&kDrawTransparent))return true;
    constexpr uint32_t admittedFlags=kDrawUnlit|kDrawNoReceiveShadow|kDrawKeepShadow;
    if((d.flags&~admittedFlags)||!std::isfinite(d.tint.w)||d.tint.w<.99f||
       d.dissolve!=0.f||d.staticCache||d.useVertexParameters||d.baked||
       d.variant>=0||d.nodeMaterial||d.nodeMask||m->bspVisibility||
       !m->materialTechniques.bySource.empty()||!m->skins.empty()||
       d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||!d.gpuShadowPrimitives.empty()||
       (d.nodeWorld&&d.nodeWorld->size()!=m->nodes.size())||
       (d.materials&&d.materials->size()<m->materials.size())||
       m->bindWorld.size()!=m->nodes.size()||m->nodes.size()>65536||
       modelVertexOverrideStatus(*m,d.vertexOverride,d.vertexOverrideCount)!=ModelVertexOverrideStatus::Ready)
        return false;
    size_t used=0;
    for(const auto& r:out){
        if(!giGpuCasterRangeCurrent(dev,r,sceneToken)||r.indexCount/3>limit-used)return false;
        used+=r.indexCount/3;
    }
    const auto& transforms=d.nodeWorld?*d.nodeWorld:m->bindWorld;
    const auto& materials=d.materials?*d.materials:m->materials;
    std::vector<GiGpuVertexCasterRange> staged;
    try{
        for(size_t n=0;n<m->nodes.size();++n){
            const auto& node=m->nodes[n];
            if(node.skin>=0)return false;
            if(node.mesh<0)continue;
            if(size_t(node.mesh)>=m->meshes.size())return false;
            const auto& mesh=m->meshes[size_t(node.mesh)];
            const auto world=d.world*transforms[n];
            if(!modelCpuFiniteAffine(world))return false;
            for(size_t i=0;i<mesh.primitives.size();++i){
                const auto& p=mesh.primitives[i];
                if(d.primitiveMaterialFilter>=0&&p.material!=d.primitiveMaterialFilter)continue;
                if(d.materialMask&&(p.material<0||size_t(p.material)>=d.materialMask->size()||
                   !(*d.materialMask)[size_t(p.material)]))continue;
                if(p.material<0||size_t(p.material)>=materials.size())return false;
                const auto& mat=materials[size_t(p.material)];
                if(!mat.castShadow||!p.indexCount)continue;
                if(mat.alpha!=AlphaMode::Opaque||mat.transparent||mat.shaderGraph||
                   macro::analyticSurfaceEnabled(mat.macro)||macro::heightReliefProfileEnabled(mat.macro)||
                   p.indexCount/3>limit-used||i>UINT32_MAX)return false;
                GiGpuVertexCasterRange r;
                r.model=m;r.vertices=d.vertexOverride;r.indices=m->ib;
                r.frameSerial=dev.frameSerial();r.fence=dev.gpuSubmissionFence();r.sceneToken=sceneToken;
                r.geometryRevision=m->geometryRevision;r.materialRevision=m->materialRevision;
                r.node=uint32_t(n);r.primitive=uint32_t(i);
                r.firstIndex=p.firstIndex;r.indexCount=p.indexCount;
                r.firstVertex=p.firstVertex;r.vertexCount=p.vertexCount;r.streamVertexCount=d.vertexOverrideCount;
                r.world=world;
                if(!giGpuCasterRangeCurrent(dev,r,sceneToken))return false;
                used+=r.indexCount/3;staged.push_back(r);
            }
        }
        out.insert(out.end(),staged.begin(),staged.end());return true;
    }catch(const std::exception&){return false;}
}

struct alignas(16) GiGpuCasterExpandUniforms {
    mat4 world{};
    std::array<uint32_t,4> range{}; // first index, triangles, destination, stream vertices
    std::array<uint32_t,4> span{};  // primitive first vertex, vertex count
};
static_assert(sizeof(GiGpuCasterExpandUniforms)==96);
inline constexpr const char* kGiGpuCasterExpandMsl=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Tri { float4 a,b,c,albedo; };
struct Params { float4x4 world; uint4 range,span; };
kernel void cs_main(device Tri* tris [[buffer(0)]],device const uint* vertices [[buffer(1)]],
                    device const uint* indices [[buffer(2)]],device atomic_uint* status [[buffer(3)]],
                    constant Params& p [[buffer(8)]],uint id [[thread_position_in_grid]]){
    if(id>=p.range.y)return;
    float4 v[3];
    bool good=true;
    for(uint k=0;k<3;++k){
        uint index=indices[p.range.x+id*3u+k];
        if(index>=p.range.w||index<p.span.x||index-p.span.x>=p.span.y){good=false;break;}
        uint at=index*15u;
        float4 w=p.world*float4(as_type<float>(vertices[at]),as_type<float>(vertices[at+1]),as_type<float>(vertices[at+2]),1.f);
        if(!all(isfinite(w))||any(abs(w.xyz)>float3(50000000.f))){good=false;break;}
        v[k]=float4(w.xyz,0.f);
    }
    Tri result;
    result.albedo=float4(0.f);
    if(good){result.a=v[0];result.b=v[1];result.c=v[2];}
    else{
        atomic_fetch_or_explicit(status,1u,memory_order_relaxed);
        result.a=result.b=result.c=float4(0.f);
    }
    tris[p.range.z+id]=result;
}
)MSL";
inline constexpr const char* kGiGpuCasterRefitMsl=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Tri { float4 a,b,c,albedo; };
struct Node { float4 lo,hi; uint4 meta; };
kernel void cs_main(device const Tri* tris [[buffer(0)]],device Node* nodes [[buffer(1)]],
                    device atomic_uint* status [[buffer(2)]],
                    constant uint4& range [[buffer(8)]],uint id [[thread_position_in_grid]]){
    if(id>=range.y)return;
    uint index=range.x+id;
    Node node=nodes[index];
    float3 lo,hi;
    if(node.meta.w){
        lo=hi=tris[node.meta.z].a.xyz;
        for(uint k=0;k<node.meta.w;++k){
            Tri t=tris[node.meta.z+k];
            lo=min(lo,min(t.a.xyz,min(t.b.xyz,t.c.xyz)));
            hi=max(hi,max(t.a.xyz,max(t.b.xyz,t.c.xyz)));
        }
    }else{
        lo=min(nodes[node.meta.x].lo.xyz,nodes[node.meta.y].lo.xyz);
        hi=max(nodes[node.meta.x].hi.xyz,nodes[node.meta.y].hi.xyz);
    }
    node.lo=float4(lo,0.f);node.hi=float4(hi,0.f);nodes[index]=node;
    // The root is dispatched last, after all expansion/refit encoders.
    if(index==0u)atomic_fetch_or_explicit(status,0x80000000u,memory_order_relaxed);
}
)MSL";
struct GiGpuCasterCandidateBuffers {gfx::BufferHandle triangles{},nodes{},status{};};
struct GiGpuCasterCandidateReceipt {
    uint64_t frameSerial=0,fence=0,sceneToken=0,geometryRevision=0;
    uint32_t triangles=0,nodes=0;
    GiGpuCasterCandidateBuffers buffers{};
    bool encoded=false; // NOT accepted for shading or proven complete
};
// Caller supplies a private, fenced inactive candidate. It must not be a
// live lighting packet; on failure even partial writes remain quarantined
// by the caller's current submission fence. Both kernels are supplied by
// the same device, compiled from the constants above.
inline bool encodeGiGpuCasterCandidateMetal(gfx::Device& dev,
        gfx::ComputeHandle expand,gfx::ComputeHandle refit,
        std::span<const GiGpuBvhTri> prefix,std::span<const GiGpuVertexCasterRange> ranges,
        uint64_t sceneToken,uint64_t revision,GiGpuCasterCandidateBuffers buffers,
        GiGpuCasterCandidateReceipt& receipt){
    receipt={};
    const auto fence=dev.gpuSubmissionFence(),frame=dev.frameSerial();
    if(dev.info().backend!=gfx::Backend::Metal||!dev.gpuHealthy()||!dev.supportsCompute()||
       !dev.canUpdateSharedBuffers()||!fence||!frame||!sceneToken||!revision||
       !expand.valid()||!refit.valid()||expand==refit||ranges.empty()||
       prefix.size()>GiGpuBvh::kMaxPagedTriangles||ranges.size()>GiGpuBvh::kMaxPagedTriangles||
       buffers.triangles==buffers.nodes||buffers.triangles==buffers.status||
       buffers.nodes==buffers.status)return false;
    size_t total=prefix.size();
    for(const auto& t:prefix)if(!giGpuCasterTriangleFinite(t))return false;
    for(const auto& r:ranges){
        if(!giGpuCasterRangeCurrent(dev,r,sceneToken)||r.indexCount/3>GiGpuBvh::kMaxPagedTriangles-total)
            return false;
        for(auto source:{r.vertices,r.indices,r.model->vb})
            if(source==buffers.triangles||source==buffers.nodes||source==buffers.status)return false;
        total+=r.indexCount/3;
    }
    GiGpuCasterRefitTopology topology;
    if(!makeGiGpuCasterRefitTopology(total,topology)||
       !giGpuCasterBufferFits(dev,buffers.triangles,total*sizeof(GiGpuBvhTri))||
       !giGpuCasterBufferFits(dev,buffers.nodes,topology.nodes.size()*sizeof(GiGpuBvhNode))||
       !giGpuCasterBufferFits(dev,buffers.status,sizeof(uint32_t)))return false;
    const uint32_t zero=0;
    if(!dev.updateStorageBufferChecked(buffers.status,&zero,sizeof(zero))||
       (!prefix.empty()&&!dev.updateStorageBufferChecked(buffers.triangles,prefix.data(),prefix.size_bytes()))||
       !dev.updateStorageBufferChecked(buffers.nodes,topology.nodes.data(),
                                       topology.nodes.size()*sizeof(GiGpuBvhNode)))return false;
    uint32_t offset=uint32_t(prefix.size());
    for(const auto& r:ranges){
        GiGpuCasterExpandUniforms u;u.world=r.world;
        u.range={r.firstIndex,r.indexCount/3,offset,r.streamVertexCount};
        u.span={r.firstVertex,r.vertexCount,0,0};
        if(!dev.beginCompute(expand))return false;
        dev.setComputeBuffer(0,buffers.triangles);dev.setComputeBuffer(1,r.vertices);
        dev.setComputeBuffer(2,r.indices);dev.setComputeBuffer(3,buffers.status);
        dev.setComputeUniforms(&u,sizeof(u));
        const bool ok=dev.dispatchChecked(u.range[1]);dev.endCompute();
        if(!ok||!dev.gpuHealthy())return false;
        offset+=u.range[1];
    }
    // Every level is a separate ordered compute encoder. Children have
    // completed their bounds before parents consume those same GPU nodes.
    for(auto level=topology.levels.rbegin();level!=topology.levels.rend();++level){
        std::array<uint32_t,4> u{level->first,level->count,0,0};
        if(!dev.beginCompute(refit))return false;
        dev.setComputeBuffer(0,buffers.triangles);dev.setComputeBuffer(1,buffers.nodes);
        dev.setComputeBuffer(2,buffers.status);
        dev.setComputeUniforms(u.data(),sizeof(u));
        const bool ok=dev.dispatchChecked(level->count);dev.endCompute();
        if(!ok||!dev.gpuHealthy())return false;
    }
    receipt={frame,fence,sceneToken,revision,uint32_t(total),uint32_t(topology.nodes.size()),buffers,true};
    return true;
}
} // namespace aiverse::render
