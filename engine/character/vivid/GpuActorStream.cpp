#include "GpuActorStream.h"
#include "VividComputePipeline.h"

#include <algorithm>
#include <atomic>
#include "engine/render/SunShadowProjection.h"
#include "engine/render/SunShadowActorSource.h"
#include "engine/fledge/Call.h"
#include <limits>
#include <set>
#include <utility>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
// No pointer/address or recycled GPU handle is used as a lifetime ID.
uint64_t nextShadowSourceGeneration() noexcept {
    static std::atomic<uint64_t> next{1};
    auto id=next.load(std::memory_order_relaxed);
    while(id!=std::numeric_limits<uint64_t>::max()){
        if(next.compare_exchange_weak(id,id+1,std::memory_order_relaxed))return id;
    }
    return 0;
}
// Bounds every original primitive with the immutable pre-skin interval and
// gathers the joints that hold the skin; the fresh pose is bounded below.
bool shadowStreamOffset(const render::Model& model,const GpuMorphSharedAsset& asset,float& out,std::vector<int>& joints,
                        std::vector<render::mat4>& rests) {
    out=0;joints.clear();rests.clear();
    float box[6];
    if(!model.geometryRevision||model.nodes.empty()||model.nodes.size()>65536||model.geometry||model.bspVisibility||
       model.hasPortableImageAlias()||model.geometryPoolPage||model.gpuBaseVertex||model.gpuFirstIndex||
       !asset.positionEnvelope(box))return false;
    std::vector<::BoundPart> parts;
    std::size_t slots=0;
    std::set<std::pair<int,int>> known; // skin, joint
    for(const auto& node:model.nodes){
        if(node.mesh<0)continue;
        if(std::size_t(node.mesh)>=model.meshes.size()||(node.skin>=0&&std::size_t(node.skin)>=model.skins.size()))return false;
        for(const auto& p:model.meshes[std::size_t(node.mesh)].primitives){
            if(!p.indexCount)continue;
            ::BoundPart b{};
            b.lx=p.boundsMin.x,b.ly=p.boundsMin.y,b.lz=p.boundsMin.z,b.hx=p.boundsMax.x,b.hy=p.boundsMax.y,b.hz=p.boundsMax.z;
            b.first=int(std::min<std::size_t>(p.firstVertex,kMost)),b.count=int(std::min<std::size_t>(p.vertexCount,kMost));
            b.slots=int(p.jointPalette.size()),b.skinned=node.skin>=0;
            parts.push_back(b);
            if(node.skin<0)continue;
            const auto& skin=model.skins[std::size_t(node.skin)];
            if(skin.joints.size()!=skin.inverseBind.size()||(slots+=p.jointPalette.size())>65536)return false;
            for(const auto joint:p.jointPalette){
                if(joint>=skin.joints.size())return false;
                if(!known.insert({node.skin,joint}).second)continue;
                joints.push_back(skin.joints[joint]);
                rests.push_back(skin.inverseBind[joint]);
            }
        }
    }
    out=nemi_fdg_morph_reach(items(std::span(parts)),items(std::span(box)),int(asset.vertexCount()),int(asset.requiredPaletteSlots()),
                             int(render::kMaxPaletteJoints));
    return out>=0;
}
}

bool GpuActorStream::initialize(gfx::Device& device,
                                const render::Model& model,
                                const SparseMorphLibrary& library,
                                std::span<const render::ModelVertex> vertices) {
    if(device_ || shared_ || weightsBuffer_.valid() || packedOutput_.valid()) {
        error_="VIVID actor: previous resources must be safely retired first";
        return false;
    }
    std::string message;
    auto asset=GpuMorphSharedAsset::create(device,library,vertices,&message);
    if(!asset) {
        error_="VIVID actor: shared GPU asset initialization failed: "+message;
        return false;
    }
    return initializeShared(device,model,std::move(asset));
}

