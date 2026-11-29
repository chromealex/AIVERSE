// RtScene: per-frame TLAS of what Renderer3D draws, BLAS cache, compaction, debug view.
// See RtScene.h for the contract with rt/materials.
#include "RtScene.h"
#include "RtDebugShaders.h"
#include "RtDebugShadersMetal.h"
#include "../gfx/RayTracing.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace aiverse::render {
namespace {

uint64_t mix(uint64_t h, uint64_t v) {
    h ^= v + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
    return h * 0xff51afd7ed558ccdull;
}

class DeviceRtBackend final : public RtAccelBackend {
public:
    explicit DeviceRtBackend(gfx::Device& d) : dev_(d), budget_(d.acquireGpuAllocationBudget()) {}
    bool supported() const override { return dev_.info().rayTracing; }
    gfx::AccelerationStructureHandle createBlas(const gfx::BottomLevelAccelDesc& d) override { return dev_.createBottomLevelAccel(d); }
    gfx::AccelerationStructureHandle createTlas(const gfx::TopLevelAccelDesc& d) override { return dev_.createTopLevelAccel(d); }
    bool buildTlas(gfx::AccelerationStructureHandle h, const gfx::AccelInstance* in, uint32_t n, bool refit) override {
        return dev_.buildTopLevelAccel(h, in, n, refit);
    }
    bool compact(gfx::AccelerationStructureHandle h) override { return dev_.compactBottomLevelAccel(h); }
    void destroy(gfx::AccelerationStructureHandle h) override { dev_.destroyAccel(h); }
    bool info(gfx::AccelerationStructureHandle h, gfx::AccelStructureInfo& out) const override { return dev_.accelInfo(h, out); }
    uint64_t submissionFence() const override { return dev_.gpuSubmissionFence(); }
    uint64_t completedFence() const override { return dev_.gpuCompletedFence(); }
    bool reserve(size_t bytes) override {
        if (!budget_) return true;   // no shared ledger: unlimited, as for other presentation clients
        budget_->collect(dev_.gpuCompletedFence());
        return budget_->reserve(bytes);
    }
    void retire(size_t bytes, uint64_t fence) override {
        if (budget_ && bytes) budget_->retire(bytes, fence ? fence : gfx::GpuAllocationBudget::unknownFence);
    }
private:
    gfx::Device& dev_;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
};

bool sameTransform(const gfx::AccelInstance& a, const gfx::AccelInstance& b) {
    return std::memcmp(a.transform, b.transform, sizeof a.transform) == 0;
}

} // namespace

const char* rtDebugViewName(RtDebugView view) {
    switch (view) {
    case RtDebugView::Off: return "off";
    case RtDebugView::Instance: return "instance";
    case RtDebugView::Distance: return "distance";
    case RtDebugView::Mask: return "mask";
    case RtDebugView::Primitive: return "primitive";
    }
    return "off";
}

bool parseRtDebugView(std::string_view text, RtDebugView& out) {
    for (auto v : {RtDebugView::Off, RtDebugView::Instance, RtDebugView::Distance, RtDebugView::Mask, RtDebugView::Primitive})
        if (text == rtDebugViewName(v)) { out = v; return true; }
    return false;
}

std::unique_ptr<RtAccelBackend> makeDeviceRtBackend(gfx::Device& device) {
    return std::make_unique<DeviceRtBackend>(device);
}

RtScene::RtScene(std::unique_ptr<RtAccelBackend> backend, RtSceneSettings settings)
    : backend_(std::move(backend)), settings_(settings) {}

RtScene::~RtScene() { debug_.reset(); releaseAll(); }

RtDebugPass& RtScene::debugPass() {
    if (!debug_) debug_ = std::make_unique<RtDebugPass>();
    return *debug_;
}

uint64_t RtScene::blasKey(const RtSourceItem& s) {
    const auto& g = s.geometry;
    uint64_t h = 0x243f6a8885a308d3ull;
    h = mix(h, uint64_t(reinterpret_cast<uintptr_t>(s.owner)));
    h = mix(h, s.ownerRevision);
    h = mix(h, s.primitive);
    h = mix(h, g.vertexBuffer.id); h = mix(h, g.vertexOffset); h = mix(h, g.vertexStride); h = mix(h, g.vertexCount);
    h = mix(h, g.indexBuffer.id); h = mix(h, g.indexOffset); h = mix(h, uint64_t(g.indexType)); h = mix(h, g.indexCount);
    h = mix(h, g.opaque ? 1 : 2);
    return h ? h : 1;
}

