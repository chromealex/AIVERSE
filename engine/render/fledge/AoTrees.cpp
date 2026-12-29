// Calls ao_build.fdg, ao_scratch.fdg, ao_meshes.fdg and ao_regions.fdg for the owners of the trees of hidden corners.
#include "engine/render/LumaWeaveHybridAoGpuGeometryOwner.h"
#include "engine/render/LumaWeaveHybridAoRegionalOwner.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(HybridLightingBuffer) == sizeof(AoBuffer) && offsetof(HybridLightingBuffer, bytes) == offsetof(AoBuffer, bytes));
static_assert(sizeof(HybridAoAlphaSource) == sizeof(AoHoles) && offsetof(HybridAoAlphaSource, uvTransform) == offsetof(AoHoles, u) &&
              offsetof(HybridAoAlphaSource, vertexAlphaWord) == offsetof(AoHoles, alpha_word) && offsetof(HybridAoAlphaSource, alphaError) == offsetof(AoHoles, alpha_error));
static_assert(sizeof(HybridAoGpuIndexedSource) == sizeof(AoSource) && offsetof(HybridAoGpuIndexedSource, world) == offsetof(AoSource, world) &&
              offsetof(HybridAoGpuIndexedSource, submissionFence) == offsetof(AoSource, fence) && offsetof(HybridAoGpuIndexedSource, alpha) == offsetof(AoSource, holes));
static_assert(sizeof(HybridAoGpuInstance) == sizeof(AoCopy) && offsetof(HybridAoGpuInstance, world) == offsetof(AoCopy, world));
static_assert(sizeof(HybridAoGpuQualityPolicy) == sizeof(AoWorthRules) && offsetof(HybridAoGpuQualityPolicy, costGrowth) == offsetof(AoWorthRules, cost_growth));
static_assert(sizeof(HybridAoGpuQualitySample) == sizeof(AoWorth));
static_assert(sizeof(HybridAoMortonScratch::Slot) == sizeof(AoRoom) && offsetof(HybridAoMortonScratch::Slot, capacity) == offsetof(AoRoom, triangles) &&
              offsetof(HybridAoMortonScratch::Slot, ready) == offsetof(AoRoom, ready));

namespace {
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
vec3 place(const float (&p)[3]) { return {p[0], p[1], p[2]}; }

// The order is that of the numbers in ao_build.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    switch (which) {
    case 0: return createHybridAoGpuBuild(d, true);
    case 1: return createHybridAoGpuBuild(d, false);
    case 2: return createHybridAoGpuAlphaGather(d);
    case 3: return createHybridAoGpuTop(d);
    case 4: return createHybridAoGpuInstanceLeaves(d);
    case 5: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Keys);
    case 6: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Merge);
    case 7: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Scatter);
    case 8: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::Compact);
    case 9: return createHybridAoGpuMorton(d, HybridAoGpuMortonPass::OrdinalScatter);
    default: return createHybridAoGpuQuality(d);
    }
}
int32_t kernel(void* device, int32_t which) { return int32_t(made(*static_cast<gfx::Device*>(device), which).id); }
struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const { return {kernel, &device}; }
};

// What a tree is good for is told by the one who made the scene.
void certify(HybridAoSoftwareScene& s, const HybridAoGpuGeometrySnapshot& v, uint64_t token, uint64_t fence) {
    const auto& c = v.certificate;
    s.maxVisits = c.maxVisits, s.sceneToken = token, s.submissionFence = fence;
    std::copy_n(v.origin, 3, s.origin);
    s.boundsPadding = c.boundsPadding, s.distanceError = c.distanceError;
    s.barycentricGuard = c.barycentricGuard, s.parallelGuard = c.parallelGuard;
    s.snapshotCertified = c.snapshotCertified, s.opaqueTwoSided = c.opaqueTwoSided;
    s.completeCoverage = c.completeCoverage, s.numericsCertified = c.numericsCertified;
}

bool certified(const HybridAoGpuGeometrySnapshot& v, uint64_t token) {
    auto c = v.certificate;
    c.uploadVersion = 1;
    return !v.certificate.uploadVersion && c.valid() && c.sceneToken == token;
}
} // namespace

