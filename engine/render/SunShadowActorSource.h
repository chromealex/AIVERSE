// Generic finite-world actor draw admission. The host supplies the exact
// complete entity list; the renderer consumes the actual ModelDraw once.
#pragma once
#include "Renderer3D.h"
#include "SunShadowRigidPose.h"
#include <vector>

namespace aiverse::render {
struct SunVsmActorRoster {
    SunVsmWorldBounds domain{};
    std::vector<uint64_t> expected;
    std::vector<uint8_t> seen;
    std::vector<std::pair<uint64_t,uint32_t>> attachments;
    bool refused=false;
    bool begin(std::vector<uint64_t> ids,SunVsmWorldBounds bounds){
        refused=true;expected.clear();seen.clear();attachments.clear();
        if(!bounds.valid()||ids.size()>4096)return false;
        std::sort(ids.begin(),ids.end());
        if((!ids.empty()&&!ids.front())||std::adjacent_find(ids.begin(),ids.end())!=ids.end())return false;
        expected=std::move(ids);seen.assign(expected.size(),0);domain=bounds;refused=false;
        return true;
    }
    bool consume(uint64_t id,const SunVsmWorldBounds& actual){
        const auto i=std::lower_bound(expected.begin(),expected.end(),id);
        if(refused||i==expected.end()||*i!=id||
           !sunVsmPoseInsideEnvelope(actual,domain)){refused=true;return false;}
        auto& bit=seen[size_t(i-expected.begin())];
        if(bit){refused=true;return false;}
        bit=1;return true;
    }
    bool consumeAttachment(uint64_t parent,uint32_t slot,const SunVsmWorldBounds& actual){
        const auto i=std::lower_bound(expected.begin(),expected.end(),parent);
        if(refused||i==expected.end()||*i!=parent||!seen[size_t(i-expected.begin())]||
           !sunVsmPoseInsideEnvelope(actual,domain)||attachments.size()>=16384){
            refused=true;return false;
        }
        const auto key=std::pair{parent,slot};
        const auto a=std::lower_bound(attachments.begin(),attachments.end(),key);
        if(a!=attachments.end()&&*a==key){refused=true;return false;}
        attachments.insert(a,key);return true;
    }
    bool complete()const{
        return !refused&&std::all_of(seen.begin(),seen.end(),[](uint8_t b){return b==1;});
    }
};

// Exact rigid node pose (including a rigid articulated vehicle). No
// displacement, skin, morph, shader graph, alternate geometry or masks.
// Material overrides are checked for the actual referenced primitive.
inline bool sunVsmRigidActorDrawBounds(const ModelDraw& d,SunVsmWorldBounds& out){
    const auto* m=d.model;
    if(!m||!m->vb.valid()||!m->ib.valid()||!d.persistentId||
       !d.sunVsmSourceGeneration||d.tint.w!=1.f||d.dissolve!=0.f||
       (d.flags&~uint32_t(kDrawStatic))||d.baked||d.nodeMaterial||d.nodeMask||
       d.materialMask||d.primitiveMaterialFilter>=0||d.variant>=0||
       d.geometry.clusters||d.geometry.shadowClusters||d.geometry.occlusion||
       d.geometry.occluder||d.vertexOverride.valid()||d.vertexOverrideCount||
       d.useVertexParameters||d.maxVertexOffsetMetres!=0.f||d.hostSelectedRigidLod||
       d.lodLevel>0||d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||
       !d.gpuShadowPrimitives.empty()||m->batching.autoLod||
       !m->materialTechniques.bySource.empty()||m->order.size()!=m->nodes.size())return false;
    const auto& mats=d.materials&&d.materials->size()>=m->materials.size()?*d.materials:m->materials;
    std::vector<uint8_t> visited(m->nodes.size(),0);
    for(int i:m->order){
        if(i<0||size_t(i)>=m->nodes.size()||visited[size_t(i)]++)return false;
        const auto& node=m->nodes[size_t(i)];
        if(node.mesh<0)continue;
        if(size_t(node.mesh)>=m->meshes.size())return false;
        const auto& mesh=m->meshes[size_t(node.mesh)];
        if(!mesh.lods.empty()||mesh.deformable)return false;
        for(const auto& p:mesh.primitives){
            if(!p.indexCount||p.indexCount%3||!p.vertexCount||p.material<0||
               size_t(p.material)>=mats.size()||!p.variantMaterial.empty())return false;
            const auto& material=mats[size_t(p.material)];
            if(material.alpha!=AlphaMode::Opaque||material.transparent||
               material.shaderGraph||material.shading!=ShadingModel::Pbr||
               (material.macroParticleMix.material>=0&&material.macroParticleMix.fraction>0))
                return false;
        }
    }
    const auto& pose=d.nodeWorld?*d.nodeWorld:m->bindWorld;
    return sunVsmRigidPoseBounds(*m,d.world,pose,out);
}
} // namespace aiverse::render