void RtScene::beginFrame() {
    sources_.clear();
}

void RtScene::add(const RtSourceItem& item) { sources_.push_back(item); }

void RtScene::retireBlas(BlasEntry& e) {
    const uint64_t fence = backend_->submissionFence();
    if (e.handle.valid()) retired_.retire(e.handle, fence ? fence : backend_->completedFence() + 1);
    backend_->retire(e.chargedBytes, fence);
    stats_.blasBytes -= std::min(stats_.blasBytes, e.chargedBytes);
    e.chargedBytes = 0;
    e.handle = {};
}

void RtScene::collect() {
    retired_.collect(backend_->completedFence(), [&](gfx::AccelerationStructureHandle h) { backend_->destroy(h); });
}

void RtScene::invalidateOwner(const void* owner) {
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (it->second.owner == owner) { retireBlas(it->second); ++stats_.blasEvicted; it = cache_.erase(it); }
        else ++it;
    }
    // A TLAS that instanced it must not be refit or reused: force a full rebuild.
    lastInstances_.clear();
    lastGenerations_.clear();
}

void RtScene::releaseAll() {
    if (!backend_) return;
    for (auto& [key, e] : cache_) { (void)key; retireBlas(e); }
    cache_.clear();
    if (tlas_.valid()) {
        const uint64_t fence = backend_->submissionFence();
        retired_.retire(tlas_, fence ? fence : backend_->completedFence() + 1);
        backend_->retire(tlasCharged_, fence);
        tlas_ = {}; tlasCharged_ = 0; tlasCapacity_ = 0; tlasBuilt_ = false;
    }
    // Backends defer native destruction themselves; hand everything over now.
    retired_.drainAfterGpuIdle([&](gfx::AccelerationStructureHandle h) { backend_->destroy(h); });
    records_.clear(); instances_.clear(); lastInstances_.clear(); lastGenerations_.clear();
    stats_.topLevelValid = false;
    stats_.blasBytes = stats_.tlasBytes = 0;
}

