// Calls ao_hardware.fdg and ao_ahead.fdg for shadows in corners with ray tracing hardware.
#include "engine/render/LumaWeaveHybridAoNativeAssist.h"
#include "engine/render/LumaWeaveHybridAoNativeDiagnostic.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "AoScene.h"
#include <array>
#include <cstddef>
#include <limits>

namespace nemi::render::hybrid {
using namespace fledge::detail;
using namespace given;

static_assert(sizeof(HybridAoNativeOpaqueChunk) == sizeof(AoHardModel) && offsetof(HybridAoNativeOpaqueChunk, source) == offsetof(AoHardModel, source));
static_assert(sizeof(HybridAoNativeOpaqueInstance) == sizeof(AoHardCopy) && offsetof(HybridAoNativeOpaqueInstance, instance.userId) == offsetof(AoHardCopy, user) &&
              offsetof(HybridAoNativeOpaqueInstance, instance.flags) == offsetof(AoHardCopy, flags) && offsetof(HybridAoNativeOpaqueInstance, instance.blas) == offsetof(AoHardCopy, bottom));
static_assert(sizeof(HybridAoNativeOpaquePublication) == sizeof(AoHardScene) && offsetof(HybridAoNativeOpaquePublication, validity) == offsetof(AoHardScene, right) &&
              offsetof(HybridAoNativeOpaquePublication, sourceId) == offsetof(AoHardScene, source) && offsetof(HybridAoNativeOpaquePublication, triangles) == offsetof(AoHardScene, triangles));
static_assert(sizeof(HybridAoGpuInstance) == sizeof(AoCopy));

namespace {
// The order is that of the numbers in ao_hardware.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    switch (which) {
    case 0: return createHybridAoGpuBuild(d, true);
    case 1: return createHybridAoNativeOpaquePack(d);
    case 2: return createHybridAoNativeValidityReduce(d);
    case 3: return createHybridAoNativeOpaqueQuery(d);
    case 4: return createHybridAoNativePrefix(d);
    case 5: return createHybridAoSoftwareTrace(d, true, false, false);
    case 6: return createHybridAoSoftwareTrace(d, true, false, false, true);
    case 7: return createHybridAoNativeAssistReduce(d);
    case 8: return createHybridAoNativeOpaqueCompare(d);
    default: return createHybridAoNativeDiagnosticReduce(d);
    }
}
struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t which) { return id(made(*static_cast<gfx::Device*>(d), which)); }, &device};
    }
};
struct Ledger {
    gfx::GpuAllocationBudget* budget;
    static int64_t call(void* p, int32_t what, int64_t n) {
        if (!p) return 0;
        auto& b = *static_cast<gfx::GpuAllocationBudget*>(p);
        switch (what) {
        case 0: return b.reserve(size_t(n));
        case 1: return b.retire(size_t(n), 0), 1;
        case 2: return b.collect(uint64_t(n)), 1;
        default: {
            const auto s = b.stats();
            return !s.limit ? -1 : s.charged() >= s.limit ? 0 : int64_t(s.limit - s.charged());
        }
        }
    }
    template<class Function> operator Function() const { return {call, budget}; }
};

AoHardPlan plain(const HybridAoNativeOpaquePlan& p) {
    AoHardPlan o{};
    o.source = p.sourceId, o.view = p.sceneToken, o.still = p.staticSceneRevision, o.revision = p.geometryRevision;
    o.fence = int64_t(p.submissionFence), o.bytes = int64_t(p.stagingBytes), o.work = int64_t(p.stagingWork);
    o.triangles = p.triangles, o.models = uint32_t(p.chunks.size()), o.copies = uint32_t(p.instances.size());
    return o;
}
} // namespace

HybridAoNativeValidityLayout hybridAoNativeValidityLayout(uint32_t count) {
    const AoSteps s = nemi_fdg_ao_hard_steps(count);
    if (!s.work) return {};
    return {count, uint32_t(s.a), uint32_t(s.b), uint64_t(s.work)};
}

