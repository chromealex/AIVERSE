// Explicit synchronous renderer ModelDraw caster source. Works with
// any ECS or presentation owner submitting retained rigid or CPU-posed models.
// No ECS mutation, second scene traversal, independent LOD or GPU mesh.
#pragma once
#include "engine/render/LumaRigidModelCasterSource.h"
#include "engine/render/Renderer3D.h"
#include "engine/render/ModelHostRigidLod.h"
#include <algorithm>

namespace aiverse::render {
namespace detail {
inline bool appendLumaModelDrawCastersImpl(const ModelDraw& d,bool modelLodEnabled,
        uint32_t visibilityMask,std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        bool allowDeformation=true,bool checkedCanopyAvailable=false,
        const gfx::Device* packedWindDevice=nullptr,std::vector<CheckedPackedWindRig>* packedWindReceipts=nullptr,
        const gfx::Device* nearestCutoutDevice=nullptr,std::vector<CheckedNearestCutout>* nearestCutoutReceipts=nullptr,
        LumaCasterInspectionBudget* inspection=nullptr,CheckedAlphaDrawSidecars* cpuAlpha=nullptr) {
    if(limit>GiGpuBvh::kMaxPagedTriangles||out.size()>limit)return false;
    const auto* model=d.model;
    // The existing Renderer3D does not register these draws as casters.
    if(!model||!model->vb.valid()||model->nodes.empty()||
       !(d.layers&visibilityMask)||(d.flags&kDrawNoCastShadow)||
       (d.flags&kDrawTransparent))return true;
    if(d.nodeMask&&(d.nodeMask->size()!=model->nodes.size()||d.persistentId||
       d.staticCache||(d.flags&kDrawStatic)))return true; // renderer rejects
    // Do not guess coverage for cutaway/fade, procedural vertex changes,
    // baked-only/compute-only deformation, material techniques, variants, custom
    // GPU indices or active independent LOD/cluster selection.
    // kDrawRtFoliage only classifies the hardware RT source; it does not
    // change the ordinary raster/CPU geometry selected for visibility.
    constexpr uint32_t admittedFlags=kDrawStatic|kDrawUnlit|kDrawNoReceiveShadow|kDrawKeepShadow|kDrawRtFoliage;
    if((d.flags&~admittedFlags)||!std::isfinite(d.tint.w)||d.tint.w<.99f||
       d.dissolve!=0.f||d.staticCache||
       d.vertexOverride.valid()||d.vertexOverrideCount||d.baked||
       d.variant>=0||!model->materialTechniques.bySource.empty()||model->bspVisibility||
       d.gpuIndexed.valid()||!d.gpuIndexedPrimitives.empty()||!d.gpuShadowPrimitives.empty()||
       (model->geometry&&(d.geometry.clusters||d.geometry.shadowClusters))||
       (d.nodeWorld&&d.nodeWorld->size()!=model->nodes.size())||
       (allowDeformation&&d.pose&&d.pose->size()!=model->nodes.size())||
       (d.materials&&d.materials->size()<model->materials.size())||
       model->vertices.empty()||model->indices.empty())return false;
    const auto& materials=d.materials?*d.materials:model->materials;
    const bool canopyAllowed=checkedCanopyAvailable&&!d.pose&&!d.nodeMaterial&&
        canonicalCanopyParamsValid(d.useVertexParameters?d.vertexParameters:float4{});
    if(d.useVertexParameters&&(!canopyAllowed||std::none_of(materials.begin(),materials.end(),
            [&](const Material& m){return canonicalTextureFreeMotion(m)||
                (packedWindDevice&&packedWindReceipts&&canonicalVertexMotionKind(m)==CanonicalVertexMotionKind::PackedWindRig);})))return false;
    if(d.hostSelectedRigidLod&&!hostRigidLodDrawAdmitted(d))return false;
    if(!d.hostSelectedRigidLod&&d.lodLevel>0)return false;
    if(modelLodEnabled&&!d.hostSelectedRigidLod)
        for(size_t n=0;n<model->nodes.size();++n){
            if(d.nodeMask&&!(*d.nodeMask)[n])continue;
            const int mesh=model->nodes[n].mesh;
            if(mesh<0)continue;
            if(size_t(mesh)>=model->meshes.size()||!model->meshes[size_t(mesh)].lods.empty())
                return false;
        }
    LumaRigidCasterDrawInputs inputs;
    inputs.nodeWorld=d.nodeWorld?std::span<const mat4>(*d.nodeWorld):std::span<const mat4>(model->bindWorld);
    inputs.materials=d.materials?std::span<const Material>(*d.materials):std::span<const Material>(model->materials);
    inputs.nodeMask=d.nodeMask;
    inputs.materialMask=d.materialMask;
    // Same live override condition as Renderer3D::drawModel.
    inputs.nodeMaterial=d.materials?d.nodeMaterial:nullptr;
    inputs.primitiveMaterialFilter=d.primitiveMaterialFilter;
    inputs.allowDeformation=allowDeformation;
    // Material/node overrides must remain frozen by the checked host.
    inputs.nearestCutoutDevice=nearestCutoutDevice;inputs.nearestCutoutReceipts=nearestCutoutReceipts;
    inputs.inspection=inspection;inputs.cpuAlpha=cpuAlpha;
    // Ray-only relief shares the ordinary rigid draw, not the independent
    // terrain/STRATA, GPU override, animated or unlit surface paths.
    inputs.macroReliefDrawEligible=cpuAlpha&&cpuAlpha->reliefVisibility&&
        !(d.flags&kDrawUnlit)&&!d.useVertexParameters&&d.maxVertexOffsetMetres==0.f&&d.tint.w==1.f;
    if(canopyAllowed){
        inputs.checkedCanopyParams=d.useVertexParameters?d.vertexParameters:float4{};
        inputs.packedWindDevice=packedWindDevice;inputs.packedWindReceipts=packedWindReceipts;
    }
    if(d.hostSelectedRigidLod)inputs.hostRigidLodLevel=d.lodLevel;
    if(allowDeformation&&d.pose)inputs.pose=*d.pose;
    return appendLumaRigidIndexedCasters(*model,d.world,model->vertices,
        [&](size_t,size_t,const Primitive& p)->std::span<const uint32_t>{
            if(size_t(p.firstIndex)>model->indices.size()||
               size_t(p.indexCount)>model->indices.size()-p.firstIndex)return {};
            return std::span<const uint32_t>(model->indices).subspan(p.firstIndex,p.indexCount);
        },out,limit,{},&inputs);
}

} // namespace detail

// Public native/legacy adapter has no UV-sidecar opt-in. It can only emit
// opaque geometry or the existing explicitly clipped nearest-mask route.
inline bool appendLumaModelDrawCasters(const ModelDraw& d,bool modelLodEnabled,
        uint32_t visibilityMask,std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        bool allowDeformation=true,bool checkedCanopyAvailable=false,
        const gfx::Device* packedWindDevice=nullptr,std::vector<CheckedPackedWindRig>* packedWindReceipts=nullptr,
        const gfx::Device* nearestCutoutDevice=nullptr,std::vector<CheckedNearestCutout>* nearestCutoutReceipts=nullptr,
        LumaCasterInspectionBudget* inspection=nullptr) {
    return detail::appendLumaModelDrawCastersImpl(d,modelLodEnabled,visibilityMask,out,limit,
        allowDeformation,checkedCanopyAvailable,packedWindDevice,packedWindReceipts,
        nearestCutoutDevice,nearestCutoutReceipts,inspection);
}

// Preserve the original strict rigid entry point.
inline bool appendLumaRigidDrawCasters(const ModelDraw& d,bool modelLodEnabled,
        uint32_t visibilityMask,std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit){
    return appendLumaModelDrawCasters(d,modelLodEnabled,visibilityMask,out,limit,false);
}

// Wrap ONLY the owner(s) not already represented by WorldScene, terrain,
// GeometryScene or another host roster. Invoke submit exactly once. Other
// existing packet taps remain chained and are restored even on exceptions.
// The caller certifies all relevant owners, freezes scene configuration
// through the masked publication/render barrier, and never retries submit
// merely because the caster capture refused. No borrowed draw pointer is
// kept after the synchronous callback.
template<class Submit>
bool captureLumaModelDraws(Renderer3D& renderer,Submit&& submit,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit,
        bool allowDeformation=true) {
    if(limit>GiGpuBvh::kMaxPagedTriangles||out.size()>limit){
        std::forward<Submit>(submit)();return false;
    }
    std::vector<GeometryClipmapLumaSceneCaster> staged;
    bool complete=true;
    Renderer3D::ModelPacketTap previous;
    previous=renderer.exchangeModelPacketTap([&](const ModelDraw& d){
        if(previous)previous(d);
        if(!complete)return;
        try{
            complete=appendLumaModelDrawCasters(d,renderer.modelLodEnabled(),
                                renderer.visibilityMask(),staged,limit-out.size(),allowDeformation);
        }catch(const std::exception&){complete=false;}
    });
    {
        struct Restore {
            Renderer3D& renderer;
            Renderer3D::ModelPacketTap& previous;
            ~Restore(){renderer.exchangeModelPacketTap(std::move(previous));}
        } restore{renderer,previous};
        std::forward<Submit>(submit)();
    }
    if(!complete)return false;
    out.insert(out.end(),staged.begin(),staged.end());
    return true;
}
template<class Submit>
bool captureLumaRigidModelDraws(Renderer3D& renderer,Submit&& submit,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit){
    return captureLumaModelDraws(renderer,std::forward<Submit>(submit),out,limit,false);
}
} // namespace aiverse::render
