// Provenance of submitted model primitives (Renderer3DSubmissionLog.h).
#include "Renderer3D.h"
#include <utility>
#include <vector>

namespace aiverse::render {

namespace {
// Freeze exactly the sampled Mask state of the actual selected
// Renderer3D material, with no borrowed Material pointers in provenance.
void fillModelMaskProvenance(
        Renderer3D::ModelViewPrimitive& result,
        const Model& model,const Material& material) {
    result.maskedMaterial=material.alpha==AlphaMode::Mask;
    if(!result.maskedMaterial)return;
    result.maskBaseTexture=resolvedMaterialTexture(model,material,&Material::baseTex);
    result.maskAlpha=material.baseColor.w;
    result.maskCutoff=material.alphaCutoff;
    result.maskUvOffset=material.uvOffset;
    result.maskUvScale=material.uvScale;
    result.maskUvRotation=material.uvRotation;
    result.maskVertexColors=material.vertexColors;
}
} // namespace

void ModelSubmissionLog::track(std::span<const Model* const> models) noexcept {
    trackedModelCount_=0;
    for(auto& model:trackedModels_)model=nullptr;
    modelSubmitted_.clear();
    modelSubmissionTruncated_=
        modelDrawInvocation_!=0 || modelSubmissionMainEncoded_ ||
        models.empty() || models.size()>trackedModels_.size();
    if(modelSubmissionTruncated_)return;
    for(const auto* model:models) {
        if(!model) {
            modelSubmissionTruncated_=true;
            return;
        }
        for(std::size_t i=0;i<trackedModelCount_;++i)
            if(trackedModels_[i]==model) {
                modelSubmissionTruncated_=true;
                return;
            }
        trackedModels_[trackedModelCount_++]=model;
    }
}

// A view records the primitives it selected and the commands it actually encoded.
// Both snapshots expire with the submission queue at beginScene.
// GPU-TWIN: exempt — optional command diagnostics and sparse cache ownership.
// SIMD: exempt — per-draw metadata and resource lifetime checks.
Renderer3D::ModelViewProvenance ModelSubmissionLog::viewProvenance(const Renderer3D& r,
        const Model& source) const {
    ModelViewProvenance snapshot;
    snapshot.frameSerial=r.dev_?r.dev_->frameSerial():0;
    snapshot.complete=snapshot.frameSerial!=0;
    for(const auto& it:r.modelItems_) {
        if(it.model!=&source)continue;
        snapshot.hasModel=true;
        // Provenance is built from Renderer3D's own selected ModelItems,
        // after its actual per-node LOD/culling/material batching choices,
        // not from a duplicate simulation of those algorithms.
        const bool candidate=it.inView && it.tint.w>0.f &&
                             it.shadowRole!=2 && it.materialRole!=1;
        if(!candidate)continue;
        ModelViewPrimitive primitive;
        primitive.model=&source;
        primitive.nodeIndex=it.nodeIndex;
        primitive.meshIndex=it.meshIndex;
        primitive.drawInvocation=it.drawInvocation;
        primitive.primitiveIndex=it.primitiveIndex;
        primitive.firstIndex=it.firstIndex;
        primitive.indexCount=it.indexCount;
        primitive.vertexOverride=it.vertexOverride;
        primitive.vertexOverrideCount=it.vertexOverrideCount;
        primitive.visible=it.inView;
        primitive.colourCandidate=candidate;
        primitive.gpuLodConditional=it.gpuLodAvailable;
        primitive.lodFade=it.lodThreshold<1.f || it.lodInvert;
        primitive.alternativeMeshLod=
            it.nodeIndex>=source.nodes.size() ||
            source.nodes[it.nodeIndex].mesh!=int(it.meshIndex);
        primitive.batched=it.materialRole!=0 ||
                          it.primitiveIndex==UINT32_MAX;
        primitive.skinning=it.joints>=0;
        primitive.baked=it.baked;
        primitive.shaderVertexOffset=it.displacedVertexSource;
        primitive.translucent=alphaBlended(it.mat->alpha) ||
            it.mat->transparent || it.tint.w<0.99f ||
            (it.flags & kDrawTransparent) != 0;
        primitive.customGpuStream=it.vertexOverride.valid();
        fillModelMaskProvenance(primitive,*it.model,*it.mat);
        primitive.world=it.world;
        if(primitive.gpuLodConditional || primitive.lodFade ||
           primitive.alternativeMeshLod || primitive.batched ||
           primitive.shaderVertexOffset || primitive.baked ||
           primitive.translucent)
            snapshot.complete=false;
        snapshot.primitives.push_back(primitive);
    }
    if(snapshot.primitives.empty())snapshot.complete=false;
    return snapshot;
}

Renderer3D::ModelSubmissionProvenance ModelSubmissionLog::provenance(const Renderer3D& r,
        const Model& source) const {
    ModelSubmissionProvenance result;
    result.frameSerial=r.dev_?r.dev_->frameSerial():0;
    bool tracked=false;
    for(std::size_t i=0;i<trackedModelCount_;++i)
        tracked |= trackedModels_[i]==&source;
    if(!tracked || !result.frameSerial)return result;
    result.mainPassEncoded=modelSubmissionMainEncoded_;
    result.truncated=modelSubmissionTruncated_;
    for(const auto& command:modelSubmitted_)
        if(command.source.model==&source)
            result.commands.push_back(command);
    return result;
}

void ModelSubmissionLog::record(Renderer3D& r,
        const ModelItem& it,int phase,ModelSubmissionKind kind,
        gfx::PipelineHandle pipeline) {
    bool tracked=false;
    for(std::size_t i=0;i<trackedModelCount_;++i)
        tracked |= trackedModels_[i]==it.model;
    if(!tracked || !r.geometryMainView_ ||
       (phase!=1 && phase!=2 && phase!=4))return;
    if(modelSubmitted_.size()>=4096u) {
        modelSubmissionTruncated_=true;
        return;
    }
    ModelSubmittedPrimitive out;
    auto& p=out.source;
    p.model=it.model;
    p.nodeIndex=it.nodeIndex;
    p.meshIndex=it.meshIndex;
    p.primitiveIndex=it.primitiveIndex;
    p.drawInvocation=it.drawInvocation;
    p.firstIndex=it.firstIndex;
    p.indexCount=it.indexCount;
    p.vertexOverride=it.vertexOverride;
    p.vertexOverrideCount=it.vertexOverrideCount;
    p.visible=it.inView;
    p.colourCandidate=phase==1 && it.inView;
    p.gpuLodConditional=it.gpuLodAvailable;
    p.lodFade=it.lodThreshold<1.f || it.lodInvert;
    p.alternativeMeshLod=
        it.nodeIndex>=it.model->nodes.size() ||
        it.model->nodes[it.nodeIndex].mesh!=int(it.meshIndex);
    p.batched=it.materialRole!=0 || it.primitiveIndex==UINT32_MAX;
    p.skinning=it.joints>=0;
    p.baked=it.baked;
    p.shaderVertexOffset=it.displacedVertexSource;
    p.translucent=alphaBlended(it.mat->alpha) ||
        it.mat->transparent || it.tint.w<0.99f ||
        (it.flags & kDrawTransparent) != 0;
    p.customGpuStream=it.vertexOverride.valid();
    fillModelMaskProvenance(p,*it.model,*it.mat);
    p.world=it.world;
    out.phase=uint8_t(phase);
    out.kind=kind;
    out.pipeline=pipeline;
    modelSubmitted_.push_back(std::move(out));
}

void ModelSubmissionLog::beginScene() {
    modelDrawInvocation_=0; // frame-scoped Renderer3D source instance IDs
    trackedModels_.fill(nullptr);
    trackedModelCount_=0;
    modelSubmitted_.clear();
    modelSubmissionTruncated_=false;
    modelSubmissionMainEncoded_=false;
}

} // namespace aiverse::render