std::optional<HybridAoNativeOpaquePlan> makeHybridAoNativeOpaquePlan(gfx::Device& d, const HybridAoGpuGeometrySnapshot& v, uint64_t token, uint64_t stagingBudget,
                                                                     uint64_t workBudget) {
    auto cert = v.certificate;
    cert.uploadVersion = 1;
    if (!v.nativeOpaqueCandidate || !v.sourceId || !token || v.submissionFence != d.gpuSubmissionFence() || v.certificate.uploadVersion || cert.sceneToken != token ||
        !cert.valid() || cert.alphaCutoutCertified || cert.transmissionCertified || v.alphaAtlas || !v.receiverRegion.valid() || v.receiverRegion.enabled ||
        !v.sources.empty() || v.reactiveHistory.enabled() || v.chunks.empty() || v.instances.empty() || v.chunks.size() > 1024 || v.instances.size() > 1024 ||
        v.instances.size() > v.arenaInstances || !v.arenaTriangles || v.arenaTriangles > 4000000 || v.origin[0] != 0 || v.origin[1] != 0 || v.origin[2] != 0)
        return std::nullopt;
    std::vector<AoWish> wishes;
    std::vector<HybridAoGpuIndexedSource> sources;
    wishes.reserve(v.chunks.size()), sources.reserve(v.chunks.size());
    for (const auto& c : v.chunks) {
        if (c.sources.size() != 1) return std::nullopt;
        wishes.push_back({.id = c.id, .revision = c.geometryRevision, .key = c.spatialKey, .order = c.topologyRevision, .triangles = c.triangleCount,
                          .first = uint32_t(sources.size()), .count = 1, .none = 0});
        sources.push_back(c.sources.front());
    }
    std::optional<HybridAoNativeOpaquePlan> out(std::in_place);
    out->chunks.resize(v.chunks.size()), out->instances.resize(v.instances.size());
    AoHardAsk a{};
    a.source = v.sourceId, a.view = token, a.revision = cert.geometryRevision;
    a.still = v.staticSceneRevision == cert.geometryRevision ? v.staticSceneRevision : 0;
    a.memory = most(stagingBudget), a.work = most(workBudget), a.most_triangles = v.arenaTriangles, a.good = true;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    const AoHardPlan p = nemi_fdg_ao_hard_plan(door.door(), a, items(std::span(wishes)), items(std::span(sources)), items(std::span(v.instances)), items(std::span(out->chunks)),
                                               items(std::span(out->instances)));
    if (!p.triangles) return std::nullopt;
    out->sourceId = p.source, out->sceneToken = p.view, out->submissionFence = uint64_t(p.fence), out->stagingBytes = uint64_t(p.bytes);
    out->stagingWork = uint64_t(p.work), out->staticSceneRevision = p.still, out->geometryRevision = p.revision, out->triangles = p.triangles;
    return out;
}

bool encodeHybridAoNativeOpaqueStage(gfx::Device& d, gfx::ComputeHandle gather, gfx::ComputeHandle pack, const HybridAoNativeOpaquePlan& p,
                                     const HybridAoNativeOpaqueStage& stage) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_hard_stage(door.door(), id(gather), id(pack), plain(p), items(std::span(p.chunks)), value(stage.positions), value(stage.indices), value(stage.validity));
}

bool encodeHybridAoNativeValidityReduce(gfx::Device& d, gfx::ComputeHandle pipeline, HybridLightingBuffer perTriangle, const HybridAoNativeValidityBuffers& scratch,
                                        uint32_t triangles, uint64_t workBudget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_hard_all_right(door.door(), id(pipeline), value(perTriangle), value(scratch.a), value(scratch.b), value(scratch.global), triangles, most(workBudget));
}

bool dispatchHybridAoNativeOpaqueQuery(gfx::Device& d, gfx::ComputeHandle pipeline, const HybridAoNativeOpaquePublication& scene, uint64_t world, uint64_t token,
                                       HybridLightingBuffer rays, HybridLightingBuffer hits, uint32_t count, uint64_t workBudget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_hard_query(door.door(), id(pipeline), value(scene), world, token, value(rays), value(hits), count, most(workBudget));
}

namespace {
bool pairs(const HybridAoNativeOpaquePublication& native, const HybridAoSoftwareScene& s, uint64_t token) {
    return s.sceneToken == token && native.geometryRevision == s.sourceGeometryRevision && !s.cutout() && !s.transmission();
}
} // namespace