bool GpuActorStream::initializeShared(gfx::Device& device,
                                     const render::Model& model,
                                     std::shared_ptr<GpuMorphSharedAsset> asset) {
    if(device_ || shared_ || weightsBuffer_.valid() || packedOutput_.valid()) {
        error_="VIVID actor: previous resources must be safely retired first";
        return false;
    }
    error_.clear();
    if(!asset || !asset->ready() || asset->device()!=&device ||
       !device.supportsCompute() || !device.gpuHealthy()) {
        // Buffers can be prepared before the first frame. A nonzero serial
        // is required by dispatch(), not by resource initialization.
        error_="VIVID actor: shared GPU asset missing or compute unavailable";
        return false;
    }
    if(asset->vertexCount()==0 ||
       asset->vertexCount()>std::numeric_limits<std::uint32_t>::max() ||
       render::modelVertexOverrideStatus(model,model.vb,
            static_cast<std::uint32_t>(asset->vertexCount()))!=
            render::ModelVertexOverrideStatus::Ready) {
        error_="VIVID actor: shared asset/model vertex range incompatible or pooled";
        return false;
    }
    const std::size_t vertices=asset->vertexCount(),targets=asset->targetCount();
    if(targets>std::numeric_limits<std::uint32_t>::max() ||
       morphGpuBytes({{vertices,sizeof(GpuMorphVertex)+sizeof(render::ModelVertex)},{targets,sizeof(float)}})==kMorphGpuTooMuch) {
        error_="VIVID actor: GPU per-instance buffers exceed 512 MiB budget";
        return false;
    }

    std::vector<float> zeroWeights(std::max<std::size_t>(targets,1),0.0f);
    // Allocate instance-owned CPU weights before allocating GPU resources;
    // after this point publication uses only noexcept moves/assignments.
    std::vector<float> actorWeights(targets,0.0f);
    // Bound the optional cache identity snapshot to 256 KiB per actor.
    // Larger assets retain conservative per-dispatch invalidation.
    std::vector<float> shadowWeights;
    if(targets<=65536)shadowWeights.resize(targets);
    gfx::BufferDesc desc{};
    desc.type=gfx::BufferType::Storage;
    desc.usage=vividWeightUsage(device);
    desc.size=zeroWeights.size()*sizeof(float);
    desc.data=zeroWeights.data();
    desc.label="VIVID instance shape weights";
    weightsBuffer_=allocateVividComputeBuffer(device,desc);
    if(!weightsBuffer_.valid()) {
        error_="VIVID actor: per-instance weights allocation failed: "+device.lastError();
        return false;
    }

    desc.usage=gfx::Usage::Immutable;
    desc.data=nullptr;
    desc.size=vertices*sizeof(GpuMorphVertex);
    desc.label="VIVID instance 48B deformed mesh";
    morphOutput_=allocateVividComputeBuffer(device,desc);
    if(!morphOutput_.valid()) {
        error_="VIVID actor: per-instance morph output allocation failed: "+device.lastError();
        device.destroyBuffer(weightsBuffer_);
        weightsBuffer_={};
        return false;
    }
    desc.size=vertices*sizeof(render::ModelVertex);
    desc.label="VIVID instance 60B render stream";
    packedOutput_=allocateVividComputeBuffer(device,desc);
    if(!packedOutput_.valid()) {
        error_="VIVID actor: per-instance mesh output allocation failed: "+device.lastError();
        device.destroyBuffer(weightsBuffer_);
        device.destroyBuffer(morphOutput_);
        weightsBuffer_=morphOutput_={};
        return false;
    }
    device_=&device;
    model_=&model;
    shared_=std::move(asset);
    weights_=std::move(actorWeights);
    shadowPublishedWeights_=std::move(shadowWeights);
    shadowContentRevision_=0;shadowPublishedNormalize_=false;
    shadowEnvelopeReady_=shadowStreamOffset(model,*shared_,shadowLocalOffset_,shadowJoints_,shadowRests_);
    shadowHasSkin_=!shadowJoints_.empty();
    shadowGeometryRevision_=model.geometryRevision;
    shadowSourceGeneration_=shadowEnvelopeReady_?nextShadowSourceGeneration():0;
    lastAttemptedFrame_=lastCompletedFrame_=lastEncodedFence_=0;
    return true;
}

