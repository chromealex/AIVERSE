// Calls ao_capture.fdg: the things that are drawn as a scene for shadows in corners. Here are the lists that it writes, the settings, and what other
// parts of the engine do for it: shapes that the card has to bend, and pictures of holes.
#include "engine/render/LumaWeaveHybridAoRendererCapture.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <cstring>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(HybridAoStaticMaterialIdentity) == sizeof(AoMatter) && offsetof(HybridAoStaticMaterialIdentity, roughnessBits) == offsetof(AoMatter, rough));
static_assert(sizeof(HybridAoAutomaticCaptureStats) == sizeof(AoCaptured) && offsetof(HybridAoAutomaticCaptureStats, rejection) == offsetof(AoCaptured, why) &&
              offsetof(HybridAoAutomaticCaptureStats, nativeOpaqueInstances) == offsetof(AoCaptured, hardware_copies));

namespace {
constexpr size_t kKey = 31, kPasts = 8, kPastThings = 1024, kMostShapes = 8192;
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
::mat4 matrix(const float (&from)[16]) {
    ::mat4 m;
    static_assert(sizeof m == sizeof from);
    std::memcpy(&m, from, sizeof m);
    return m;
}
} // namespace

// Bends the shape of a job now and gives its triangles.
std::optional<HybridAoGpuIndexedSource> encodeHybridAoDeformSource(gfx::Device& d, RtDeform& deform, uint64_t expectedFrame, uint32_t jobIndex, gfx::BufferHandle indices,
                                                                   uint64_t indexOffset, uint32_t indexCount, const mat4& world, bool indicesStorageBindable,
                                                                   const HybridAoAlphaSource& alpha) {
    const uint64_t fence = d.gpuSubmissionFence();
    const RtDeformJob* j = deform.job(jobIndex);
    AoBend b{.indices = indices.id, .index_at = most(indexOffset), .corners = indexCount, .bindable = indicesStorageBindable,
             .same_frame = expectedFrame && deform.frame() == expectedFrame, .job = j != nullptr, .who = 0, .source = 0, .first = 0, .moved = 0, .points = 0};
    if (j) b.who = j->poseKey, b.source = j->source.id, b.first = j->firstVertex, b.moved = j->vertexCount, b.points = j->bufferVertices;
    {
        gfx::DeviceDoor door(d);
        const ThreadMemory memory;
        if (!nemi_fdg_ao_can_bend(door.door(), b)) return std::nullopt;
    }
    if (!deform.supported(d, j->sourceStorageBindable)) return std::nullopt;
    const auto pose = deform.poseBuffer(d, j->poseKey, j->bufferVertices);
    if (!pose.valid() || pose.id == indices.id || pose.id == j->source.id) return std::nullopt;
    if (!deform.dispatch(d, jobIndex, true) || !d.gpuHealthy() || d.gpuSubmissionFence() != fence) return std::nullopt;
    gfx::AccelTriangleGeometry g{};
    g.vertexBuffer = pose, g.vertexStride = sizeof(ModelVertex), g.vertexCount = j->firstVertex + j->vertexCount, g.opaque = !alpha.enabled;
    g.indexBuffer = indices, g.indexOffset = indexOffset, g.indexCount = indexCount;
    return makeHybridAoGpuIndexedSource(d, g, world.m, indicesStorageBindable, j->firstVertex, alpha);
}

struct HybridAoRendererCapture::Kept {
    // What it takes to give the card a thing, in the order of `things`.
    struct Source { gfx::AccelTriangleGeometry geometry; uint32_t job; HybridAoAlphaSource alpha; };
    gfx::Device* device = nullptr;
    AoCaptureRules rules{};
    AoCaptureState state{};
    AoCaptured told{};
    std::vector<AoShape> shapes = std::vector<AoShape>(64);
    std::vector<uint64_t> keys = std::vector<uint64_t>(64 * kKey), drawn;
    std::vector<int32_t> starts = std::vector<int32_t>(127);
    size_t people = 0;
    std::vector<AoThing> things;
    std::array<AoBefore, kPasts> steady{}, moving{};
    std::vector<AoBeforeThing> steadyThings, movingThings;
    std::vector<Source> sources;
    std::vector<AoWish> wishes;