bool encodeHybridAoNativeOpaqueValidation(gfx::Device& d, gfx::ComputeHandle query, gfx::ComputeHandle softwareTrace, gfx::ComputeHandle compare,
                                          const HybridAoNativeOpaquePublication& native, const HybridAoSoftwareScene& software, uint64_t token,
                                          const HybridAoNativeOpaqueValidationBuffers& b, uint32_t count, float error, float tolerance, uint64_t workBudget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_hard_check(door.door(), id(query), id(softwareTrace), id(compare), value(native), traced(software), pairs(native, software, token), software.sourceId,
                                  token, value(b.rays), value(b.hits), value(b.reference), value(b.accepted), count, error, tolerance, most(workBudget));
}

// ---- scenes that the hardware built

struct HybridAoNativeOpaqueOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    std::shared_ptr<gfx::GpuAllocationBudget> ledger;
    AoHardState state{};
    std::array<uint32_t, 10> kernels{};
    std::array<AoHardRoom, 3> rooms{};
    std::array<HybridAoNativeOpaquePlan, 3> plans;   // what the rooms were built for; the buffers in them may be gone
    std::vector<uint32_t> bottoms = std::vector<uint32_t>(3 * 1024);

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), Kernels{door.device()}, Ledger{ledger.get()}, {&state, 1}, items(std::span(kernels)), items(std::span(rooms)), items(std::span(bottoms)), more...);
    }
};
HybridAoNativeOpaqueOwner::HybridAoNativeOpaqueOwner() = default;
HybridAoNativeOpaqueOwner::~HybridAoNativeOpaqueOwner() = default;

uint64_t HybridAoNativeOpaqueOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& r : kept_->rooms) n += uint64_t(r.bytes);
    return n;
}
HybridAoNativeOpaqueOwnerStats HybridAoNativeOpaqueOwner::stats() const {
    if (!kept_) return {};
    const AoHardState& s = kept_->state;
    return {HybridAoNativeOpaqueStatus(s.status), bytes(), uint64_t(s.staging), uint64_t(s.building), uint64_t(s.work), s.bottoms, s.copies, s.reused};
}

std::optional<HybridAoNativeOpaquePublication> HybridAoNativeOpaqueOwner::publish(gfx::Device& d, const HybridAoGpuGeometrySnapshot& snapshot, uint64_t token,
                                                                                  uint64_t memoryBudget, uint64_t workBudget) {
    using Status = HybridAoNativeOpaqueStatus;
    if (!kept_ || (!kept_->state.known && !kept_->state.busy && &kept_->door.device() != &d)) kept_ = std::make_unique<Kept>(d);
    Kept& k = *kept_;
    k.state = [&old = k.state] {
        AoHardState s{};
        s.busy = old.busy, s.broken = old.broken, s.known = old.known;
        return s;
    }();
    const auto refuse = [&](Status s) { k.state.status = int32_t(s); return std::nullopt; };
    if (k.state.busy || k.state.broken || &k.door.device() != &d) return refuse(Status::Quarantined);
    const uint64_t fence = d.gpuSubmissionFence();
    if (!memoryBudget || !fence || fence <= d.gpuCompletedFence()) return refuse(Status::InvalidSnapshot);
    auto plan = makeHybridAoNativeOpaquePlan(d, snapshot, token, memoryBudget, workBudget);
    if (!plan) return refuse(Status::InvalidSnapshot);
    k.state.known = true;
    if (!k.ledger) k.ledger = d.acquireGpuAllocationBudget();
    if (!k.ledger) return refuse(Status::BudgetExceeded);
    const AoHardPlan p = plain(*plan);
    int32_t same = -1;
    for (size_t i = 0; i < 3 && same < 0; ++i) {
        const auto& old = k.plans[i];
        if (k.rooms[i].ready && nemi_fdg_ao_hard_same(plain(old), items(std::span(old.chunks)), items(std::span(old.instances)), p, items(std::span(plan->chunks)),
                                                      items(std::span(plan->instances))))
            same = int32_t(i);
    }
    int which = -1;
    try {
        which = k.with(nemi_fdg_ao_hard_publish, p, items(std::span(plan->chunks)), items(std::span(plan->instances)), same, most(memoryBudget), most(workBudget));
    } catch (...) {
        if (!k.state.busy) throw;
        k.state.busy = false, k.state.status = int32_t(Status::BuildFailed);
        if (!d.gpuHealthy() || d.gpuSubmissionFence() != fence) k.state.broken = true, k.state.status = int32_t(Status::Quarantined);
    }
    if (which < 0) return std::nullopt;
    const AoHardRoom& r = k.rooms[size_t(which)];
    if (!k.state.reused) k.plans[size_t(which)] = std::move(*plan);
    return HybridAoNativeOpaquePublication{{r.top}, value(r.right), value(r.all), p.source, p.view, fence, p.revision, p.triangles, p.copies};
}
void HybridAoNativeOpaqueOwner::trimCompleted(uint64_t keepBytes) {
    if (kept_ && kept_->state.known) kept_->with(nemi_fdg_ao_hard_trim, most(keepBytes));
}
bool HybridAoNativeOpaqueOwner::canShutdown(uint64_t completed) const {
    return !kept_ || (!kept_->state.busy && !kept_->state.broken &&
                      std::none_of(kept_->rooms.begin(), kept_->rooms.end(), [&](const AoHardRoom& r) { return r.bytes && uint64_t(r.fence) > completed; }));
}
void HybridAoNativeOpaqueOwner::shutdownAfterGpuIdle() {
    if (kept_) kept_->with(nemi_fdg_ao_hard_drop);
    kept_.reset();
}