bool RtScene::build() {
    ++frame_;
    ++stats_.frames;
    stats_.sources = 0; stats_.instances = 0;
    stats_.skippedDeformable = stats_.skippedInvalid = stats_.skippedPending = stats_.skippedCapacity = 0;
    stats_.blasBuiltThisFrame = 0; stats_.compactionsThisFrame = 0;
    if (!backend_ || !backend_->supported()) { stats_.topLevelValid = false; return false; }
    collect();
    for (auto& e : external_) sources_.push_back(e);
    external_.clear();

    instances_.clear();
    records_.clear();
    uint64_t trianglesThisFrame = 0;
    std::unordered_map<uint64_t, uint32_t> occurrences;   // derived object ids: per (owner, primitive) draw order
    for (const auto& s : sources_) {
        ++stats_.sources;
        if (s.deformable) { ++stats_.skippedDeformable; continue; }
        if (!gfx::validateAccelTriangleGeometry(s.geometry)) { ++stats_.skippedInvalid; continue; }
        if (instances_.size() >= settings_.maxInstances || instances_.size() > gfx::kAccelMaxUserId) {
            ++stats_.skippedCapacity; continue;
        }
        const uint64_t key = blasKey(s);
        auto it = cache_.find(key);
        if (it == cache_.end()) {
            const uint64_t triangles = s.geometry.indexCount / 3;
            if (stats_.blasBuiltThisFrame >= settings_.maxBlasBuildsPerFrame ||
                (stats_.blasBuiltThisFrame && trianglesThisFrame + triangles > settings_.maxBlasTrianglesPerFrame)) {
                ++stats_.skippedPending; continue;
            }
            gfx::BottomLevelAccelDesc desc;
            desc.geometries = &s.geometry;
            desc.geometryCount = 1;
            desc.flags = gfx::kAccelPreferFastTrace | (settings_.compaction ? gfx::kAccelAllowCompaction : 0u);
            desc.label = "RtScene BLAS";
            BlasEntry e;
            e.owner = s.owner;
            e.createdFrame = e.lastUsedFrame = frame_;
            e.handle = backend_->createBlas(desc);
            if (e.handle.valid()) {
                gfx::AccelStructureInfo info;
                const size_t bytes = backend_->info(e.handle, info) ? info.bytes : 0;
                if (backend_->reserve(bytes)) {
                    e.chargedBytes = bytes;
                    stats_.blasBytes += bytes;
                } else {   // over the presentation budget: do not keep it
                    ++stats_.budgetDenied;
                    retired_.retire(e.handle, backend_->submissionFence());
                    e.handle = {};
                }
                ++stats_.blasBuilds;
                ++stats_.blasBuiltThisFrame;
                trianglesThisFrame += triangles;
            }
            if (!e.handle.valid()) { e.failed = true; ++stats_.blasFailed; }
            it = cache_.emplace(key, e).first;
        }
        BlasEntry& e = it->second;
        e.lastUsedFrame = frame_;
        if (e.failed) { ++stats_.skippedInvalid; continue; }
        gfx::AccelInstance in;
        gfx::accelTransformFromColumnMajor(s.world, in.transform);
        if (!gfx::finiteTransform(in.transform)) { ++stats_.skippedInvalid; continue; }
        in.userId = uint32_t(instances_.size());
        in.mask = s.mask ? s.mask : uint8_t(gfx::kAccelMaskOpaque);
        in.flags = 0;
        if (s.doubleSided) in.flags |= gfx::kAccelInstanceCullDisable;
        if (gfx::accelTransformDeterminant(in.transform) < 0) in.flags |= gfx::kAccelInstanceFlipFacing;
        in.blas = e.handle;
        RtInstanceRecord r;
        r.userId = in.userId;
        const uint64_t ownerKey = mix(uint64_t(reinterpret_cast<uintptr_t>(s.owner)), s.primitive);
        const uint32_t occurrence = occurrences[mix(ownerKey, s.objectId)]++;
        r.objectId = s.objectId ? mix(mix(s.objectId, s.primitive), occurrence)
                                : mix(mix(ownerKey, 0x51ed270b2f1c3a95ull), occurrence);
        r.owner = s.owner;
        r.primitive = s.primitive;
        r.materialIndex = s.materialIndex;
        r.mask = in.mask;
        r.flags = in.flags;
        r.paletteBatch = s.paletteBatch;
        r.blasKey = key;
        std::memcpy(r.transform, in.transform, sizeof r.transform);
        instances_.push_back(in);
        records_.push_back(r);
    }
    sources_.clear();

    // Compaction: once a build completed on the GPU the backend encodes a compacted copy.
    if (settings_.compaction) {
        for (auto& [key, e] : cache_) {
            (void)key;
            if (stats_.compactionsThisFrame >= settings_.maxCompactionsPerFrame) break;
            if (e.failed || e.compacted || !e.handle.valid() || e.createdFrame == frame_) continue;
            gfx::AccelStructureInfo info;
            if (!backend_->info(e.handle, info)) continue;
            if (info.state == gfx::AccelState::Compacted) { e.compacted = true; continue; }
            if (info.state != gfx::AccelState::Built) continue;
            if (!backend_->compact(e.handle)) {
                // Backends mark "nothing to gain" as Compacted without a copy.
                if (backend_->info(e.handle, info) && info.state == gfx::AccelState::Compacted) e.compacted = true;
                continue;
            }
            gfx::AccelStructureInfo after;
            const size_t bytes = backend_->info(e.handle, after) ? after.bytes : e.chargedBytes;
            backend_->retire(e.chargedBytes, backend_->submissionFence());
            stats_.blasBytes -= std::min(stats_.blasBytes, e.chargedBytes);
            e.chargedBytes = backend_->reserve(bytes) ? bytes : 0;
            if (!e.chargedBytes) ++stats_.budgetDenied;
            stats_.blasBytes += e.chargedBytes;
            e.compacted = true;
            ++e.generation;
            ++stats_.compactions;
            ++stats_.compactionsThisFrame;
        }
    }

    // Eviction of BLAS no longer drawn (the TLAS built below does not reference them).
    for (auto it = cache_.begin(); it != cache_.end();) {
        if (it->second.lastUsedFrame + settings_.evictAfterFrames < frame_) {
            retireBlas(it->second);
            ++stats_.blasEvicted;
            it = cache_.erase(it);
        } else ++it;
    }
    stats_.blasCached = uint32_t(cache_.size());

    // Table revision: owners, primitives, materials, masks and order.
    uint64_t signature = 0x6a09e667f3bcc909ull ^ records_.size();
    for (const auto& r : records_) {
        signature = mix(signature, r.objectId);
        signature = mix(signature, uint64_t(uint32_t(r.materialIndex)) | (uint64_t(r.mask) << 32) | (uint64_t(r.paletteBatch) << 40));
        signature = mix(signature, r.blasKey);
    }
    if (signature != tableSignature_ || !tableRevision_) { tableSignature_ = signature; ++tableRevision_; }

    stats_.instances = uint32_t(instances_.size());
    if (instances_.empty()) {
        stats_.topLevelValid = false;
        lastInstances_.clear(); lastGenerations_.clear();
        return true;
    }
    std::vector<uint32_t> generations(instances_.size());
    for (size_t i = 0; i < records_.size(); ++i) generations[i] = cache_[records_[i].blasKey].generation;

    // Capacity: grow in powers of two; a new TLAS needs a full build.
    const uint32_t count = uint32_t(instances_.size());
    if (!tlas_.valid() || count > tlasCapacity_) {
        if (tlas_.valid()) {
            const uint64_t fence = backend_->submissionFence();
            retired_.retire(tlas_, fence ? fence : backend_->completedFence() + 1);
            backend_->retire(tlasCharged_, fence);
            stats_.tlasBytes = 0;
            tlasCharged_ = 0;
        }
        uint32_t capacity = 64;
        while (capacity < count) capacity <<= 1;
        capacity = std::min(capacity, std::max(settings_.maxInstances, count));
        gfx::TopLevelAccelDesc desc;
        desc.maxInstances = capacity;
        desc.flags = gfx::kAccelPreferFastTrace | (settings_.refit ? gfx::kAccelAllowUpdate : 0u);
        desc.label = "RtScene TLAS";
        tlas_ = backend_->createTlas(desc);
        tlasCapacity_ = tlas_.valid() ? capacity : 0;
        tlasBuilt_ = false;
        lastInstances_.clear(); lastGenerations_.clear();
        if (!tlas_.valid()) { stats_.topLevelValid = false; ++stats_.tlasFailed; return false; }
    }

    // Same BLAS (and storage generation), masks and flags in the same order?
    bool sameList = tlasBuilt_ && lastInstances_.size() == instances_.size() && lastGenerations_ == generations;
    bool sameTransforms = sameList;
    for (size_t i = 0; sameList && i < instances_.size(); ++i) {
        const auto& a = instances_[i]; const auto& b = lastInstances_[i];
        sameList = a.blas == b.blas && a.mask == b.mask && a.flags == b.flags && a.userId == b.userId;
        sameTransforms = sameTransforms && sameTransform(a, b);
    }
    if (sameList && sameTransforms) {
        ++stats_.tlasUnchanged;
    } else {
        const bool refit = settings_.refit && sameList;
        if (!backend_->buildTlas(tlas_, instances_.data(), count, refit)) {
            stats_.topLevelValid = false; ++stats_.tlasFailed; tlasBuilt_ = false;
            lastInstances_.clear(); lastGenerations_.clear();
            return false;
        }
        if (refit) ++stats_.tlasRefits; else ++stats_.tlasBuilds;
        tlasBuilt_ = true;
        lastInstances_ = instances_;
        lastGenerations_ = std::move(generations);
        gfx::AccelStructureInfo info;
        if (backend_->info(tlas_, info) && info.bytes != tlasCharged_) {
            backend_->retire(tlasCharged_, backend_->submissionFence());
            tlasCharged_ = backend_->reserve(info.bytes) ? info.bytes : 0;
            if (!tlasCharged_ && info.bytes) ++stats_.budgetDenied;
            stats_.tlasBytes = tlasCharged_;
        }
    }
    stats_.topLevelValid = true;
    return true;
}