    template<class Call, class... More> auto with(Call call, More... more) {
        return call(rules, {&state, 1}, {&told, 1}, items(std::span(shapes)), items(std::span(keys)), items(std::span(starts)), items(std::span(things)), items(std::span(steady)),
                    items(std::span(steadyThings)), items(std::span(moving)), items(std::span(movingThings)), more...);
    }
    enum Do { Begin, Refuse, Forget, Relink, Solid };
    bool run(Do what, int64_t more = 0) { return with(nemi_fdg_ao_capture_do, int32_t(what), more); }
};
HybridAoRendererCapture::HybridAoRendererCapture() : kept_(std::make_unique<Kept>()) {}
HybridAoRendererCapture::~HybridAoRendererCapture() = default;

bool HybridAoRendererCapture::active() const { return kept_->state.active && !kept_->state.sealed; }
bool HybridAoRendererCapture::enabled() const { return kept_->state.active; }
bool HybridAoRendererCapture::failed() const { return kept_->state.failed; }
HybridAoAutomaticCaptureStats HybridAoRendererCapture::stats() const { return value(kept_->told); }
uint64_t HybridAoRendererCapture::drawOrdinal() const { return uint64_t(kept_->state.draws); }
uint64_t HybridAoRendererCapture::nextPoseKey() const { return uint64_t(kept_->state.things) + 1; }
void HybridAoRendererCapture::excluded() { ++kept_->told.left_out; }
void HybridAoRendererCapture::reject(HybridAoCaptureRejection reason) noexcept { kept_->run(Kept::Refuse, int64_t(reason)); }

uint32_t HybridAoRendererCapture::alphaTexelCount() const {
    return config_.resourceAlpha.enabled ? autoAlpha_.texelCount() : config_.alphaAtlas ? uint32_t(config_.alphaAtlas->texels.size()) : 0;
}
std::optional<HybridAoAlphaSource> HybridAoRendererCapture::resolveAlpha(gfx::Device& d, const Model& m, const Material& mat, bool fractional, float drawOpacity) {
    if (!active() || failed() || (fractional && !config_.certificate.transmissionCertified)) return std::nullopt;
    std::optional<HybridAoAlphaPage> page;
    if (config_.resourceAlpha.enabled) page = autoAlpha_.resolve(d, m, mat);
    else if (config_.alphaAtlas && config_.alphaPageResolver) page = config_.alphaPageResolver(m, mat);
    if (!page) return std::nullopt;
    return makeHybridAoModelAlphaSource(mat, *page, alphaTexelCount(), fractional, drawOpacity);
}

void HybridAoRendererCapture::resetScene() {
    auto& k = *kept_;
    k.state.active = k.state.failed = k.state.sealed = false;
    k.state.things = 0, k.state.draws = k.state.fence = 0;
    k.told = {};
    k.sources.clear();
    if (k.people) std::fill(k.drawn.begin(), k.drawn.end(), 0), k.people = 0;
    config_.alphaPageResolver = nullptr, config_.alphaAtlas.reset(), autoAlpha_.cancel();
}
void HybridAoRendererCapture::invalidateModels() {
    kept_->run(Kept::Forget);
    if (enabled()) reject(HybridAoCaptureRejection::Invalidated);
}
void HybridAoRendererCapture::shutdown(gfx::Device& d) {
    deform_.releaseAll(d), resetScene(), kept_->run(Kept::Forget), autoAlpha_.reset(), kept_->device = nullptr;
}

bool HybridAoRendererCapture::begin(gfx::Device& d, const HybridAoAutomaticCaptureSettings& cfg) {
    auto& k = *kept_;
    const uint64_t fence = d.gpuSubmissionFence();
    if (k.state.active || (k.device && k.device != &d) || !fence || fence <= d.gpuCompletedFence()) return false;
    const AoCaptureRules rules{.world = cfg.sourceId, .about = value(cfg.certificate), .region = value(cfg.receiverRegion), .quality = value(cfg.quality),
                               .origin = {cfg.origin[0], cfg.origin[1], cfg.origin[2]}, .halo = cfg.reactiveHalo, .triangles = cfg.arenaTriangles, .nodes = cfg.arenaNodes,
                               .places = cfg.arenaInstances, .most = cfg.maxPrimitives, .pose_bytes = most(cfg.poseByteBudget), .pose_points = most(cfg.poseVertexBudget),
                               .order = uint8_t(cfg.ordering), .own_sources = cfg.customSourcesCertified, .others = cfg.includeRegisteredSources, .pages = cfg.resourceAlpha.enabled,
                               .page_rules = cfg.resourceAlpha.valid(), .atlas = bool(cfg.alphaAtlas), .atlas_good = cfg.alphaAtlas && cfg.alphaAtlas->valid(),
                               .asks = bool(cfg.alphaPageResolver), .steady = cfg.trackStableSceneRevision, .moving = cfg.trackReactiveHistory, .bent = cfg.trackDeformedHistory,
                               .hardware = cfg.prepareNativeOpaquePlan};
    if (!nemi_fdg_ao_capture_rules(rules) || !d.supportsCompute() || !d.gpuHealthy() || !hybridAoTraceBackend(d, true, bool(cfg.alphaAtlas) || cfg.resourceAlpha.enabled)) return false;
    auto next = cfg;
    if (k.things.size() < cfg.maxPrimitives) k.things.resize(cfg.maxPrimitives);
    if (cfg.trackStableSceneRevision && k.steadyThings.empty()) k.steadyThings.resize(kPasts * kPastThings);
    if (cfg.trackReactiveHistory && k.movingThings.empty()) k.movingThings.resize(kPasts * kPastThings);
    resetScene();
    k.device = &d, config_ = std::move(next), k.rules = rules;
    k.run(Kept::Begin, int64_t(fence));
    if (config_.resourceAlpha.enabled && !autoAlpha_.begin(config_.sourceId, config_.resourceAlpha)) {
        k.state.active = false;
        return false;
    }
    deform_.beginFrame(), deform_.collect(d, deform_.frame(), 2);
    return true;
}