// ---- rays that the hardware goes along first

struct HybridAoNativeRays {
    HybridAoNativeRays(gfx::Device& d, int32_t kind) : door(d) { state.kind = kind; }
    gfx::DeviceDoor door;
    std::shared_ptr<gfx::GpuAllocationBudget> ledger;
    AoAheadState state{};
    std::array<uint32_t, 10> kernels{};
    std::array<AoAheadRoom, 3> rooms{};

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), Kernels{door.device()}, Ledger{ledger.get()}, {&state, 1}, items(std::span(kernels)), items(std::span(rooms)), more...);
    }
};

namespace {
using Rays = std::unique_ptr<HybridAoNativeRays>;

uint64_t bytesOf(const Rays& k) {
    uint64_t n = 0;
    if (k)
        for (const auto& r : k->rooms) n += uint64_t(r.bytes);
    return n;
}
bool mayGo(const Rays& k, uint64_t completed) { return !k || nemi_fdg_ao_ahead_can_go(k->door.door(), k->state, items(std::span(k->rooms)), most(completed)); }
void collectRays(const Rays& k, uint64_t completed) {
    if (k && k->state.known) k->with(nemi_fdg_ao_ahead_collect, most(completed));
}
void trimRays(const Rays& k) {
    if (k && k->state.known) k->with(nemi_fdg_ao_ahead_trim);
}
void dropRays(Rays& k) {
    if (k) k->with(nemi_fdg_ao_ahead_drop);
    k.reset();
}

bool runRays(Rays& kept, int32_t kind, gfx::Device& d, const HybridAoNativeOpaquePublication& native, const HybridAoSoftwareScene& software, uint64_t token,
             HybridLightingBuffer rays, HybridLightingBuffer found, uint32_t count, float error, float tolerance, uint64_t memoryBudget, uint64_t workBudget) {
    if (!kept || (!kept->state.known && &kept->door.device() != &d)) kept = std::make_unique<HybridAoNativeRays>(d, kind);
    HybridAoNativeRays& k = *kept;
    k.state.counts = false;
    if (&k.door.device() != &d) return false;
    AoAheadAsk a{};
    a.rays = value(rays), a.found = value(found), a.source = software.sourceId, a.view = token, a.count = count, a.memory = most(memoryBudget), a.work = most(workBudget);
    a.error = error, a.tolerance = tolerance, a.good = pairs(native, software, token);
    const AoHardScene hard = value(native);
    const AoTraceScene soft = traced(software);
    if (!nemi_fdg_ao_ahead_wanted(k.door.door(), k.state, a, hard, soft)) return false;
    k.state.known = true;
    if (!k.ledger) k.ledger = d.acquireGpuAllocationBudget();
    if (!k.ledger) return false;
    const uint64_t fence = d.gpuSubmissionFence();
    try {
        return k.with(nemi_fdg_ao_ahead_run, a, hard, soft);
    } catch (...) {
        if (!k.state.busy) throw;
        // Counts are only told: what the rays found stays right without them.
        return k.with(nemi_fdg_ao_ahead_finish, k.state.counting, int64_t(fence));
    }
}
} // namespace

