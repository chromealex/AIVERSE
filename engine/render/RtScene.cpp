// RtScene: per-frame TLAS of what Renderer3D draws, BLAS cache, compaction, debug view.
// See RtScene.h for the contract with rt/materials.
#include "RtScene.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ray_view.h"
#include "engine/render/shaders/generated/ray_view_draw.h"
#include "../gfx/RayTracing.h"
#include "engine/fledge/Call.h"

#include <array>
#include <cstdio>
#include <cstring>
#include <new>
#include <span>

namespace nemi::render {
namespace {

class DeviceRtBackend final : public RtAccelBackend {
public:
    explicit DeviceRtBackend(gfx::Device& d) : dev_(d), budget_(d.acquireGpuAllocationBudget()) {}
    bool supported() const override { return dev_.info().rayTracing; }
    gfx::AccelerationStructureHandle createBlas(const gfx::BottomLevelAccelDesc& d) override { return dev_.createBottomLevelAccel(d); }
    gfx::AccelerationStructureHandle createTlas(const gfx::TopLevelAccelDesc& d) override { return dev_.createTopLevelAccel(d); }
    bool refitBlas(gfx::AccelerationStructureHandle h, const gfx::BottomLevelAccelDesc& d) override {
        return dev_.refitBottomLevelAccel(h, d);
    }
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

} // namespace

const char* rtSourceOriginName(RtSourceOrigin origin) {
    switch (origin) {
    case RtSourceOrigin::Unknown: return "unknown";
    case RtSourceOrigin::DrawModel: return "drawModel";
    case RtSourceOrigin::Registered: return "registered";
    case RtSourceOrigin::DrawMesh: return "drawMesh";
    case RtSourceOrigin::Terrain: return "terrain";
    }
    return "unknown";
}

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

// ---- the scene: engine/fledge/ray_scene.fdg ----

namespace {
constexpr size_t kWords = 48;
constexpr uint32_t kOpaque = 1, kLost = 2, kBends = 4, kGrass = 8, kGood = 16, kBoxed = 32, kTwoSided = 64, kPalette = 128;
using Words = std::array<uint32_t, kWords>;

uint64_t number(const void* p) { return uint64_t(reinterpret_cast<uintptr_t>(p)); }

// The layout of a thing is written down in ray_scene.fdg.
Words words(const RtSourceItem& s) {
    Words w{};
    const auto put = [&](size_t at, uint64_t v) { w[at] = uint32_t(v), w[at + 1] = uint32_t(v >> 32); };
    put(0, number(s.owner)), put(2, s.ownerRevision), put(4, s.objectId), put(6, s.primitive), put(8, s.poseRevision), put(10, number(s.material));
    std::memcpy(&w[12], s.world, sizeof s.world);
    std::memcpy(&w[28], s.boundsMin, sizeof s.boundsMin), std::memcpy(&w[31], s.boundsMax, sizeof s.boundsMax);
    const auto& g = s.geometry;
    w[34] = g.vertexBuffer.id, put(35, g.vertexOffset), w[37] = g.vertexStride, w[38] = g.vertexCount;
    w[39] = g.indexBuffer.id, put(40, g.indexOffset), w[42] = uint32_t(g.indexType), w[43] = g.indexCount;
    w[44] = (g.opaque ? kOpaque : 0) | (s.deformable ? kLost : 0) | (s.deforming ? kBends : 0) |
            (s.sourceClass == uint8_t(RtSourceClass::Foliage) ? kGrass : 0) | (gfx::validateAccelTriangleGeometry(g) ? kGood : 0) |
            (s.hasBounds ? kBoxed : 0) | (s.doubleSided ? kTwoSided : 0) | (s.paletteBatch ? kPalette : 0);
    w[45] = s.mask, w[46] = uint32_t(s.materialIndex);
    return w;
}

// What ray_scene.fdg asks of the card, in its order.
enum class Ask : int32_t { Supported, Made, Done, Build, BuildMoving, Move, Pose, Size, State, Pack, Drop, Reserve, Retire, List, Top, BuildTop, MoveTop };

// The door of gpu.c: a struct that starts with the function that is called.
struct Card {
    struct More { const int64_t* row; };
    int64_t (*call)(Card*, int32_t what, int64_t a, int64_t b, const More*);
};
} // namespace

class RtSceneState : Card {
public:
    explicit RtSceneState(RtScene& scene) : Card{&RtSceneState::ask}, scene_(scene) {
        if (!memory_) throw std::bad_alloc();
        const Inside inside(memory_);
        call_ = nemi_fdg_ray_scene(facts, static_cast<Card*>(this));
    }
    ~RtSceneState() { nemi_fdg_memory_free(memory_); }
    RtSceneState(const RtSceneState&) = delete;
    RtSceneState& operator=(const RtSceneState&) = delete;