bool HybridAoRendererCapture::beginDraw(uint64_t persistentId) {
    if (!active() || failed()) return false;
    auto& k = *kept_;
    ++k.state.draws;
    if (!persistentId) return true;
    if (2 * (k.people + 1) > k.drawn.size()) {
        std::vector<uint64_t> more(std::max<size_t>(256, k.drawn.size() * 2));
        for (const uint64_t id : k.drawn)
            if (id) nemi_fdg_ao_note(items(std::span(more)), id);
        k.drawn.swap(more);
    }
    k.people += nemi_fdg_ao_note(items(std::span(k.drawn)), persistentId);
    return true;
}
bool HybridAoRendererCapture::drawn(uint64_t persistentId) const { return nemi_fdg_ao_noted(items(std::span(kept_->drawn)), persistentId); }

bool HybridAoRendererCapture::append(gfx::Device& d, const RtSourceItem& s, uint64_t persistentId, bool modelPrimitive, const HybridAoAlphaSource& alpha,
                                     const HybridAoStaticMaterialIdentity& staticMaterial, bool rigidBoundsCertified, bool poseBoundsCertified) {
    if (!active() || failed()) return false;
    auto& k = *kept_;
    if (size_t(k.state.shapes) == k.shapes.size() && k.shapes.size() < kMostShapes) {
        k.shapes.resize(k.shapes.size() * 2), k.keys.resize(k.shapes.size() * kKey), k.starts.resize(k.shapes.size() * 2 - 1);
        k.run(Kept::Relink);
    }
    k.sources.reserve(k.sources.size() + 1);
    const auto& g = s.geometry;
    const RtDeformJob* job = s.deforming ? deform_.job(s.poseJob) : nullptr;
    AoDrawn a{.owner = uint64_t(reinterpret_cast<uintptr_t>(s.owner)), .owner_revision = s.ownerRevision, .part = s.primitive, .person = persistentId,
              .vertices = g.vertexBuffer.id, .indices = g.indexBuffer.id, .vertex_at = most(g.vertexOffset), .index_at = most(g.indexOffset),
              .stride = g.vertexStride, .points = g.vertexCount, .corners = g.indexCount, .mask = s.mask, .node = s.node,
              .floats = g.positionFormat == gfx::VertexFormat::Float3, .words = g.indexType == gfx::IndexType::UInt32, .solid = g.opaque, .lost = s.deformable,
              .bends = s.deforming, .boxed = s.hasBounds, .model = modelPrimitive, .rigid = rigidBoundsCertified, .posed_box = poseBoundsCertified, .job = job != nullptr, .job_source = 0, .job_at = 0, .job_points = 0, .job_moved = 0, .box = {}, .world = {}, .look = {}};
    if (job) a.job_source = job->source.id, a.job_at = most(job->sourceOffset), a.job_points = job->bufferVertices, a.job_moved = job->vertexCount;
    a.box = {{s.boundsMin[0], s.boundsMin[1], s.boundsMin[2]}, {s.boundsMax[0], s.boundsMax[1], s.boundsMax[2]}};
    a.world = matrix(s.world), a.look = value(staticMaterial);
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    if (!k.with(nemi_fdg_ao_capture_add, door.door(), a, AoHoles(value(alpha)), int64_t(alphaTexelCount()), k.device != &d)) return false;
    k.sources.push_back({g, s.deforming ? s.poseJob : UINT32_MAX, alpha});
    return true;
}