HybridAoNativeAssistLayout hybridAoNativeAssistLayout(uint64_t rays, uint32_t maxVisits) {
    const AoAheadNeed n = nemi_fdg_ao_ahead_need(0, most(rays), maxVisits);
    if (!n.work) return {};
    return {uint32_t(rays), uint32_t(n.visits), uint64_t(n.bytes), uint64_t(n.work)};
}
HybridAoNativeAssistOwner::HybridAoNativeAssistOwner() = default;
HybridAoNativeAssistOwner::~HybridAoNativeAssistOwner() = default;
uint64_t HybridAoNativeAssistOwner::bytes() const { return bytesOf(kept_); }
void HybridAoNativeAssistOwner::collect(uint64_t completed) { collectRays(kept_, completed); }
void HybridAoNativeAssistOwner::trimCompleted() { trimRays(kept_); }
bool HybridAoNativeAssistOwner::canShutdown(uint64_t completed) const { return mayGo(kept_, completed); }
void HybridAoNativeAssistOwner::shutdownAfterGpuIdle() { dropRays(kept_); }
HybridAoNativeAssistCompleted HybridAoNativeAssistOwner::latest(uint64_t source, uint64_t revision) const {
    if (!source || !revision || !kept_) return {};
    const AoAheadNews& n = kept_->state.latest;
    if (n.source != source || n.revision != revision) return {};
    return {n.source, n.revision, n.view, uint64_t(n.fence), n.rays, n.a, n.b, n.c, n.d, n.valid};
}
bool HybridAoNativeAssistOwner::run(gfx::Device& d, const HybridAoNativeOpaquePublication& native, const HybridAoSoftwareScene& software, uint64_t token,
                                    HybridLightingBuffer rays, HybridLightingBuffer evidence, uint32_t count, float error, float tolerance, uint64_t memoryBudget,
                                    uint64_t workBudget, bool* countsSubmitted) {
    if (countsSubmitted) *countsSubmitted = false;
    const bool ok = runRays(kept_, 0, d, native, software, token, rays, evidence, count, error, tolerance, memoryBudget, workBudget);
    if (countsSubmitted) *countsSubmitted = kept_->state.counts;
    return ok;
}

HybridAoNativeDiagnosticLayout hybridAoNativeDiagnosticLayout(uint64_t rays) {
    const AoAheadNeed n = nemi_fdg_ao_ahead_need(1, most(rays), 0);
    if (!n.work) return {};
    return {uint32_t(rays), uint32_t(n.a), uint32_t(n.b), uint64_t(n.bytes), uint64_t(n.work)};
}
HybridAoNativeDiagnosticOwner::HybridAoNativeDiagnosticOwner() = default;
HybridAoNativeDiagnosticOwner::~HybridAoNativeDiagnosticOwner() = default;
uint64_t HybridAoNativeDiagnosticOwner::bytes() const { return bytesOf(kept_); }
void HybridAoNativeDiagnosticOwner::collect(uint64_t completed) { collectRays(kept_, completed); }
void HybridAoNativeDiagnosticOwner::trimCompleted() { trimRays(kept_); }
bool HybridAoNativeDiagnosticOwner::canShutdown(uint64_t completed) const { return mayGo(kept_, completed); }
void HybridAoNativeDiagnosticOwner::shutdownAfterGpuIdle() { dropRays(kept_); }
HybridAoNativeDiagnosticCompleted HybridAoNativeDiagnosticOwner::latest(uint64_t world) const {
    if (!world || !kept_ || kept_->state.latest.source != world) return {};
    const AoAheadNews& n = kept_->state.latest;
    return {n.source, n.view, uint64_t(n.fence), n.revision, n.a, n.b, n.c, n.d, n.rays, n.valid, n.whole};
}
bool HybridAoNativeDiagnosticOwner::submit(gfx::Device& d, const HybridAoNativeOpaquePublication& native, const HybridAoSoftwareScene& software, uint64_t token,
                                           HybridLightingBuffer rays, HybridLightingBuffer reference, uint32_t count, float error, float tolerance, uint64_t memoryBudget,
                                           uint64_t workBudget) {
    return runRays(kept_, 1, d, native, software, token, rays, reference, count, error, tolerance, memoryBudget, workBudget);
}