bool HybridAoGpuIndexedSource::valid(gfx::Device& d, uint64_t fence) const {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_source_good(door.door(), value(*this), int64_t(fence));
}

HybridAoGpuTreeLayout hybridAoGpuTreeLayout(uint32_t triangles) {
    const AoTree t = nemi_fdg_ao_tree_of(triangles);
    return {uint32_t(t.triangles), uint32_t(t.leaves), uint32_t(t.nodes), uint64_t(t.bytes), uint64_t(t.work)};
}

HybridAoGpuMortonPlan hybridAoGpuMortonPlan(const HybridAoGpuTreeLayout& t) {
    const AoSortPlan p = nemi_fdg_ao_sort_plan({.triangles = t.triangles, .leaves = t.leaves, .nodes = t.nodes, .bytes = most(t.bytes), .work = most(t.work)});
    return {uint64_t(p.bytes), uint64_t(p.build), uint64_t(p.refit), uint32_t(p.rounds)};
}

bool encodeHybridAoGpuGather(gfx::Device& d, gfx::ComputeHandle p, const HybridAoGpuIndexedSource& src, const float (&origin)[3],
                             HybridLightingBuffer triangles, uint32_t offset, uint32_t total) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_gather(door.door(), int32_t(p.id), value(src), place(origin), value(triangles), offset, total);
}

bool encodeHybridAoGpuAlphaGather(gfx::Device& d, gfx::ComputeHandle p, const HybridAoGpuIndexedSource& src, const float (&origin)[3],
                                  HybridLightingBuffer triangles, uint32_t offset, uint32_t total, HybridLightingBuffer metadata, uint32_t metaBase,
                                  uint32_t metaCapacity, uint32_t atlasTexels) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_gather_holes(door.door(), int32_t(p.id), value(src), place(origin), value(triangles), offset, total, value(metadata), metaBase, metaCapacity,
                                    atlasTexels);
}

bool HybridAoGpuQualityPolicy::valid() const { return nemi_fdg_ao_worth_rules(value(*this)); }
bool HybridAoGpuQualitySample::usable() const { return nemi_fdg_ao_worth_usable(value(*this)); }
bool HybridAoGpuQualityState::wantsRebuild(const HybridAoGpuQualityPolicy& p, uint32_t refits) const {
    return nemi_fdg_ao_wants_sorting(value(baseline), value(latest), value(p), refits);
}
uint64_t hybridAoQualityWork(uint32_t internal) { return uint64_t(nemi_fdg_ao_worth_work(internal)); }

HybridAoRegionalMortonMemory hybridAoRegionalMortonMemory(uint32_t arena, uint32_t dirty, bool sorting) {
    if (!arena || arena > 4000000 || dirty > arena) return {};
    return {uint64_t(arena) * 4, uint64_t(nemi_fdg_ao_room_need(dirty, sorting)), true};
}

// ---- room to sort in

namespace {
AoRoomState* state(const int32_t (&s)[2]) { return reinterpret_cast<AoRoomState*>(const_cast<int32_t*>(s)); }
AoRoom* rooms(const std::array<HybridAoMortonScratch::Slot, 3>& s) { return reinterpret_cast<AoRoom*>(const_cast<HybridAoMortonScratch::Slot*>(s.data())); }
constexpr int32_t kBroken = int32_t(HybridAoPublicationStatus::Quarantined);
} // namespace