// ---- debug view ----

RtDebugPass::~RtDebugPass() { shutdown(); }

bool RtDebugPass::init(gfx::Device& dev) {
    if (ready() && dev_ == &dev) return true;
    shutdown();
    dev_ = &dev;
    if (!dev.info().rayTracing || !dev.supportsCompute()) { error_ = "ray tracing compute unavailable"; return false; }
    gfx::ComputeDesc cd;
    cd.glsl = rt_debug::kComputeGlsl;
    cd.msl = rt_debug::kComputeMetal;
    cd.label = "RtDebugView";
    cd.vulkanLayout = gfx::VulkanComputeLayout::TextureResourcesRayQuery;
    compute_ = dev.createCompute(cd);
    if (!compute_.valid()) {
        error_ = "debug kernel: " + dev.lastError();
        std::fprintf(stderr, "[rt] %s\n", error_.c_str());
        return false;
    }
    gfx::ShaderDesc sd;
    sd.glslVertex = rt_debug::kBlitVertex;
    sd.glslFragment = rt_debug::kBlitFragment;
    sd.msl = rt_debug::kBlitMetal;
    sd.textureSlots = 1;
    sd.uniformSlots = 0;
    sd.label = "RtDebugBlit";
    shader_ = dev.createShader(sd);
    if (!shader_.valid()) { error_ = "debug blit: " + dev.lastError(); shutdown(); return false; }
    gfx::PipelineDesc pd;
    pd.shader = shader_;
    pd.attrs[0] = {0, gfx::VertexFormat::Float2, 0};
    pd.attrCount = 1;
    pd.stride = 8;
    pd.indexType = gfx::IndexType::None;
    pd.cull = gfx::CullMode::None;
    pd.depthTest = false;
    pd.depthWrite = false;
    pd.label = "RtDebugBlit";
    pipeline_ = dev.createPipeline(pd);
    const float tri[6] = {-1, -1, 3, -1, -1, 3};
    gfx::BufferDesc bd;
    bd.type = gfx::BufferType::Vertex;
    bd.size = sizeof tri;
    bd.data = tri;
    bd.label = "RtDebugBlit";
    quad_ = dev.createBuffer(bd);
    if (!pipeline_.valid() || !quad_.valid()) { error_ = "debug blit pipeline: " + dev.lastError(); shutdown(); return false; }
    return true;
}