    int64_t run(RaySceneDo what, int64_t a = 0) {
        const auto& s = scene_.settings_;
        const RayRules rules{int64_t(s.maxBlasBytes), int64_t(s.maxBlasTrianglesPerFrame), scene_.eye_[0], scene_.eye_[1], scene_.eye_[2], s.rayDistance,
                             s.refitFullRateDistance, s.maxInstances, s.maxBlasBuildsPerFrame, s.maxCompactionsPerFrame, s.evictAfterFrames,
                             s.maxBlasRefitsPerFrame, s.refitMaxInterval, s.rebuildAfterRefits, scene_.haveViewer_, s.wholeScene, s.compaction, s.refit,
                             s.foliage, 0};
        const Inside inside(memory_);
        outside_ = inside.before;
        return call_.fn(call_.ctx, what, rules, a, rows.data());
    }

    int64_t facts[38]{};
    std::vector<Words> rows;

private:
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        Inside(const Inside&) = delete;
        Inside& operator=(const Inside&) = delete;
        fl_memory* before;
    };

    // The card may call Fledge itself, so it gets back the memory it had.
    static int64_t ask(Card* self, int32_t what, int64_t a, int64_t b, const More* more) {
        auto& s = *static_cast<RtSceneState*>(self);
        const Inside inside(s.outside_);
        return s.answer(Ask(what), a, b, more ? more->row : nullptr);
    }

    RtSourceItem& source(int64_t i) {
        const size_t own = scene_.sources_.size();
        return size_t(i) < own ? scene_.sources_[size_t(i)] : scene_.external_[size_t(i) - own];
    }

    int64_t build(int64_t i, bool bends) {
        gfx::BottomLevelAccelDesc desc;
        desc.geometries = &source(i).geometry;
        desc.geometryCount = 1;
        // Updatable BLAS are never compacted (RHI contract).
        desc.flags = gfx::kAccelPreferFastTrace |
                     (bends ? gfx::kAccelAllowUpdate : scene_.settings_.compaction ? gfx::kAccelAllowCompaction : 0u);
        desc.label = bends ? "RtScene deforming BLAS" : "RtScene BLAS";
        return scene_.backend_->createBlas(desc).id;
    }

    int64_t answer(Ask what, int64_t a, int64_t b, const int64_t* at) {
        auto& card = *scene_.backend_;
        const gfx::AccelerationStructureHandle handle{uint32_t(a)};
        gfx::AccelStructureInfo info;
        switch (what) {
        case Ask::Supported: return card.supported();
        case Ask::Made: return int64_t(card.submissionFence());
        case Ask::Done: return int64_t(card.completedFence());
        case Ask::Build: return build(a, false);
        case Ask::BuildMoving: return build(a, true);
        case Ask::Move: {
            gfx::BottomLevelAccelDesc desc;
            desc.geometries = &source(b).geometry;
            desc.geometryCount = 1;
            desc.flags = gfx::kAccelPreferFastTrace | gfx::kAccelAllowUpdate;
            return card.refitBlas(handle, desc);
        }
        case Ask::Pose: return scene_.poseUpdater_ && scene_.poseUpdater_(source(a));
        case Ask::Size: return card.info(handle, info) ? int64_t(info.bytes) : -1;
        case Ask::State: return card.info(handle, info) ? int64_t(info.state) : -1;
        case Ask::Pack: return card.compact(handle);
        case Ask::Drop: card.destroy(handle); return 0;
        case Ask::Reserve: return card.reserve(size_t(a));
        case Ask::Retire: card.retire(size_t(a), uint64_t(b)); return 0;
        case Ask::List: list(size_t(a), at); return 0;
        case Ask::Top: {
            gfx::TopLevelAccelDesc desc;
            desc.maxInstances = uint32_t(a);
            desc.flags = gfx::kAccelPreferFastTrace | (b ? gfx::kAccelAllowUpdate : 0u);
            desc.label = "RtScene TLAS";
            return card.createTlas(desc).id;
        }
        case Ask::BuildTop:
        case Ask::MoveTop: return card.buildTlas(handle, instances_.data(), uint32_t(b), what == Ask::MoveTop);
        }
        return 0;
    }