uint64_t HybridAoMortonScratch::bytes() const { return slots_[0].bytes + slots_[1].bytes + slots_[2].bytes; }
uint32_t HybridAoMortonScratch::slots() const { return uint32_t(std::count_if(slots_.begin(), slots_.end(), [](const Slot& s) { return s.bytes != 0; })); }
bool HybridAoMortonScratch::aliases(gfx::BufferHandle h) const {
    return h.valid() && std::any_of(slots_.begin(), slots_.end(), [h](const Slot& s) { return s.raw.handle == h || s.keys[0].handle == h || s.keys[1].handle == h; });
}
void HybridAoMortonScratch::trimCompleted(uint64_t target, uint64_t completed) {
    if (!device_) return;
    gfx::DeviceDoor door(*device_);
    nemi_fdg_ao_room_trim(door.door(), {rooms(slots_), 3}, {state(state_), 1}, most(target), most(std::min(completed, device_->gpuCompletedFence())));
}
bool HybridAoMortonScratch::canShutdown(uint64_t completed) const {
    if (device_) completed = std::min(completed, device_->gpuCompletedFence());
    return !state_[1] && std::none_of(slots_.begin(), slots_.end(), [completed](const Slot& s) { return s.fence > completed; });
}
bool HybridAoMortonScratch::canPrepare(gfx::Device& d, uint32_t n, bool sorting, uint64_t budget) const {
    gfx::DeviceDoor door(d);
    return nemi_fdg_ao_room_can(door.door(), {rooms(slots_), 3}, {state(state_), 1}, n, sorting, most(budget), device_ && device_ != &d);
}
HybridAoMortonScratch::Slot* HybridAoMortonScratch::prepare(gfx::Device& d, uint32_t n, bool sorting, uint64_t budget) {
    const bool other = device_ && device_ != &d;
    if (!device_) device_ = &d;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    int which = -1;
    try {
        which = nemi_fdg_ao_room_make(door.door(), {rooms(slots_), 3}, {state(state_), 1}, n, sorting, most(budget), other);
    } catch (...) { quarantine(); }
    return which < 0 ? nullptr : &slots_[size_t(which)];
}
void HybridAoMortonScratch::quarantine() { state_[0] = kBroken, state_[1] = 1; }
void HybridAoMortonScratch::shutdownAfterGpuIdle() {
    if (device_) {
        gfx::DeviceDoor door(*device_);
        nemi_fdg_ao_room_drop(door.door(), {rooms(slots_), 3}, {state(state_), 1});
    }
    device_ = nullptr;
    state_[0] = state_[1] = 0;
}

// ---- one tree for all

struct HybridAoGpuGeometryOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    AoMeshState state{};
    std::array<AoMesh, 3> meshes{};
};
HybridAoGpuGeometryOwner::HybridAoGpuGeometryOwner() = default;
HybridAoGpuGeometryOwner::~HybridAoGpuGeometryOwner() = default;

uint64_t HybridAoGpuGeometryOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& m : kept_->meshes) n += uint64_t(m.bytes);
    return n;
}
HybridAoPublicationStatus HybridAoGpuGeometryOwner::status() const { return kept_ ? HybridAoPublicationStatus(kept_->state.status) : HybridAoPublicationStatus::Idle; }
HybridAoGpuBuildStats HybridAoGpuGeometryOwner::stats() const {
    if (!kept_) return {};
    const auto& s = kept_->state;
    return {HybridAoGpuBuildOperation(s.how), uint64_t(s.work), bytes(), s.triangles, s.nodes, s.rounds, s.refits};
}
void HybridAoGpuGeometryOwner::trimCompleted(uint64_t target, uint64_t completed) {
    if (!kept_) return;
    const ThreadMemory memory;
    nemi_fdg_ao_mesh_trim(kept_->door.door(), {&kept_->state, 1}, items(std::span(kept_->meshes)), most(target), most(completed));
}
bool HybridAoGpuGeometryOwner::canShutdown(uint64_t completed) const {
    if (!kept_) return true;
    const ThreadMemory memory;
    return nemi_fdg_ao_mesh_can_go(kept_->door.door(), {&kept_->state, 1}, items(std::span(kept_->meshes)), most(completed));
}
void HybridAoGpuGeometryOwner::shutdownAfterGpuIdle() {
    if (!kept_) return;
    const ThreadMemory memory;
    nemi_fdg_ao_mesh_drop(kept_->door.door(), {&kept_->state, 1}, items(std::span(kept_->meshes)));
}