void RtDebugPass::shutdown() {
    if (!dev_) return;
    if (compute_.valid()) dev_->destroyCompute(compute_);
    if (pipeline_.valid()) dev_->destroyPipeline(pipeline_);
    if (shader_.valid()) dev_->destroyShader(shader_);
    if (quad_.valid()) dev_->destroyBuffer(quad_);
    if (image_.valid()) dev_->destroyTexture(image_);
    compute_ = {}; pipeline_ = {}; shader_ = {}; quad_ = {}; image_ = {};
    width_ = height_ = 0;
    valid_ = false;
}

bool RtDebugPass::dispatch(gfx::AccelerationStructureHandle tlas, RtDebugView view, const float invViewProj[16],
                           const float eye[3], int width, int height, float maxDistance) {
    valid_ = false;
    if (!ready() || width < 1 || height < 1 || view == RtDebugView::Off) return false;
    if (!image_.valid() || width != width_ || height != height_) {
        if (image_.valid()) dev_->destroyTexture(image_);
        gfx::TextureDesc td;
        td.width = width; td.height = height;
        td.format = gfx::PixelFormat::RGBA8;
        td.filter = gfx::Filter::Nearest;
        td.storage = true;
        td.label = "RtDebugView";
        image_ = dev_->createTexture(td);
        width_ = image_.valid() ? width : 0;
        height_ = image_.valid() ? height : 0;
        if (!image_.valid()) { error_ = "debug image: " + dev_->lastError(); return false; }
    }
    if (!tlas.valid()) return false;   // nothing drawn: keep normal output
    rt_debug::Uniforms u{};
    std::memcpy(u.invViewProj, invViewProj, sizeof u.invViewProj);
    u.eye[0] = eye[0]; u.eye[1] = eye[1]; u.eye[2] = eye[2];
    u.params[0] = float(width); u.params[1] = float(height);
    u.params[2] = float(view); u.params[3] = maxDistance;
    u.params2[0] = dev_->info().clipDepthZeroToOne ? 0.0f : -1.0f;
    if (!dev_->beginCompute(compute_)) { error_ = "debug dispatch: " + dev_->lastError(); return false; }
    bool ok = dev_->bindComputeStorageTexture(0, image_) && dev_->bindComputeAccel(0, tlas);
    if (ok) {
        dev_->setComputeUniforms(&u, sizeof u);
        ok = dev_->dispatchChecked(uint32_t(width), uint32_t(height));
    }
    dev_->endCompute();
    if (!ok) { error_ = "debug dispatch: " + dev_->lastError(); return false; }
    valid_ = true;
    return true;
}

void RtDebugPass::draw() {
    if (!valid_ || !dev_ || !pipeline_.valid()) return;
    dev_->setPipeline(pipeline_);
    dev_->setVertexBuffer(quad_);
    dev_->setTexture(0, image_);
    dev_->draw(3);
}

} // namespace aiverse::render