    // Six numbers for each thing: source, row, mask and flags, key of the BLAS, object, handle of the BLAS.
    void list(size_t count, const int64_t* at) {
        instances_.resize(count);
        auto& records = scene_.records_;
        records.resize(count);
        for (size_t i = 0; i < count; ++i, at += 6) {
            const RtSourceItem& s = source(at[0]);
            gfx::AccelInstance& in = instances_[i];
            gfx::accelTransformFromColumnMajor(s.world, in.transform);
            in.userId = uint32_t(at[1]);
            in.mask = uint8_t(at[2]);
            in.flags = uint8_t(at[2] >> 8);
            in.blas = {uint32_t(at[5])};
            RtInstanceRecord& r = records[i];
            r.userId = in.userId;
            r.objectId = uint64_t(at[4]);
            r.owner = s.owner;
            r.primitive = s.primitive;
            r.materialIndex = s.materialIndex;
            r.mask = in.mask;
            r.flags = in.flags;
            r.paletteBatch = s.paletteBatch;
            r.blasKey = uint64_t(at[3]);
            std::memcpy(r.transform, in.transform, sizeof r.transform);
            r.material = s.material;
            std::memcpy(r.tint, s.tint, sizeof r.tint);
            r.vertexLayout = s.vertexLayout;
            r.doubleSided = s.doubleSided;
            r.deforming = s.deforming;
            r.meshRoughness = s.meshRoughness;
            r.meshMetallic = s.meshMetallic;
            r.geometry = s.geometry;
            r.node = s.node;
            r.origin = s.origin;
            r.hasBounds = s.hasBounds;
            std::memcpy(r.boundsMin, s.boundsMin, sizeof r.boundsMin);
            std::memcpy(r.boundsMax, s.boundsMax, sizeof r.boundsMax);
        }
    }

