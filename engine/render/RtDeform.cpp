// RtDeform: pose buffers + the compute pass that writes them (see RtDeform.h).
#include "RtDeform.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/rt_deform.h"
#include "Model.h"
#include "RtDeformVisibilityValidation.h"

#include <algorithm>
#include <cstring>
#include <string>

namespace nemi::render {
namespace {

// `Params` of rt_deform.fdg.
//   a: source offset in words, 0, first vertex, count
//   b: mode, skin / baked params (vec4 index), morph active channels, morph first texel
//   c: morph primitive first vertex, primitive vertex count, original targets, morph texture width
//   d: baked row A, row B, A->B mix, unused
//   e: morph params (vec4 index), joints of the palette (checked), unused x2
struct DeformUniforms {
    uint32_t a[4];
    uint32_t b[4];
    uint32_t c[4];
    float d[4];
    uint32_t e[4];
};
static_assert(sizeof(DeformUniforms) == 80);

} // namespace

RtDeform::~RtDeform() = default;   // GPU objects are released by releaseAll on the render thread

void RtDeform::beginFrame() {
    jobs_.clear();
    params_.clear();
    paramsUploaded_ = paramsUploadChecked_ = false;
    ++frame_;
    stats_.jobs = stats_.dispatches = stats_.failed = 0;
}

uint32_t RtDeform::addParams(const float* vec4s, uint32_t count) {
    const uint32_t first = uint32_t(params_.size() / 4);
    params_.insert(params_.end(), vec4s, vec4s + size_t(count) * 4);
    paramsUploaded_ = paramsUploadChecked_ = false;
    return first;
}

uint32_t RtDeform::addJob(const RtDeformJob& job) {
    jobs_.push_back(job);
    ++stats_.jobs;
    return uint32_t(jobs_.size() - 1);
}

bool RtDeform::supported(const gfx::Device& dev, bool storageSource) const {
    const auto& info = dev.info();
    if(purpose_==RtDeformPurpose::CheckedVisibility)
        return rtDeformVisibilityBackendSupported(dev);
    return dev.supportsCompute() && (info.backend == gfx::Backend::Metal ||
           (info.backend == gfx::Backend::Vulkan && dev.supportsComputeGeometryRead() && (storageSource || info.rayTracing))||
           (info.backend == gfx::Backend::GLES3 && storageSource && dev.supportsGlesComputeResources(3,2)));
}

void RtDeform::retire(gfx::Device& dev, Pose& p) {
    const uint64_t fence = dev.gpuSubmissionFence();
    if (p.buffer.valid()) retired_.retire(p.buffer, fence ? fence : dev.gpuCompletedFence() + 1);
    if (budget_ && p.charged) budget_->retire(p.charged, fence ? fence : gfx::GpuAllocationBudget::unknownFence);
    stats_.bufferBytes -= std::min(stats_.bufferBytes, p.charged);
    p = Pose{};
}

gfx::BufferHandle RtDeform::poseBuffer(gfx::Device& dev, uint64_t poseKey, uint32_t vertices) {
    const uint64_t requestedBytes = uint64_t(vertices) * sizeof(ModelVertex);
    const size_t bytes = static_cast<size_t>(requestedBytes);
    if (!vertices || bytes != requestedBytes) return {};
    if(purpose_==RtDeformPurpose::CheckedVisibility&&
       (visibilityDevice_!=&dev||poseKey!=kVisibilityScratchKey||vertices>kRtDeformVisibilityMaxVertices))
        return {};
    if (!budget_) budget_ = dev.acquireGpuAllocationBudget();
    Pose& p = poses_[poseKey];
    p.lastUsed = frame_;
    if (p.buffer.valid() && p.vertices == vertices) return p.buffer;
    if (p.buffer.valid()) retire(dev, p);
    p.lastUsed = frame_;
    if (budget_) {
        budget_->collect(dev.gpuCompletedFence());
        if (!budget_->reserve(bytes)) { error_ = "pose buffer refused by the GPU allocation budget"; return {}; }
    }
    gfx::BufferDesc bd;
    bd.type = gfx::BufferType::Storage;
    bd.size = bytes;
    bd.label = "RtDeform pose";
    p.buffer = dev.createBuffer(bd);
    if (!p.buffer.valid()) {
        if (budget_) budget_->retire(bytes, dev.gpuSubmissionFence());
        error_ = "pose buffer: " + dev.lastError();
        return {};
    }
    p.vertices = vertices;
    p.charged = budget_ ? bytes : 0;
    stats_.bufferBytes += p.charged;
    stats_.buffers = uint32_t(poses_.size());
    return p.buffer;
}

gfx::BufferHandle RtDeform::existingPose(uint64_t poseKey, uint32_t vertices) {
    if(purpose_==RtDeformPurpose::CheckedVisibility)return {}; // no retained pose lease
    auto it = poses_.find(poseKey);
    if (it == poses_.end() || it->second.vertices != vertices) return {};
    it->second.lastUsed = frame_;
    return it->second.buffer;
}

bool RtDeform::ensurePipeline(gfx::Device& dev, bool storageSource) {
    if (pipelineFailed_ || !supported(dev,storageSource)) return false;
    if (!compute_.valid()) {
        const bool checked=purpose_==RtDeformPurpose::CheckedVisibility;
        compute_ = compute::createPortablePicturePipeline(dev,
            checked?compute::rt_deform::bendChecked():compute::rt_deform::bend(), "RtDeform");
        if (!compute_.valid()) {
            pipelineFailed_ = true;
            error_ = "deform kernel: " + dev.lastError();
            return false;
        }
    }
    if(dummy_.valid())return true;
    const uint32_t white = 0xFFFFFFFFu;
    gfx::TextureDesc td;
    td.width = td.height = 1;
    td.format = gfx::PixelFormat::RGBA8;
    td.filter = gfx::Filter::Nearest;
    td.data = &white;
    td.label = "RtDeform dummy";
    dummy_ = dev.createTexture(td);
    if(purpose_==RtDeformPurpose::CheckedVisibility&&!dummy_.valid()){
        dev.destroyCompute(compute_);compute_={};return false;
    }
    return dummy_.valid();
}

bool RtDeform::uploadParams(gfx::Device& dev, bool checkedUpload) {
    if (paramsUploaded_&&(!checkedUpload||paramsUploadChecked_)) return paramsBuffer_.valid();
    std::vector<float> zero;
    const std::vector<float>& data = params_.empty() ? (zero.assign(4, 0.0f), zero) : params_;
    const size_t bytes = data.size() * sizeof(float);
    if (!paramsBuffer_.valid() || bytes > paramsCapacity_) {
        if (paramsBuffer_.valid()) retired_.retire(paramsBuffer_, dev.gpuSubmissionFence());
        size_t capacity = 4096;
        while (capacity < bytes) capacity <<= 1;
        gfx::BufferDesc bd;
        bd.type = gfx::BufferType::Storage;
        bd.usage = gfx::Usage::Dynamic;
        bd.snapshotUpdates = true;
        bd.size = capacity;
        bd.label = "RtDeform params";
        paramsBuffer_ = dev.createBuffer(bd);
        paramsCapacity_ = paramsBuffer_.valid() ? capacity : 0;
        if (!paramsBuffer_.valid()) { error_ = "deform params: " + dev.lastError(); return false; }
    }
    if(checkedUpload){
        if(!dev.updateStorageBufferChecked(paramsBuffer_,data.data(),bytes,0))return false;
    }else dev.updateBuffer(paramsBuffer_, data.data(), bytes, 0);
    paramsUploaded_ = true;paramsUploadChecked_=checkedUpload;
    return true;
}

bool RtDeform::dispatch(gfx::Device& dev, uint32_t jobIndex, bool checkedUpload) {
    const RtDeformJob* j = job(jobIndex);
    const auto fail = [&](const char* why) { error_ = why; ++stats_.failed; return false; };
    if (purpose_!=RtDeformPurpose::HardwareRt||!j || !j->source.valid() || !j->vertexCount) return fail("deform job invalid");
    const bool metal=dev.info().backend==gfx::Backend::Metal;
    const bool storageSource=!metal&&j->sourceStorageBindable;
    if(!ensurePipeline(dev,storageSource)){++stats_.failed;return false;}
    const uint64_t endVertex=uint64_t(j->firstVertex)+j->vertexCount;
    if(endVertex>j->bufferVertices||endVertex>UINT32_MAX/15u||
       j->sourceOffset%4||j->sourceOffset/4>UINT32_MAX||
       endVertex*15>UINT32_MAX-j->sourceOffset/4)
        return fail("deform source range invalid");
    gfx::BufferInfo sourceInfo{};
    if(!dev.bufferInfo(j->source,sourceInfo)||
       (dev.info().backend==gfx::Backend::GLES3&&!sourceInfo.computeStorageBindable)||j->sourceOffset>sourceInfo.logicalBytes||
       endVertex*60>sourceInfo.logicalBytes-j->sourceOffset)
        return fail("deform source buffer too small");
    auto it = poses_.find(j->poseKey);
    if (it == poses_.end() || !it->second.buffer.valid() ||
        uint64_t(j->firstVertex) + j->vertexCount > it->second.vertices) return fail("deform job: no pose buffer");
    it->second.lastUsed = frame_;
    if(checkedUpload&&it->second.buffer.id==j->source.id)return fail("deform output aliases source");
    if (!uploadParams(dev,checkedUpload)) return fail("deform params upload failed");
    return encodeJob(dev,*j,it->second.buffer);
}

bool RtDeform::encodeJob(gfx::Device& dev,const RtDeformJob& job,gfx::BufferHandle pose,
                         gfx::BufferHandle status,uint32_t paletteCount) {
    const auto* j=&job;
    const auto fail = [&](const char* why) { error_ = why; ++stats_.failed; return false; };
    DeformUniforms u{};
    u.a[0] = uint32_t(j->sourceOffset / 4);
    u.a[2] = j->firstVertex;
    u.a[3] = j->vertexCount;
    u.b[0] = j->mode; u.b[1] = j->params; u.b[2] = j->morphActive; u.b[3] = j->morphTexel;
    u.c[0] = j->morphFirstVertex; u.c[1] = j->morphVertexCount; u.c[2] = j->morphTargets; u.c[3] = j->morphTexWidth;
    u.d[0] = j->bakedRowA; u.d[1] = j->bakedRowB; u.d[2] = j->bakedMix;
    u.e[0] = j->morphParams;u.e[1]=paletteCount;
    if (!dev.beginCompute(compute_)) return fail("deform: beginCompute refused");
    dev.setComputeBuffer(0, pose);
    dev.setComputeBuffer(1, paramsBuffer_);
    if(dev.info().backend==gfx::Backend::Vulkan){
        if(!dev.bindComputeGeometryRead(2,j->source,!status.valid())){
            dev.endCompute();return fail("deform: readonly source binding refused");
        }
    }else dev.setComputeBuffer(2,j->source);
    if(status.valid())dev.setComputeBuffer(3,status);
    dev.setComputeTexture(0, j->bakedTex.valid() ? j->bakedTex : dummy_);
    dev.setComputeTexture(1, j->morphTex.valid() ? j->morphTex : dummy_);
    dev.setComputeUniforms(&u, sizeof u);
    const bool ok = dev.dispatchChecked(j->vertexCount, 1);
    dev.endCompute();
    if (!ok) { error_ = "deform dispatch: " + dev.lastError(); ++stats_.failed; return false; }
    ++stats_.dispatches;
    ++stats_.totalDispatches;
    return true;
}

gfx::BufferHandle RtDeform::dispatchVisibilityPose(gfx::Device& dev,const RtDeformJob& j,
        std::span<const float> params,uint32_t paletteCount,gfx::BufferHandle status,
        gfx::BufferHandle excludedDestination) {
    if(purpose_!=RtDeformPurpose::CheckedVisibility||!supported(dev)||
       (visibilityDevice_&&visibilityDevice_!=&dev)||!dev.gpuHealthy()||
       !dev.canUpdateSharedBuffers()||!dev.frameSerial()||!dev.gpuSubmissionFence()||
       !validateRtDeformVisibilityJob(dev,j,params,paletteCount)||status==j.source||
       status==j.model->vb||status==j.model->ib||
       !rtDeformVisibilityBufferFits(dev,status,sizeof(uint32_t))||
       (excludedDestination.valid()&&(excludedDestination==status||excludedDestination==j.source||
                                      excludedDestination==j.model->vb||excludedDestination==j.model->ib)))
        return {};
    // The visibility owner never exposes persistent poses: a single grow-only
    // model-relative scratch is reused after its ordered consumer.
    const auto old=poses_.find(kVisibilityScratchKey);
    const auto alias=[&](gfx::BufferHandle h){
        return h.valid()&&(h==j.source||h==status||h==excludedDestination||
                           h==j.model->vb||h==j.model->ib);
    };
    if(alias(paramsBuffer_)||(old!=poses_.end()&&alias(old->second.buffer)))return {};
    visibilityDevice_=&dev;
    // Initialization/growth can stage texture transfers or retire a prior
    // pose, even when a later parameter transfer refuses the candidate.
    visibilityFence_=std::max(visibilityFence_,dev.gpuSubmissionFence());
    retired_.collect(dev.gpuCompletedFence(),[&](gfx::BufferHandle h){dev.destroyBuffer(h);});
    if(!ensurePipeline(dev)||!dummy_.valid())return {};
    uint32_t capacity=old==poses_.end()?1u:std::max(1u,old->second.vertices);
    while(capacity<j.bufferVertices)capacity*=2u;
    const auto pose=poseBuffer(dev,kVisibilityScratchKey,capacity);
    if(!pose.valid()||alias(pose)||pose==paramsBuffer_)return {};
    if(!paramsBuffer_.valid()){
        gfx::BufferDesc bd{};
        bd.type=gfx::BufferType::Storage;bd.usage=gfx::Usage::Immutable;
        bd.size=kRtDeformVisibilityMaxParamFloats*sizeof(float);
        bd.label="RtDeform checked visibility parameters";
        paramsBuffer_=dev.createBuffer(bd);
        if(!paramsBuffer_.valid())return {};
        paramsCapacity_=bd.size;
    }
    if(alias(paramsBuffer_)||pose==paramsBuffer_)return {};
    const float zero[4]={};
    const auto payload=params.empty()?std::span<const float>(zero):params;
    // The visibility fence was recorded before initialization and writes.
    if(!dev.updateStorageBufferChecked(paramsBuffer_,payload.data(),payload.size_bytes())||
       !encodeJob(dev,j,pose,status,paletteCount)||!dev.gpuHealthy())return {};
    return pose;
}

bool RtDeform::visibilityCompatible(const gfx::Device& dev)const noexcept{
    return purpose_==RtDeformPurpose::CheckedVisibility&&
           (!visibilityDevice_||visibilityDevice_==&dev)&&
           rtDeformVisibilityBackendSupported(dev)&&dev.gpuHealthy();
}

bool RtDeform::visibilityUsesBuffer(gfx::BufferHandle h)const noexcept{
    if(!h.valid()||purpose_!=RtDeformPurpose::CheckedVisibility)return false;
    if(h==paramsBuffer_)return true;
    for(const auto& entry:poses_)if(h==entry.second.buffer)return true;
    for(const auto& entry:retired_.pending())if(h==entry.handle)return true;
    return false;
}

bool RtDeform::visibilityReleaseReady(const gfx::Device& dev)const noexcept{
    return purpose_!=RtDeformPurpose::CheckedVisibility||
           ((!visibilityDevice_||visibilityDevice_==&dev)&&
            (!visibilityFence_||dev.gpuCompletedFence()>=visibilityFence_));
}

void RtDeform::collect(gfx::Device& dev, uint64_t frame, uint32_t frames) {
    (void)frame;
    if(purpose_==RtDeformPurpose::CheckedVisibility){
        if(visibilityDevice_!=&dev)return;
        // Scratch reuse is grow-only; retired capacities still follow fences.
        retired_.collect(dev.gpuCompletedFence(),[&](gfx::BufferHandle h){dev.destroyBuffer(h);});
        if(budget_)budget_->collect(dev.gpuCompletedFence());
        return;
    }
    retired_.collect(dev.gpuCompletedFence(), [&](gfx::BufferHandle h) { dev.destroyBuffer(h); });
    for (auto it = poses_.begin(); it != poses_.end();) {
        if (it->second.lastUsed + frames < frame_) { retire(dev, it->second); it = poses_.erase(it); }
        else ++it;
    }
    stats_.buffers = uint32_t(poses_.size());
}

void RtDeform::releaseAll(gfx::Device& dev) {
    if(!visibilityReleaseReady(dev))return;
    if(purpose_==RtDeformPurpose::CheckedVisibility){
        // visibilityReleaseReady has proved the last actual visibility
        // fence completed. Do not invent a new/unknown retirement fence
        // for its current scratch reservation when releasing outside a frame.
        for(auto& [key,p]:poses_){
            (void)key;
            if(p.buffer.valid())dev.destroyBuffer(p.buffer);
            if(budget_&&p.charged)budget_->retire(p.charged,0);
        }
        if(budget_)budget_->collect(dev.gpuCompletedFence());
    }else{
        for(auto& [key,p]:poses_){(void)key;retire(dev,p);}
    }
    poses_.clear();
    if(paramsBuffer_.valid()){
        if(purpose_==RtDeformPurpose::CheckedVisibility)dev.destroyBuffer(paramsBuffer_);
        else retired_.retire(paramsBuffer_,dev.gpuSubmissionFence());
    }
    paramsBuffer_={};paramsCapacity_=0;
    // Device destruction is deferred by the backend: hand everything over now.
    retired_.drainAfterGpuIdle([&](gfx::BufferHandle h) { dev.destroyBuffer(h); });
    if (compute_.valid()) dev.destroyCompute(compute_);
    if (dummy_.valid()) dev.destroyTexture(dummy_);
    compute_ = {}; dummy_ = {};
    pipelineFailed_ = false;
    paramsUploaded_=false;paramsUploadChecked_=false;
    visibilityDevice_=nullptr;visibilityFence_=0;
    if(purpose_==RtDeformPurpose::CheckedVisibility)budget_.reset();
    stats_ = {};
}

} // namespace nemi::render