bool GpuActorStream::dispatch(const FaceFrame& face,
                              const FaceShapeBinding& mapping,
                              float influence, bool normalizeDirections) {
    if(!ready() || !model_ || !device_->gpuHealthy()) {
        error_="VIVID actor: not initialized or graphics device unhealthy";
        return false;
    }
    const auto frame=device_->frameSerial();
    if(!frame || frame==lastAttemptedFrame_) {
        error_="VIVID actor: only one submission per actor per active frame";
        return false;
    }
    if(mapping.targets()!=weights_.size() ||
       !mapping.evaluate(face,weights_,influence)) {
        error_="VIVID actor: invalid semantic morph mapping";
        return false;
    }
    if(!device_->canUpdateSharedBuffers()) {
        error_="VIVID actor: compute cannot safely update weights during a render pass";
        return false;
    }
    lastAttemptedFrame_=frame;
    if(!uploadVividWeights(*device_,weightsBuffer_,weights_.data(),weights_.size())){
        error_="VIVID actor: checked weight upload refused";return false;
    }
    const auto morphParams=shared_->morphUniforms(normalizeDirections);
    if(!device_->beginCompute(shared_->morphCompute())) {
        error_="VIVID actor: begin morph compute outside frame/inside pass";
        return false;
    }
    for(int slot=0;slot<4;++slot)
        device_->setComputeBuffer(slot,shared_->morphInput(std::size_t(slot)));
    device_->setComputeBuffer(4,weightsBuffer_);
    device_->setComputeBuffer(5,morphOutput_);
    device_->setComputeUniforms(&morphParams,sizeof(morphParams));
    const bool morphEncoded=device_->dispatchChecked(static_cast<std::uint32_t>(vertexCount()));
    device_->endCompute();
    if(!morphEncoded||!device_->gpuHealthy()){
        error_="VIVID actor: morph dispatch refused";return false;
    }

    const auto meshParams=shared_->meshUniforms();
    if(!device_->beginCompute(shared_->meshCompute())) {
        error_="VIVID actor: begin render stream packing compute failed";
        return false;
    }
    device_->setComputeBuffer(0,shared_->originalModelVertices());
    device_->setComputeBuffer(1,morphOutput_);
    device_->setComputeBuffer(2,packedOutput_);
    device_->setComputeUniforms(&meshParams,sizeof(meshParams));
    const bool packEncoded=device_->dispatchChecked(static_cast<std::uint32_t>(vertexCount()));
    device_->endCompute();
    if(!packEncoded||!device_->gpuHealthy()){
        error_="VIVID actor: packing dispatch refused";return false;
    }
    // Encoded, not a CPU completion assertion. The actual same-frame GPU
    // consumer relies on ordered queue/barrier semantics.
    lastEncodedFence_=device_->gpuSubmissionFence();
    if(device_->info().backend==gfx::Backend::Vulkan&&!lastEncodedFence_)return false;
    // Current-frame validity is independent of content identity. The two
    // immutable compute programs and exact weights (including direction
    // normalization mode) reproduce the same position stream when unchanged.
    // Only successful encodes can publish; a failed encode never advances it.
    if(!shadowContentRevision_||shadowPublishedWeights_.size()!=weights_.size()||
       shadowPublishedNormalize_!=normalizeDirections||
       !std::equal(weights_.begin(),weights_.end(),shadowPublishedWeights_.begin())){
        shadowContentRevision_=frame;
        if(shadowPublishedWeights_.size()==weights_.size())
            std::copy(weights_.begin(),weights_.end(),shadowPublishedWeights_.begin());
        shadowPublishedNormalize_=normalizeDirections;
    }
    lastCompletedFrame_=frame;
    error_.clear();
    return true;
}