std::optional<HybridAoSoftwareScene> HybridAoGpuGeometryOwner::publish(gfx::Device& d, const HybridAoGpuGeometrySnapshot& v, uint64_t token, uint64_t memoryBudget,
                                                                       uint64_t workBudget) {
    if (!kept_ || (!kept_->state.known && &kept_->door.device() != &d)) {
        const int64_t serial = kept_ ? kept_->state.serial : 0;
        kept_ = std::make_unique<Kept>(d);
        kept_->state.serial = serial;
    }
    auto& k = *kept_;
    const auto& c = v.certificate;
    const uint64_t fence = d.gpuSubmissionFence();
    const bool sorts = v.ordering == HybridAoGpuOrdering::Morton;
    AoMeshAsk a{};
    a.source = v.sourceId, a.revision = c.geometryRevision, a.order = v.topologyRevision;
    a.memory = most(memoryBudget), a.work = most(workBudget), a.origin = place(v.origin), a.refits = v.maxRefits, a.sorts = sorts;
    a.other = &k.door.device() != &d;
    a.good = certified(v, token) && v.submissionFence == fence && v.chunks.empty() && v.instances.empty() && !v.arenaInstances && !v.arenaTriangles && !v.arenaNodes &&
             !v.quality.enabled && !v.alphaAtlas && !c.alphaCutoutCertified && !c.transmissionCertified && hybridAoTraceBackend(d) &&
             (sorts || v.ordering == HybridAoGpuOrdering::SourceOrder);
    int which = -1;
    const ThreadMemory memory;
    try {
        which = nemi_fdg_ao_mesh_publish(k.door.door(), {&k.state, 1}, items(std::span(k.meshes)), Kernels{d}, a, items(std::span(v.sources)));
    } catch (...) {
        // The version that was being built is the only one with this fence that is not ready.
        for (auto& m : k.meshes)
            if (!m.ready && m.fence == int64_t(fence)) m.broken = true;
        k.state.status = kBroken;
    }
    if (which < 0) return std::nullopt;
    const AoMesh& m = k.meshes[size_t(which)];
    HybridAoSoftwareScene s{};
    s.nodes = value(m.nodes), s.triangles = value(m.triangles);
    s.nodeCount = k.state.nodes, s.triangleCount = k.state.triangles;
    s.revision = uint64_t(m.serial), s.historySource = 3;
    certify(s, v, token, fence);
    if (!s.matchesView(token, fence)) return std::nullopt;
    k.state.status = int32_t(HybridAoPublicationStatus::Ready);
    return s;
}

// ---- trees of parts

struct HybridAoRegionalOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) { state.top = -1; }
    gfx::DeviceDoor door;
    AoState state{};
    AoCounts counts{};
    std::vector<AoPart> parts = std::vector<AoPart>(2048);
    std::array<AoTop, 64> tops{};
    std::array<std::vector<AoRange>, 3> free{std::vector<AoRange>(4097), std::vector<AoRange>(4097), std::vector<AoRange>(4097)};   // triangles, nodes, places
    std::array<AoRoom, 3> rooms{};
    AoRoomState roomState{};
    std::array<AoProbes, 3> probes{};
    std::array<AoProbe, 96> asked{};
    std::vector<AoSign> signs = std::vector<AoSign>(1024);
    std::vector<AoCopy> copies = std::vector<AoCopy>(1024);
    std::vector<AoWish> wishes;
    std::vector<HybridAoGpuIndexedSource> sources;
    std::shared_ptr<const HybridAoAlphaAtlas> atlas;

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), {&state, 1}, {&counts, 1}, items(std::span(parts)), items(std::span(tops)), items(std::span(free[0])), items(std::span(free[1])), items(std::span(free[2])), items(std::span(rooms)), {&roomState, 1},
                    items(std::span(probes)), items(std::span(asked)), items(std::span(signs)), items(std::span(copies)), more...);
    }
    enum Do { CanGo, Trim, Drop, Count };
    bool run(Do what, uint64_t bytes, uint64_t fence) {
        const bool answer = with(nemi_fdg_ao_regions_do, int32_t(what), most(bytes), most(fence));
        if (!state.atlas) atlas.reset();
        return answer;
    }
};
HybridAoRegionalOwner::HybridAoRegionalOwner() = default;
HybridAoRegionalOwner::~HybridAoRegionalOwner() = default;

uint64_t HybridAoRegionalOwner::bytes() const {
    if (!kept_) return 0;
    const auto& s = kept_->state;
    uint64_t n = uint64_t(s.bytes + s.old_a.bytes + s.old_b.bytes);
    for (const auto& r : kept_->rooms) n += uint64_t(r.bytes);
    for (const auto& p : kept_->probes) n += uint64_t(p.out.bytes);
    return n;
}
HybridAoPublicationStatus HybridAoRegionalOwner::status() const { return kept_ ? HybridAoPublicationStatus(kept_->state.status) : HybridAoPublicationStatus::Idle; }