// ---- whether the hardware is worth it

struct HybridAoNativeAssistAdaptive::Kept {
    AoTrials state{};
    std::array<AoTrial, 8> trials{};
    HybridAoNativeAssistTimingKey key{};
};
HybridAoNativeAssistAdaptive::HybridAoNativeAssistAdaptive() : kept_(std::make_unique<Kept>()) {}
HybridAoNativeAssistAdaptive::~HybridAoNativeAssistAdaptive() = default;

void HybridAoNativeAssistAdaptive::reset(gfx::Device* d) {
    if (d)
        for (const auto& t : kept_->trials)
            if (t.tag) d->gpuScopeTimingRouter().cancel(uint64_t(t.tag));
    *kept_ = {};
}

namespace {
struct TakeTime {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int64_t tag) {
                    const auto sample = static_cast<gfx::Device*>(d)->gpuScopeTimingRouter().take(uint64_t(tag));
                    return !sample ? -1e300 : sample->valid ? sample->milliseconds : 0.0;
                },
                &device};
    }
};
struct CancelTime {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int64_t tag) { static_cast<gfx::Device*>(d)->gpuScopeTimingRouter().cancel(uint64_t(tag)); }, &device};
    }
};
} // namespace

bool HybridAoNativeAssistAdaptive::prepare(gfx::Device& d, const HybridAoNativeAssistTimingKey& key, uint64_t view) {
    if (!key.valid() || !view || !d.gpuHealthy()) return reset(&d), false;
    if (!(kept_->key == key) || view <= uint64_t(kept_->state.last)) reset(&d), kept_->key = key, kept_->state.known = true;
    kept_->state.last = int64_t(view);
    auto& trials = kept_->trials;
    try {
        if (std::any_of(trials.begin(), trials.end(), [](const AoTrial& t) { return t.tag != 0; })) d.gpuScopeTimingRouter().poll(d);
        const ThreadMemory memory;
        nemi_fdg_ao_trials_times({&kept_->state, 1}, items(std::span(trials)), int64_t(view), most(d.gpuCompletedFence()), TakeTime{d}, CancelTime{d});
    } catch (...) { return reset(&d), false; }
    return true;
}
bool HybridAoNativeAssistAdaptive::matchesView(const float (&vp)[16], int w, int h) const {
    const auto& k = kept_->key;
    return k.valid() && w > 0 && h > 0 && uint32_t(w) == k.fullWidth && uint32_t(h) == k.fullHeight && std::equal(k.viewProjection.begin(), k.viewProjection.end(), vp);
}
bool HybridAoNativeAssistAdaptive::canMeasure() const {
    return kept_->state.known && std::any_of(kept_->trials.begin(), kept_->trials.end(), [](const AoTrial& t) { return t.tag == 0; });
}
bool HybridAoNativeAssistAdaptive::choose(uint64_t view) { return nemi_fdg_ao_trials_choose({&kept_->state, 1}, items(std::span(kept_->trials)), int64_t(view)); }
void HybridAoNativeAssistAdaptive::record(gfx::Device& d, uint64_t tag, uint64_t fence, uint64_t view, bool assisted) {
    if (!tag) return;
    if (kept_->state.known && view == uint64_t(kept_->state.last) && fence && fence == d.gpuSubmissionFence() && d.gpuHealthy())
        for (auto& t : kept_->trials)
            if (!t.tag) return void(t = {int64_t(tag), int64_t(fence), int64_t(view), assisted});
    d.gpuScopeTimingRouter().cancel(tag);
}
HybridAoNativeAssistTimingReport HybridAoNativeAssistAdaptive::report(uint64_t source, uint64_t revision) const {
    const auto& k = kept_->key;
    if (!k.valid() || k.source != source || k.revision != revision) return {};
    const AoPaces p = nemi_fdg_ao_trials_paces(kept_->state);
    return {p.soft_ms, p.hard_ms, uint32_t(p.soft_samples), uint32_t(p.hard_samples), kept_->state.better};
}
} // namespace nemi::render::hybrid
