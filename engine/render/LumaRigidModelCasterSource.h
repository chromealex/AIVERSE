// Exact retained rigid base-model triangles, not a collision proxy.
// The caller freezes the existing model LOD/pose/material selection and
// supplies the very same presentation world transform as its ModelDraw.
#pragma once
#include "engine/render/LumaSceneCasters.h"
#include "engine/render/Model.h"
#include "engine/render/MacroAnalytic.h"
#include "engine/render/ModelCpuPosePrimitive.h"
#include "engine/render/ModelLodTransition.h"
#include "engine/render/ModelCanonicalVertexMotion.h"
#include "engine/render/ModelCheckedPackedWindRig.h"
#include "engine/render/ModelCheckedNearestCutout.h"
#include "engine/render/ModelCheckedAlphaDrawSidecars.h"
#include <optional>
#include <cmath>
#include <span>

namespace aiverse::render {
// Borrowed exact rigid draw selections. No pose/deformation is inferred.
// Null preserves the stricter static base-model/STRATA contract.
struct LumaRigidCasterDrawInputs {
    std::span<const mat4> nodeWorld;
    std::span<const Material> materials;
    const std::vector<uint8_t>* nodeMask=nullptr;
    const std::vector<uint8_t>* materialMask=nullptr;
    const std::vector<int>* nodeMaterial=nullptr;
    int primitiveMaterialFilter=-1;
    bool allowDeformation=false;
    std::span<const NodePose> pose;
    // Explicit rigid mesh selection only, validated by the draw adapter.
    int hostRigidLodLevel=-1;
    std::optional<float4> checkedCanopyParams; // shared rigid I.anim proof
    const gfx::Device* packedWindDevice=nullptr;
    std::vector<CheckedPackedWindRig>* packedWindReceipts=nullptr;
    const gfx::Device* nearestCutoutDevice=nullptr;
    std::vector<CheckedNearestCutout>* nearestCutoutReceipts=nullptr;
    LumaCasterInspectionBudget* inspection=nullptr;
    detail::CheckedAlphaDrawSidecars* cpuAlpha=nullptr; // only private diagnostic staging
    bool macroReliefDrawEligible=false; // actual retained ModelDraw policy, never a generic owner
};
// Resolve the actual submitted index stream without changing its selection.
// The ordinary model and portable STRATA alias both use this exact material,
// transform, budget and atomic append contract.
template<class ResolveIndices>
inline bool appendLumaRigidIndexedCasters(const Model& model,const mat4& world,
        std::span<const ModelVertex> vertices,ResolveIndices&& resolve,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        std::optional<GeometryClipmapTileKey> fallbackTile={},
        const LumaRigidCasterDrawInputs* draw=nullptr) {
    const bool posed=draw&&draw->allowDeformation;
    if(limit>GiGpuBvh::kMaxPagedTriangles||out.size()>limit||
       model.bindWorld.size()!=model.nodes.size()||vertices.empty()||
       (!posed&&!model.skins.empty())||(!draw&&!model.clips.empty())||
       !model.vb.valid()||!model.ib.valid())return false;
    const auto transforms=draw?draw->nodeWorld:std::span<const mat4>(model.bindWorld);
    const auto materials=draw?draw->materials:std::span<const Material>(model.materials);
    if(transforms.size()!=model.nodes.size()||materials.size()<model.materials.size()||
       (draw&&draw->nodeMask&&draw->nodeMask->size()!=model.nodes.size())||
       (posed&&!draw->pose.empty()&&draw->pose.size()!=model.nodes.size()))return false;
    // Do not guess missing cutout/graph/analytical fragment coverage or
    // expand alternate LOD meshes. Stage in a local vector so a bad last
    // primitive cannot publish an apparently complete prefix.
    std::vector<GeometryClipmapLumaSceneCaster> staged;
    std::vector<CheckedPackedWindRig> packedReceipts;
    std::vector<CheckedNearestCutout> cutoutReceipts;
    const auto position=[](float3 p){
        return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&
               std::abs(p.x)<=50000000.f&&std::abs(p.y)<=50000000.f&&std::abs(p.z)<=50000000.f;
    };
    for(size_t n=0;n<model.nodes.size();++n){
        const auto& node=model.nodes[n];
        if(draw&&draw->nodeMask&&!(*draw->nodeMask)[n])continue;
        if((!draw&&node.runtimeMutable)||(!posed&&node.skin>=0))return false;
        if(node.mesh<0)continue;
        if(size_t(node.mesh)>=model.meshes.size())return false;
        const int meshIndex=draw&&draw->hostRigidLodLevel>=0?
            forcedModelLod(node.mesh,model.meshes[size_t(node.mesh)].lods,draw->hostRigidLodLevel).mesh:node.mesh;
        if(meshIndex<0||size_t(meshIndex)>=model.meshes.size())return false;
        const auto& mesh=model.meshes[size_t(meshIndex)];
        if(draw&&draw->hostRigidLodLevel>=0&&(node.skin>=0||mesh.deformable))return false;
        if(mesh.deformable&&!posed)return false;
        const auto transform=world*transforms[n];
        for(size_t p=0;p<mesh.primitives.size();++p){
            const auto& prim=mesh.primitives[p];
            if(draw&&draw->primitiveMaterialFilter>=0&&prim.material!=draw->primitiveMaterialFilter)continue;
            if(draw&&draw->materialMask&&(prim.material<0||
               size_t(prim.material)>=draw->materialMask->size()||
               !(*draw->materialMask)[size_t(prim.material)]))continue;
            if(prim.material<0||size_t(prim.material)>=model.materials.size())return false;
            int material=prim.material;
            if(draw&&draw->nodeMaterial&&n<draw->nodeMaterial->size()&&
               (*draw->nodeMaterial)[n]>=0)material=(*draw->nodeMaterial)[n];
            if(size_t(material)>=materials.size())return false;
            const auto& mat=materials[size_t(material)];
            if(!mat.castShadow)continue;
            if(prim.indexCount%3)return false;
            if(!prim.indexCount)continue;
            const auto motion=canonicalVertexMotionKind(mat);
            const bool graphMotion=bool(mat.shaderGraph);
            if(graphMotion&&(!draw||!draw->checkedCanopyParams||motion==CanonicalVertexMotionKind::Unsupported||
               motion==CanonicalVertexMotionKind::None||
               node.skin>=0||mesh.deformable||prim.morphTargets||!prim.jointPalette.empty()||
               prim.lightmapUv||!draw->pose.empty()))return false;
            const bool relief=macro::analyticSurfaceEnabled(mat.macro)||macro::heightReliefProfileEnabled(mat.macro);
            std::optional<detail::CheckedGrainMaterial> rayGrain;
            std::optional<detail::CheckedReliefMaterial> rayRelief;
            if(relief){
                // Only an explicitly retained, rigid, planar chart.
                // No substitute for an active height/composite, alternate
                // LOD, skin, graph motion or alpha cutout.
                if(!draw||!draw->cpuAlpha||!draw->inspection||meshIndex!=node.mesh||
                   graphMotion||node.skin>=0||mesh.deformable||prim.morphTargets||
                   !prim.jointPalette.empty()||prim.lightmapUv||!draw->pose.empty()||fallbackTile)return false;
                if(macro::heightReliefMaterialEnabled(mat)){
                    if(!draw->macroReliefDrawEligible)return false;
                    rayRelief=draw->cpuAlpha->reliefMaterial(model,mat,*draw->inspection);
                    if(!rayRelief)return false;
                }else{
                    rayGrain=draw->cpuAlpha->grainMaterial(model,mat,*draw->inspection);
                    if(!rayGrain)return false;
                }
            }
            if(((!posed||(draw&&draw->hostRigidLodLevel>=0))&&(prim.morphTargets||!prim.jointPalette.empty()))||
               (mat.alpha!=AlphaMode::Opaque&&mat.alpha!=AlphaMode::Mask)||mat.transparent)return false;
            std::optional<CheckedNearestCutout> cutout;
            std::optional<detail::CheckedAlphaMaterial> rayAlpha;
            if(draw&&draw->cpuAlpha){
                if(!draw->inspection||!draw->inspection->add(prim.indexCount/3u)||
                   size_t(prim.indexCount/3)>limit-out.size()-staged.size())return false;
                if(mat.alpha==AlphaMode::Mask){
                    rayAlpha=draw->cpuAlpha->material(model,mat,*draw->inspection);
                    if(!rayAlpha)return false;
                }
            }else if(mat.alpha==AlphaMode::Mask){
                if(!draw||!draw->nearestCutoutDevice||!draw->nearestCutoutReceipts||!draw->inspection||
                   !draw->inspection->add(prim.indexCount/3u))return false;
                cutout=checkedNearestCutout(*draw->nearestCutoutDevice,model,mat);
                if(!cutout||!appendCheckedNearestCutoutReceipt(cutoutReceipts,*cutout))return false;
            }else if(size_t(prim.indexCount/3)>limit-out.size()-staged.size())return false;
            std::optional<CheckedPackedWindRig> packed;
            if(motion==CanonicalVertexMotionKind::PackedWindRig){
                if(!draw||!draw->packedWindDevice||!draw->packedWindReceipts)return false;
                packed=checkedPackedWindRig(*draw->packedWindDevice,model,mat);
                if(!packed||!appendCheckedPackedWindRigReceipt(packedReceipts,*packed))return false;
            }
            const std::span<const uint32_t> indices=resolve(size_t(meshIndex),p,prim);
            if(indices.size()!=prim.indexCount)return false;
            ModelCpuPosePrimitive deformation;
            if(posed&&!deformation.prepare(model,n,prim,transforms,draw->pose,world))return false;
            const auto normals=(rayGrain||rayRelief)?transform.normalMatrix():mat4::identity();
            for(size_t i=0;i<indices.size();i+=3){
                std::array<float4,3> p{};
                std::array<float2,3> uv{};
                std::array<float3,3> nrm{};
                for(size_t k=0;k<3;++k){
                    const auto idx=indices[i+k];
                    if(idx>=vertices.size()||(cutout&&!cutout->uv(vertices[idx],uv[k]))||
                       (rayAlpha&&!rayAlpha->vertex(vertices[idx],uv[k]))||
                       (rayGrain&&!rayGrain->vertex(vertices[idx],uv[k]))||
                       (rayRelief&&!rayRelief->vertex(vertices[idx],uv[k])))return false;
                    if(rayGrain||rayRelief){
                        const auto n=normals.transformDir(vertices[idx].nrm);
                        if(!macro::rayGrainFinite(n)||dot(n,n)<=1e-12f)return false;
                        nrm[k]=normalize(n);
                    }
                    float3 v;
                    if(packed){if(!packed->position(vertices[idx],transform,*draw->checkedCanopyParams,v))return false;}
                    else if(graphMotion){if(!canonicalVertexMotionPosition(motion,vertices[idx],transform,*draw->checkedCanopyParams,v))return false;}
                    else if(posed){if(!deformation.position(vertices[idx],idx,v))return false;}
                    else v=transform.transformPoint(vertices[idx].pos);
                    if(!position(v))return false;
                    p[k]={v.x,v.y,v.z,0.f};
                }
                // Direct visibility only. Do not invent indirect GI albedo.
                if(cutout){
                    if(!appendNearestCutoutTriangles(*cutout,p,uv,staged,limit-out.size(),*draw->inspection,fallbackTile))return false;
                }else {
                    staged.push_back({{p[0],p[1],p[2],{}},fallbackTile});
                    if(draw&&draw->cpuAlpha){
                        GiCpuAlphaTriangle cov;
                        if(rayAlpha){cov.image=rayAlpha->image;cov.uv=uv;cov.baseAlpha=rayAlpha->baseAlpha;cov.cutoff=rayAlpha->cutoff;}
                        if(rayGrain){
                            const auto& tri=staged.back().triangle;
                            if(draw->cpuAlpha->grainTriangles+draw->cpuAlpha->reliefTriangles>=GiCpuAlphaVisibility::kMaxGrainTriangles||
                               !macro::rayGrainChartValid(tri,uv,rayGrain->profile))return false;
                            const float3 a{p[0].x,p[0].y,p[0].z},b{p[1].x,p[1].y,p[1].z},c{p[2].x,p[2].y,p[2].z};
                            macro::RayGrainAxes axes;
                            if(!macro::prepareRayGrainAxes(b-a,c-a,uv,axes))return false;
                            for(auto n:nrm)if(dot(n,axes.n)<.999f)return false;
                            cov.image=GiCpuAlphaTriangle::Grain;cov.uv=uv;cov.grain=rayGrain->profile;
                            ++draw->cpuAlpha->grainTriangles;
                        }else if(rayRelief){
                            auto& sidecars=*draw->cpuAlpha;
                            if(sidecars.grainTriangles+sidecars.reliefTriangles>=GiCpuAlphaVisibility::kMaxGrainTriangles||
                               rayRelief->source>=sidecars.reliefReceipts.size())return false;
                            const auto& src=sidecars.reliefReceipts[rayRelief->source].receipt.source;
                            macro::RayGrainAxes axes;
                            if(!macro::rayReliefAxes(staged.back().triangle,uv,src,axes))return false;
                            for(auto n:nrm)if(dot(n,axes.n)<.999f)return false;
                            cov.image=GiCpuAlphaTriangle::Relief;cov.uv=uv;cov.reliefSource=rayRelief->source;
                            ++sidecars.reliefTriangles;
                        }
                        draw->cpuAlpha->coverage.push_back(cov);
                    }
                }
            }
        }
    }
    // Prepare ALL source receipt additions before committing the triangles.
    std::vector<CheckedPackedWindRig> nextPacked;
    std::vector<CheckedNearestCutout> nextCutout;
    if(!packedReceipts.empty()){
        nextPacked=*draw->packedWindReceipts;
        for(const auto& receipt:packedReceipts)
            if(!appendCheckedPackedWindRigReceipt(nextPacked,receipt))return false;
    }
    if(!cutoutReceipts.empty()){
        nextCutout=*draw->nearestCutoutReceipts;
        for(const auto& receipt:cutoutReceipts)
            if(!appendCheckedNearestCutoutReceipt(nextCutout,receipt))return false;
    }
    out.insert(out.end(),staged.begin(),staged.end());
    if(!packedReceipts.empty())draw->packedWindReceipts->swap(nextPacked);
    if(!cutoutReceipts.empty())draw->nearestCutoutReceipts->swap(nextCutout);
    return true;
}
inline bool appendLumaRigidModelCasters(const Model& model,const mat4& world,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        std::optional<GeometryClipmapTileKey> fallbackTile={}) {
    if(model.indices.empty())return false;
    return appendLumaRigidIndexedCasters(model,world,model.vertices,
        [&](size_t,size_t,const Primitive& prim)->std::span<const uint32_t>{
            if(size_t(prim.firstIndex)>model.indices.size()||
               size_t(prim.indexCount)>model.indices.size()-prim.firstIndex)return {};
            return std::span<const uint32_t>(model.indices).subspan(prim.firstIndex,prim.indexCount);
        },out,limit,fallbackTile);
}
} // namespace aiverse::render