HybridAoRegionalStats HybridAoRegionalOwner::stats() const {
    HybridAoRegionalStats s;
    if (!kept_) return s;
    kept_->run(Kept::Count, 0, 0);
    const AoCounts& n = kept_->counts;
    s.cachedChunks = n.cached, s.reusedChunks = n.reused, s.builtChunks = n.built, s.evictedChunks = n.gone;
    s.mortonRebuiltChunks = n.sorted, s.refittedChunks = n.refitted, s.mergeRounds = n.rounds;
    s.mortonBytes = uint64_t(n.sort_bytes), s.permutationBytes = uint64_t(n.order_bytes), s.scratchBytes = uint64_t(n.scratch_bytes);
    s.scratchSlots = n.scratch_rooms, s.peakDirtyTriangles = n.most_triangles;
    s.qualityProbed = n.probed, s.qualityReceived = n.heard, s.qualityInvalid = n.wrong, s.qualityStale = n.stale, s.qualityRebuilt = n.resorted, s.qualityDeferred = n.waiting;
    s.qualityBytes = uint64_t(n.worth_bytes), s.alphaBytes = uint64_t(n.hole_bytes), s.retiredAtlasBytes = uint64_t(n.old_bytes);
    s.alphaAtlasUploads = n.uploads, s.activeAlphaTriangles = n.holes, s.activeTransmissionTriangles = n.through;
    s.activeTriangles = n.triangles, s.activeNodes = n.nodes, s.topNodes = n.top_nodes, s.activeInstances = n.places;
    s.occupiedInstances = uint64_t(n.used_places), s.topReused = n.top_same, s.logicalWork = uint64_t(n.work), s.allocatedBytes = uint64_t(n.bytes);
    s.occupiedTriangles = uint64_t(n.used_triangles), s.occupiedNodes = uint64_t(n.used_nodes);
    return s;
}
bool HybridAoRegionalOwner::canShutdown(uint64_t completed) const { return !kept_ || kept_->run(Kept::CanGo, 0, completed); }
void HybridAoRegionalOwner::trimCompleted(uint64_t target, uint64_t completed) {
    if (kept_) kept_->run(Kept::Trim, target, completed);
}
void HybridAoRegionalOwner::shutdownAfterGpuIdle() {
    if (!kept_) return;
    kept_->run(Kept::Drop, 0, 0);
    kept_->counts = {};
}