bool GpuActorStream::attach(render::ModelDraw& draw) const noexcept {
    if(!ready() || draw.model!=model_ || draw.vertexOverride.valid() ||
       draw.vertexOverrideCount || !lastCompletedFrame_ ||
       device_->frameSerial()!=lastCompletedFrame_ ||
       (device_->info().backend==gfx::Backend::Vulkan&&
        (!lastEncodedFence_||lastEncodedFence_!=device_->gpuSubmissionFence()))||
       (draw.flags&render::kDrawStatic)||draw.baked||draw.gpuIndexed.valid()||
       !draw.gpuIndexedPrimitives.empty()||!draw.gpuShadowPrimitives.empty()||
       !render::modelVertexOverrideGpuReady(*device_,*model_,packedOutput_,
            static_cast<std::uint32_t>(vertexCount())))
        return false;
    draw.vertexOverride=packedOutput_;
    draw.vertexOverrideCount=static_cast<std::uint32_t>(vertexCount());
    // Existing callers need no extra VSM field wiring. Never overwrite an
    // explicit host certificate; only advertise our own proof when the
    // actual successful stream belongs to this exact submission and model.
    if(shadowEnvelopeReady_&&shadowSourceGeneration_&&shadowContentRevision_&&lastEncodedFence_&&
       lastEncodedFence_==device_->gpuSubmissionFence()&&device_->gpuHealthy()&&
       model_->geometryRevision==shadowGeometryRevision_&&
       !draw.sunVsmSourceGeneration&&!draw.sunVsmVertexStreamRevision&&!draw.sunVsmAnimationRevision&&
       !draw.sunVsmVertexStreamFrame&&!draw.sunVsmVertexStreamFence&&
       !draw.sunVsmVertexStreamGeometryRevision&&!draw.sunVsmVertexStreamSkinPose&&
       !draw.sunVsmStaticCaster&&!draw.staticCache&&!draw.useVertexParameters&&
       draw.maxVertexOffsetMetres==0){
        float box[6],moved[6];
        // Use the explicit current MotionWeave pose; no resampling or bind fallback.
        if(shadowHasSkin_&&(!draw.nodeWorld||draw.nodeWorld->size()!=model_->nodes.size()||!shared_->positionEnvelope(box)||
           !nemi_fdg_morph_skinned(items(std::span(*draw.nodeWorld)),items(std::span(shadowJoints_)),items(std::span(shadowRests_)),
                                   items(std::span(box)),items(std::span(moved)))))return true;
        // Allocation failure leaves ordinary attachment usable, but uncertified.
        if(shadowHasSkin_){
            try{draw.sunVsmVertexStreamSkinPose=std::make_shared<const std::vector<render::mat4>>(*draw.nodeWorld);}
            catch(...){return true;}
        }
        draw.sunVsmVertexStreamGeometryRevision=model_->geometryRevision;
        draw.sunVsmSourceGeneration=shadowSourceGeneration_;
        draw.sunVsmVertexStreamRevision=shadowContentRevision_;
        draw.sunVsmVertexStreamLocalOffset=shadowLocalOffset_;
        draw.sunVsmVertexStreamFrame=lastCompletedFrame_;
        draw.sunVsmVertexStreamFence=lastEncodedFence_;
        if(shadowHasSkin_){
            // Palette values and final bounds participate exactly in the roster key.
            // No animation texture is used here, so the stream content epoch suffices.
            draw.sunVsmAnimationRevision=shadowContentRevision_;
            draw.sunVsmAnimationBoundsMin={moved[0],moved[1],moved[2]};
            draw.sunVsmAnimationBoundsMax={moved[3],moved[4],moved[5]};
        }
    }
    return true;
}

bool GpuActorStream::attachSunVsm(render::ModelDraw& draw,render::SunVsmWorldBounds& bounds)const noexcept{
    try{
        if(draw.sunVsmSourceGeneration||draw.sunVsmVertexStreamRevision||draw.sunVsmAnimationRevision||
           draw.sunVsmVertexStreamFrame||draw.sunVsmVertexStreamFence||
           draw.sunVsmVertexStreamGeometryRevision||draw.sunVsmVertexStreamSkinPose)return false;
        render::ModelDraw candidate=draw;
        render::SunVsmWorldBounds actual;
        if(!attach(candidate)||!device_||
           candidate.sunVsmSourceGeneration!=shadowSourceGeneration_||
           candidate.sunVsmVertexStreamRevision!=shadowContentRevision_||
           candidate.sunVsmVertexStreamFrame!=lastCompletedFrame_||
           candidate.sunVsmVertexStreamFence!=lastEncodedFence_||
           !render::sunVsmPredeformedActorDrawBounds(candidate,*device_,actual))return false;
        draw=std::move(candidate);bounds=actual;return true;
    }catch(...){return false;}
}

bool GpuActorStream::download(std::span<render::ModelVertex> result) const {
    return ready() && result.size()==vertexCount() &&
           device_->readBuffer(packedOutput_,result.data(),result.size_bytes());
}

bool GpuActorStream::shutdownAfterIdle() {
    if(!device_)return true;
    if(!device_->waitForResourceIdle()) {
        error_="VIVID actor: GPU idle barrier failed; resources retained";
        return false;
    }
    releaseAfterGpuCompletion();
    return true;
}

void GpuActorStream::releaseAfterGpuCompletion() noexcept {
    if(device_) {
        if(weightsBuffer_.valid())device_->destroyBuffer(weightsBuffer_);
        if(morphOutput_.valid())device_->destroyBuffer(morphOutput_);
        if(packedOutput_.valid())device_->destroyBuffer(packedOutput_);
    }
    weightsBuffer_=morphOutput_=packedOutput_={};
    shared_.reset(); // Last shared reference can now safely retire immutable data.
    device_=nullptr;
    model_=nullptr;
    weights_.clear();shadowPublishedWeights_.clear();shadowContentRevision_=0;shadowPublishedNormalize_=false;
    shadowEnvelopeReady_=shadowHasSkin_=false;shadowJoints_.clear();shadowRests_.clear();shadowSourceGeneration_=shadowGeometryRevision_=0;shadowLocalOffset_=0;
    lastAttemptedFrame_=lastCompletedFrame_=lastEncodedFence_=0;
    error_.clear();
}
} // namespace nemi::vivid
