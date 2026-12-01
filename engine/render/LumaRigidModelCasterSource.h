// Exact retained rigid base-model triangles, not a collision proxy.
// The caller freezes the existing model LOD/pose/material selection and
// supplies the very same presentation world transform as its ModelDraw.
#pragma once
#include "engine/render/LumaSceneCasters.h"
#include "engine/render/Model.h"
#include "engine/render/MacroAnalytic.h"
#include <cmath>

namespace aiverse::render {
inline bool appendLumaRigidModelCasters(const Model& model,const mat4& world,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        std::optional<GeometryClipmapTileKey> fallbackTile={}) {
    if(limit>GiGpuBvh::kMaxPagedTriangles||out.size()>limit||
       model.bindWorld.size()!=model.nodes.size()||model.vertices.empty()||
       model.indices.empty()||!model.skins.empty()||!model.clips.empty()||
       !model.vb.valid()||!model.ib.valid())return false;
    // Do not guess missing cutout/graph/analytical fragment coverage or
    // expand alternate LOD meshes. Stage in a local vector so a bad last
    // primitive cannot publish an apparently complete prefix.
    std::vector<GeometryClipmapLumaSceneCaster> staged;
    const auto position=[](float3 p){
        return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&
               std::abs(p.x)<=50000000.f&&std::abs(p.y)<=50000000.f&&std::abs(p.z)<=50000000.f;
    };
    for(size_t n=0;n<model.nodes.size();++n){
        const auto& node=model.nodes[n];
        if(node.runtimeMutable||node.skin>=0)return false;
        if(node.mesh<0)continue;
        if(size_t(node.mesh)>=model.meshes.size())return false;
        const auto& mesh=model.meshes[size_t(node.mesh)];
        if(mesh.deformable)return false;
        const auto transform=world*model.bindWorld[n];
        for(const auto& prim:mesh.primitives){
            if(prim.material<0||size_t(prim.material)>=model.materials.size())return false;
            const auto& mat=model.materials[size_t(prim.material)];
            if(!mat.castShadow)continue;
            if(prim.morphTargets||!prim.jointPalette.empty()||mat.alpha!=AlphaMode::Opaque||
               mat.transparent||mat.shaderGraph||macro::analyticSurfaceEnabled(mat.macro)||
               macro::heightReliefProfileEnabled(mat.macro))return false;
            if(prim.indexCount%3||size_t(prim.firstIndex)>model.indices.size()||
               size_t(prim.indexCount)>model.indices.size()-prim.firstIndex||
               size_t(prim.indexCount/3)>limit-out.size()-staged.size())return false;
            for(size_t i=0;i<prim.indexCount;i+=3){
                float4 p[3]{};
                for(size_t k=0;k<3;++k){
                    const auto idx=model.indices[size_t(prim.firstIndex)+i+k];
                    if(idx>=model.vertices.size())return false;
                    const auto v=transform.transformPoint(model.vertices[idx].pos);
                    if(!position(v))return false;
                    p[k]={v.x,v.y,v.z,0.f};
                }
                // Direct visibility only. Do not invent indirect GI albedo.
                staged.push_back({{p[0],p[1],p[2],{}},fallbackTile});
            }
        }
    }
    out.insert(out.end(),staged.begin(),staged.end());
    return true;
}
} // namespace aiverse::render