    RtScene& scene_;
    std::vector<gfx::AccelInstance> instances_;
    fl_memory* memory_ = nemi_fdg_memory_new(0);
    fl_memory* outside_ = nullptr;
    decltype(nemi_fdg_ray_scene(nullptr, nullptr)) call_{};
};

namespace {
// The order of the facts in ray_scene.fdg.
RtSceneStats told(const int64_t* f) {
    const auto n = [&](int i) { return uint32_t(f[i]); };
    const auto l = [&](int i) { return uint64_t(f[i]); };
    RtSceneStats s;
    s.frames = l(0), s.sources = n(1), s.instances = n(2);
    s.skippedDeformable = n(3), s.skippedInvalid = n(4), s.skippedPending = n(5), s.skippedCapacity = n(6);
    s.skippedDistance = n(7), s.skippedDuplicate = n(8), s.skippedBudget = n(9), s.skippedFoliage = n(10), s.skippedPose = n(11);
    s.deformingInstances = n(12), s.blasRefitsThisFrame = n(13), s.refitsDeferred = n(14), s.deformRebuildsThisFrame = n(15);
    s.blasRefits = l(16), s.deformRebuilds = l(17), s.poseUpdates = l(18), s.blasRefitFailed = l(19);
    s.tableSize = n(20), s.blasCached = n(21), s.blasBuiltThisFrame = n(22), s.compactionsThisFrame = n(23);
    s.blasBuilds = l(24), s.blasEvicted = l(25), s.blasFailed = l(26), s.compactions = l(27);
    s.tlasBuilds = l(28), s.tlasRefits = l(29), s.tlasUnchanged = l(30), s.tlasFailed = l(31), s.budgetDenied = l(32);
    s.blasBytes = size_t(f[33]), s.tlasBytes = size_t(f[34]), s.topLevelValid = f[35] != 0;
    return s;
}
} // namespace

RtScene::RtScene(std::unique_ptr<RtAccelBackend> backend, RtSceneSettings settings)
    : backend_(std::move(backend)), settings_(settings), state_(std::make_unique<RtSceneState>(*this)) {}

RtScene::~RtScene() { debug_.reset(); releaseAll(); }

RtDebugPass& RtScene::debugPass() {
    if (!debug_) debug_ = std::make_unique<RtDebugPass>();
    return *debug_;
}

uint64_t RtScene::blasKey(const RtSourceItem& s) {
    const Words w = words(s);
    return nemi_fdg_ray_shape(fledge::detail::items(std::span<const uint32_t>(w)));
}

void RtScene::beginFrame() { sources_.clear(); }

void RtScene::add(const RtSourceItem& item) { sources_.push_back(item); }

void RtScene::invalidateOwner(const void* owner) {
    if (!backend_) return;
    state_->run(RaySceneDo_FORGET, int64_t(number(owner)));
    stats_ = told(state_->facts);
}

void RtScene::releaseAll() {
    if (!backend_) return;
    state_->run(RaySceneDo_RELEASE);
    stats_ = told(state_->facts);
    records_.clear();
}

bool RtScene::build() {
    state_->rows.clear();
    if (!backend_) return false;
    for (const auto* list : {&sources_, &external_})
        for (const RtSourceItem& s : *list) state_->rows.push_back(words(s));
    const bool built = state_->run(RaySceneDo_BUILD, int64_t(state_->rows.size())) != 0;
    external_.clear();
    stats_ = told(state_->facts);
    return built;
}

gfx::AccelerationStructureHandle RtScene::topLevel() const {
    return stats_.topLevelValid ? gfx::AccelerationStructureHandle{uint32_t(state_->facts[36])} : gfx::AccelerationStructureHandle{};
}
uint64_t RtScene::tableRevision() const { return uint64_t(state_->facts[37]); }
size_t RtScene::cachedBlas() const { return size_t(state_->facts[21]); }

// ---- debug view ----

RtDebugPass::~RtDebugPass() { shutdown(); }

bool RtDebugPass::init(gfx::Device& dev) {
#if defined(__EMSCRIPTEN__)
    shutdown();
    dev_ = &dev;
    error_ = "ray tracing compute unavailable in WebGL2";
    return false;
#else
    if (ready() && dev_ == &dev) return true;
    shutdown();
    dev_ = &dev;
    if (!dev.info().rayTracing || !dev.supportsCompute()) { error_ = "ray tracing compute unavailable"; return false; }
    compute_ = compute::createPipeline(dev, compute::ray_view::view(), "RtDebugView");
    if (!compute_.valid()) {
        error_ = "debug kernel: " + dev.lastError();
        std::fprintf(stderr, "[rt] %s\n", error_.c_str());
        return false;
    }
    gfx::ShaderDesc sd;
    sd.glslVertex = ray_view_draw::kVertex;
    sd.glslFragment = ray_view_draw::kFragment;
    sd.msl = ray_view_draw::kMetal;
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
#endif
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
    struct { float back[16], eye[4], params[4], near[4]; } u{};   // View in ray_view.fdg
    std::memcpy(u.back, invViewProj, sizeof u.back);
    u.eye[0] = eye[0]; u.eye[1] = eye[1]; u.eye[2] = eye[2];
    u.params[0] = float(width); u.params[1] = float(height);
    u.params[2] = float(view); u.params[3] = maxDistance;
    u.near[0] = dev_->info().clipDepthZeroToOne ? 0.0f : -1.0f;
    if (!dev_->beginCompute(compute_)) { error_ = "debug dispatch: " + dev_->lastError(); return false; }
    bool ok = dev_->bindComputeStorageTexture(0, image_) && dev_->bindComputeAccel(dev_->info().backend == gfx::Backend::Metal ? 1 : 0, tlas);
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

} // namespace nemi::render