std::optional<HybridAoSoftwareScene> HybridAoRegionalOwner::publish(gfx::Device& d, const HybridAoGpuGeometrySnapshot& v, uint64_t token, uint64_t memoryBudget,
                                                                    uint64_t workBudget) {
    if (!kept_ || (!kept_->state.known && &kept_->door.device() != &d)) {
        const int64_t serial = kept_ ? kept_->state.serial : 0, sorted = kept_ ? kept_->state.sorted : 0;
        kept_ = std::make_unique<Kept>(d);
        kept_->state.serial = serial, kept_->state.sorted = sorted;
    }
    auto& k = *kept_;
    k.counts = {};
    const auto& c = v.certificate;
    const uint64_t fence = d.gpuSubmissionFence();
    const bool copies = !v.instances.empty(), holes = bool(v.alphaAtlas), through = c.transmissionCertified;
    AoScene a{};
    a.world = v.sourceId, a.revision = c.geometryRevision, a.memory = most(memoryBudget), a.work = most(workBudget);
    a.atlas_revision = holes ? most(v.alphaAtlas->revision) : 0, a.kept_revision = k.atlas ? most(k.atlas->revision) : 0;
    a.origin = place(v.origin), a.numbers = {c.boundsPadding, c.distanceError, c.barycentricGuard, c.parallelGuard}, a.tolerance = c.transmissionTolerance;
    a.triangles = v.arenaTriangles, a.nodes = v.arenaNodes, a.places = v.arenaInstances, a.refits = v.maxRefits, a.rules = value(v.quality);
    a.other = &k.door.device() != &d;
    a.sorts = v.ordering == HybridAoGpuOrdering::Morton, a.holes = holes, a.through = through;
    a.same_atlas = k.atlas == v.alphaAtlas, a.grows = holes && v.alphaAtlas->appendOnly, a.kept_grows = k.atlas && k.atlas->appendOnly;
    a.good = certified(v, token) && holes == c.alphaCutoutCertified && (!holes || v.alphaAtlas->valid()) && v.submissionFence == fence && v.sources.empty() &&
             v.chunks.size() <= 1024 && (a.sorts || v.ordering == HybridAoGpuOrdering::SourceOrder) && hybridAoTraceBackend(d, copies, holes);
    k.wishes.clear(), k.sources.clear();
    if (a.good)
        for (const auto& p : v.chunks) {
            k.wishes.push_back({.id = p.id, .revision = p.geometryRevision, .key = p.spatialKey, .order = p.topologyRevision, .triangles = p.triangleCount,
                                .first = uint32_t(k.sources.size()), .count = uint32_t(p.sources.size()), .none = 0});
            k.sources.insert(k.sources.end(), p.sources.begin(), p.sources.end());
        }
    k.state.atlas = k.atlas ? 1 : 0;
    const std::span<const uint32_t> none;
    bool made = false;
    try {
        made = k.with(nemi_fdg_ao_regions_publish, Kernels{d}, a, items(std::span(k.wishes)), items(std::span(k.sources)), items(std::span(v.instances)),
                      items(holes ? std::span(v.alphaAtlas->texels) : none), items(k.atlas ? std::span(k.atlas->texels) : none));
    } catch (...) {
        // Allocation/encoding exceptions after mutation may leave an uncertain
        // arena state. Never publish or reclaim it until explicit GPU-idle drain.
        if (k.state.known) {
            k.state.broken = k.state.probes_lost = true, k.state.status = kBroken;
            k.roomState = {.status = kBroken, .broken = 1};
        }
    }
    if (!k.state.atlas) k.atlas.reset();
    else if (k.state.atlas == 2) k.atlas = v.alphaAtlas;
    if (!made) return std::nullopt;

    const AoState& o = k.state;
    HybridAoSoftwareScene s{};
    s.nodes = value(o.nodes), s.triangles = value(o.triangles);
    // Counts are arena extents, not active counts. Only allocated, pinned
    // roots are reachable from the published topology.
    s.nodeCount = o.room_nodes, s.triangleCount = o.room_triangles, s.rootIndex = o.root;
    s.revision = uint64_t(o.serial), s.historySource = (through ? 8u : holes ? 6u : 4u) + (copies ? 1u : 0u);
    s.sourceId = v.sourceId, s.sourceGeometryRevision = c.geometryRevision;
    s.transmissionCertified = through, s.transmissionTolerance = c.transmissionTolerance;
    if (holes) s.alphaTriangles = value(o.about), s.alphaTexels = value(o.texels), s.alphaTexelCount = o.atlas_count, s.alphaCutoutCertified = true;
    if (copies) s.instances = value(o.places), s.instanceCount = o.room_places;
    certify(s, v, token, fence);
    if (!s.matchesView(token, fence)) return std::nullopt;
    // Optional temporal certificate: where the boxes of the exact pose instances are now. The
    // current publication has pinned these nodes through this fence.
    // Never pin/reuse old arena addresses as previous-frame pose bounds.
    const auto& proof = v.reactiveHistory;
    if (copies && !holes && proof.gpuBounds && proof.matches(v.sourceId, proof.revision, token)) {
        HybridAoReactiveGpuNodes packet{};
        packet.world = v.sourceId, packet.sequence = token, packet.submissionFence = fence, packet.count = proof.poseSources;
        const ThreadMemory memory;
        if (packet.count <= packet.leaves.size() &&
            nemi_fdg_ao_regions_boxes({&k.state, 1}, items(std::span(k.tops)), items(std::span(k.copies)), items(std::span(v.reactivePoseInstances).first(packet.count)),
                                      items(std::span(packet.leaves))) &&
            packet.matches(proof, fence, s.nodeCount))
            s.reactiveNodes = packet;
    }
    k.state.status = int32_t(HybridAoPublicationStatus::Ready);
    return s;
}
} // namespace nemi::render::hybrid
