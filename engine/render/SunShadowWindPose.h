// Checked immutable packed WindRig source for finite VSM owners.
// Existing WindRig graph and Model upload remain authoritative.
#pragma once
#include "ModelCheckedPackedWindRig.h"
#include "ModelHostRigidLod.h"
#include <array>
#include "SunShadowProjection.h"
#include <atomic>
#include <limits>

namespace nemi::render {
// The most that this wind moves a vertex of a rig whose shortest part has minLength metres. False if it is not known.
bool sunVsmPackedWindLocalOffset(float4 anim,float minLength,float& out)noexcept;
// Metres of the shortest part, rounded down; 0 if a part hangs on one that is not there.
float sunVsmShortestPart(const CheckedPackedWindRig& rig);
inline uint64_t nextSunVsmWindPublication()noexcept{
    static std::atomic<uint64_t> next{1};
    auto n=next.load(std::memory_order_relaxed);
    while(n!=std::numeric_limits<uint64_t>::max()){
        if(next.compare_exchange_weak(n,n+1,std::memory_order_relaxed))return n;
    }
    return 0;
}
// Deliberately narrow original single-node geometry. Prepared immediately
// after the owner's checked retained-geometry upload, not on camera pan.
// No second skin/wind evaluation or additional GPU allocations.
struct SunVsmPackedWindSource {
    CheckedPackedWindRig rig;
    const gfx::Device* device=nullptr;
    gfx::BufferHandle vb{},ib{};
    uint64_t generation=0;
    float minLength=0;
    // Exact original mesh and indexed bounds for each authored tier.
    std::array<int,3> meshes{{-1,-1,-1}};
    std::array<SunVsmWorldBounds,3> local{};
    size_t levels=0;
    bool current(const gfx::Device& dev,const Model& model)const noexcept{
        return generation&&device==&dev&&dev.gpuHealthy()&&rig.model==&model&&vb==model.vb&&ib==model.ib&&
            !model.geometryPoolPage&&!model.gpuBaseVertex&&!model.gpuFirstIndex&&
            !model.geometry&&!model.bspVisibility&&!model.hasPortableImageAlias()&&rig.current(dev);
    }
    bool bounds(int level,int mesh,float4 anim,SunVsmWorldBounds& out)const noexcept{
        float d=0;
        if(!generation||level<0||size_t(level)>=levels||size_t(level)>=local.size()||
           mesh<0||meshes[size_t(level)]!=mesh||!local[size_t(level)].valid()||
           !sunVsmPackedWindLocalOffset(anim,minLength,d))return false;
        const auto& box=local[size_t(level)];
        const float3 margin{d,d,d};
        const SunVsmWorldBounds b{box.lo-margin,box.hi+margin};
        if(!b.valid())return false;
        out=b;return true;
    }
};
inline std::optional<SunVsmPackedWindSource> prepareSunVsmPackedWindSource(
        const gfx::Device& dev,const Model& model){
    if(!model.vb.valid()||!model.ib.valid()||!model.geometryRevision||!model.materialRevision||
       model.geometryPoolPage||model.gpuBaseVertex||model.gpuFirstIndex||
       model.geometry||model.bspVisibility||model.hasPortableImageAlias()||
       model.nodes.size()!=1||model.bindWorld.size()!=1||model.nodes[0].skin>=0||
       model.nodes[0].mesh<0||size_t(model.nodes[0].mesh)>=model.meshes.size()||
       !model.skins.empty()||model.vertices.empty()||model.indices.empty()||
       model.indices.size()>2000000||model.vertices.size()>2000000)return {};
    const mat4 identity{};
    for(int i=0;i<16;++i)if(model.bindWorld[0].m[i]!=identity.m[i])return {};
    const auto& node=model.nodes[0];
    const auto& base=model.meshes[size_t(node.mesh)];
    if(base.lods.size()>2)return {};
    SunVsmPackedWindSource out;
    out.levels=base.lods.size()+1;
    out.device=&dev;out.vb=model.vb;out.ib=model.ib;
    gfx::BufferInfo vb{},ib{};
    if(!dev.bufferInfo(out.vb,vb)||!dev.bufferInfo(out.ib,ib)||
       uint64_t(model.vertices.size())*sizeof(ModelVertex)>vb.logicalBytes||
       uint64_t(model.indices.size())*sizeof(uint32_t)>ib.logicalBytes)return {};
    size_t indexWork=0;
    for(size_t level=0;level<out.levels;++level){
      const int selected=hostRigidLodMesh(model,node,int(level));
      if(selected<0)return {};
      for(size_t old=0;old<level;++old)if(out.meshes[old]==selected)return {};
      out.meshes[level]=selected;
      const auto& mesh=model.meshes[size_t(selected)];
      if(mesh.deformable||mesh.primitives.empty()||mesh.primitives.size()>16)return {};
      SunVsmWorldBounds local{{1e30f,1e30f,1e30f},{-1e30f,-1e30f,-1e30f}};
      const auto workBefore=indexWork;
      for(const auto& p:mesh.primitives){
        if(!p.indexCount)continue;
        if(p.indexCount%3||p.material<0||size_t(p.material)>=model.materials.size()||
           p.morphTargets||!p.jointPalette.empty()||!p.vertexCount||
           uint64_t(p.firstVertex)+p.vertexCount>model.vertices.size()||
           uint64_t(p.firstIndex)+p.indexCount>model.indices.size()||
           p.indexCount>2000000-indexWork)return {};
        const auto& material=model.materials[size_t(p.material)];
        if(material.shading!=ShadingModel::Pbr||material.vertexColors||material.transparent||
           (material.alpha!=AlphaMode::Opaque&&material.alpha!=AlphaMode::Mask))return {};
        const auto rig=checkedPackedWindRig(dev,model,material);
        if(!rig)return {};
        if(out.rig.model&&!out.rig.same(*rig))return {};
        if(!out.rig.model)out.rig=*rig;
        if(!checkedVertexBox(CheckedVertices::Parts,model.vertices,std::span(model.indices).subspan(p.firstIndex,p.indexCount),p,
                kSunVsmFiniteWorldLimit,rig->movers({}),local.lo,local.hi))return {};
        indexWork+=p.indexCount;
      }
      if(indexWork==workBefore||!local.valid())return {};
      out.local[level]=local;
    }
    if(!indexWork||!out.rig.model)return {};
    out.minLength=sunVsmShortestPart(out.rig);
    if(out.minLength<=0)return {};
    out.generation=nextSunVsmWindPublication();
    if(!out.current(dev,model))return {};
    return out;
}
} // namespace nemi::render