bool HybridAoRendererCapture::publish(gfx::Device& d, uint64_t token, HybridAoGpuGeometrySnapshot& out) {
    if (!active() || failed()) return false;
    auto& k = *kept_;
    const uint64_t fence = d.gpuSubmissionFence();
    HybridAoGpuGeometrySnapshot next{};
    next.instances.resize(k.sources.size()), k.wishes.resize(k.sources.size());
    int shapes = 0;
    {
        gfx::DeviceDoor door(d);
        const ThreadMemory memory;
        shapes = k.with(nemi_fdg_ao_capture_lay, door.door(), token, k.device != &d, items(std::span(k.wishes)), items(std::span(next.instances)));
    }
    if (!shapes) return false;
    next.sourceId = config_.sourceId, next.submissionFence = fence, next.certificate = config_.certificate, next.receiverRegion = config_.receiverRegion;
    std::copy_n(config_.origin, 3, next.origin);
    next.arenaTriangles = config_.arenaTriangles, next.arenaNodes = config_.arenaNodes, next.arenaInstances = config_.arenaInstances;
    next.ordering = config_.ordering, next.maxRefits = config_.maxRefits, next.quality = config_.quality, next.alphaAtlas = config_.alphaAtlas;
    // One source for each shape. Shapes that bend have buffers of their own, so that a later one does not write over what is not read yet.
    const mat4 here{};
    next.chunks.reserve(size_t(shapes));
    for (const AoWish& w : std::span(k.wishes).first(size_t(shapes))) {
        const auto& s = k.sources[w.first];
        const auto& g = s.geometry;
        const auto source = s.job != UINT32_MAX ? encodeHybridAoDeformSource(d, deform_, deform_.frame(), s.job, g.indexBuffer, g.indexOffset, g.indexCount, here, true, s.alpha)
                                                : makeHybridAoGpuIndexedSource(d, g, here.m, true, 0, s.alpha);
        if (!source) return reject(HybridAoCaptureRejection::Publication), false;
        next.chunks.push_back({w.id, w.revision, 0, w.triangles, {*source}, w.order});
    }
    if (!d.gpuHealthy() || d.gpuSubmissionFence() != fence) return reject(HybridAoCaptureRejection::Submission), false;
    if (config_.resourceAlpha.enabled) {
        next.alphaAtlas = autoAlpha_.seal();
        if (!next.alphaAtlas || !next.alphaAtlas->valid()) return reject(HybridAoCaptureRejection::AlphaAtlas), false;
        k.told.pages = autoAlpha_.pageCount(), k.told.fine_pages = autoAlpha_.spatialPageCount();
    }
    k.told.texels = next.alphaAtlas ? uint32_t(next.alphaAtlas->texels.size()) : 0;
    {
        const ThreadMemory memory;
        if (const int64_t revision = k.with(nemi_fdg_ao_capture_steady, int64_t(token)))
            next.certificate.geometryRevision = next.staticSceneRevision = uint64_t(revision);
        HybridAoReactiveHistory h{};
        std::array<uint64_t, kHybridAoReactivePoseSources> poses{};
        const AoChange m = k.with(nemi_fdg_ao_capture_moving, int64_t(token), items(std::span(h.boxes)), items(std::span(poses)));
        if (m.world) {
            h.world = m.world, h.revision = m.revision, h.sequence = m.sequence, h.previousSequence = m.before, h.halo = m.halo, h.count = m.count;
            h.gpuBounds = m.on_card, h.poseSources = m.poses;
            next.reactiveHistory = h, next.reactivePoseInstances = poses;
        }
    }
    // Optional native preflight must never invalidate a usable software
    // snapshot. It uses exactly these sealed sources, not RtScene registrations.
    if (config_.prepareNativeOpaquePlan && k.run(Kept::Solid)) {
        try {
            next.nativeOpaqueCandidate = true;
            const auto plan = makeHybridAoNativeOpaquePlan(d, next, token, config_.nativeStageBytes, config_.nativeStageWork);
            next.nativeOpaqueCandidate = bool(plan);
            if (plan) k.told.hardware = true, k.told.hardware_triangles = plan->triangles, k.told.hardware_copies = uint32_t(plan->instances.size());
        } catch (...) { next.nativeOpaqueCandidate = false; }
    }
    k.told.shapes = uint32_t(shapes), k.told.published = true;
    out = std::move(next);
    return true;
}
} // namespace nemi::render::hybrid
