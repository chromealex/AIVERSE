#include "CpuActorStream.h"

#include "engine/fledge/Call.h"
#include "engine/render/ModelVertexStreamOverride.h"
#include <limits>

namespace nemi::vivid {
using namespace fledge::detail;

bool CpuActorStream::initialize(gfx::Device& device,const render::Model& model,
                const SparseMorphLibrary& morphs,
                std::span<const render::ModelVertex> base) {
    if(device_ || base.empty() || base.size()!=morphs.vertices() ||
       base.size()>std::numeric_limits<std::uint32_t>::max() ||
       morphs.bufferBytes()>512ull*1024ull*1024ull ||
       base.size()>(512ull*1024ull*1024ull-morphs.bufferBytes())/
           (sizeof(render::ModelVertex)*2+sizeof(MorphVertex)*2) ||
       render::modelVertexOverrideStatus(model,model.vb,
           std::uint32_t(base.size()))!=render::ModelVertexOverrideStatus::Ready) {
        error_="VIVID CPU actor: invalid vertex stream or already initialized";
        return false;
    }
    base_.assign(base.begin(),base.end());
    output_=base_;
    originalMorph_.resize(base.size());
    currentMorph_.resize(base.size());
    nemi_fdg_morph_points(items(base),items(std::span(originalMorph_)));
    weights_.resize(morphs.targets());
    // Authoring publishes HumanPreviewAsset by moving its value fields.
    // Retain an immutable snapshot rather than a pointer into that value.
    // Allocate before creating GPU resources so exceptions cannot leak VB.
    morphs_=std::make_unique<const SparseMorphLibrary>(morphs);
    gfx::BufferDesc desc{};
    desc.type=gfx::BufferType::Vertex;
    desc.usage=gfx::Usage::Dynamic;
    desc.snapshotUpdates=true;
    desc.size=output_.size()*sizeof(render::ModelVertex);
    desc.data=output_.data();
    desc.label="VIVID CPU cross-backend facial stream";
    buffer_=device.createBuffer(desc);
    if(!buffer_.valid()) {
        base_.clear();output_.clear();originalMorph_.clear();
        currentMorph_.clear();weights_.clear();
        morphs_.reset();
        error_="VIVID CPU actor: vertex stream allocation failed";
        return false;
    }
    model_=&model;device_=&device;
    error_.clear();
    return true;
}

bool CpuActorStream::dispatch(const FaceFrame& face,const FaceShapeBinding& binding,
              float influence) {
    if(!ready() || !device_->gpuHealthy() ||
       !device_->canUpdateSharedBuffers() ||
       !binding.evaluate(face,weights_,influence)) {
        error_="VIVID CPU actor: unavailable or invalid facial weights";
        return false;
    }
    const auto frame=device_->frameSerial();
    // Some GLES3/WebGL2 devices have no frame serial. The host calls
    // dispatch once per presentation frame; serials are checked when
    // the backend advertises them, but are not mandatory for CPU mode.
    if(frame && frame==lastFrame_) {
        error_="VIVID CPU actor: duplicate frame";
        return false;
    }
    if(!morphs_->evaluateGather(originalMorph_,weights_,currentMorph_)) {
        error_="VIVID CPU actor: CPU morph evaluation failed";
        return false;
    }
    nemi_fdg_morph_moved(items(std::span(base_)),items(std::span(currentMorph_)),items(std::span(output_)));
    device_->updateBuffer(buffer_,output_.data(),output_.size()*sizeof(render::ModelVertex));
    lastFrame_=frame;
    hasOutput_=true;
    error_.clear();
    return true;
}

bool CpuActorStream::attach(render::ModelDraw& draw) const noexcept {
    if(!ready() || draw.model!=model_ ||
       draw.vertexOverride.valid() || draw.vertexOverrideCount ||
       !hasOutput_ ||
       (device_->frameSerial()&&device_->frameSerial()!=lastFrame_) ||
       render::modelVertexOverrideStatus(*model_,buffer_,
           std::uint32_t(output_.size()))!=render::ModelVertexOverrideStatus::Ready)
        return false;
    draw.vertexOverride=buffer_;
    draw.vertexOverrideCount=std::uint32_t(output_.size());
    return true;
}

bool CpuActorStream::shutdownAfterIdle() {
    if(!device_)return true;
    if(!device_->waitForResourceIdle())return false;
    releaseAfterGpuCompletion();
    return true;
}

void CpuActorStream::releaseAfterGpuCompletion() noexcept {
    if(device_&&buffer_.valid())device_->destroyBuffer(buffer_);
    buffer_={};device_=nullptr;model_=nullptr;morphs_=nullptr;
    base_.clear();output_.clear();originalMorph_.clear();
    currentMorph_.clear();weights_.clear();lastFrame_=0;
    hasOutput_=false;
}
} // namespace nemi::vivid
