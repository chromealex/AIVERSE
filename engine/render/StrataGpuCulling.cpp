// The C++ side of engine/fledge/strata_cull.fdg, strata_mask.fdg and strata_scene_tree.fdg: kernels, rows and what comes back from the device.
// The kernels of the choice are engine/compute/shaders/strata_select.fdg.
#include "StrataGpuCulling.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/candidate_mask.h"
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/morton_tree.h"
#include "engine/compute/shaders/generated/strata_select.h"
#include "engine/compute/shaders/generated/wide_query.h"
#include "engine/fledge/Call.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuRadixSort.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <set>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {

template<class T> fl_arr_u32 words(std::span<const T> v) {
    static_assert(sizeof(T) % 4 == 0);
    return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(v.data())), int64_t(v.size_bytes() / 4)};
}
template<class T> fl_arr_f32 floats(std::span<const T> v) {
    static_assert(sizeof(T) % 4 == 0);
    return {const_cast<float*>(reinterpret_cast<const float*>(v.data())), int64_t(v.size_bytes() / 4)};
}
template<class T> std::span<const T> one(const T& x) { return {&x, 1}; }
template<class Array, class T> Array rows(std::vector<T>& v) { return {v.data(), int64_t(v.size())}; }
int64_t budget(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(gfx::BufferHandle h) { return int32_t(h.id); }
gfx::BufferHandle buffer(int32_t id) { return {uint32_t(id)}; }

struct Door : gfx::DeviceDoor {
    explicit Door(const gfx::Device& d) : DeviceDoor(const_cast<gfx::Device&>(d)) {}
    operator void*() { return door(); }
};

::CullView view(const GpuPassConfig& c) {
    ::CullView v{};
    v.revision = int64_t(c.temporalRevision), v.width = c.width, v.height = c.height;
    v.threshold = c.errorThresholdPixels, v.hysteresis = c.hysteresisFraction, v.most = c.maxOutputClusters, v.base_vertex = c.baseVertex;
    v.fallback_first = c.gpuFallbackFirstIndex, v.fallback_count = c.gpuFallbackIndexCount, v.fallback_base = c.gpuFallbackBaseVertex;
    v.pass = c.temporalPassId, v.nodes = c.temporalNodeCount, v.most_indices = c.maxRasterIndexCount;
    v.from_zero = c.clipDepthZeroToOne, v.frustum = c.frustumCull, v.fallback = c.gpuFallbackEnabled;
    return v;
}

::Chosen receipt(const GpuSelectionSubmission& s) {
    ::Chosen r{};
    r.frame = int64_t(s.frameSerial), r.ranges = id(s.ranges), r.counters = id(s.counters), r.draws = id(s.indirect);
    r.history = id(s.temporalState), r.offsets = id(s.casterOffsets);
    r.submission = int32_t(std::min<size_t>(s.submission, INT32_MAX)), r.route = int32_t(s.spatialMaintenance);
    r.most = s.capacity, r.instances = s.submittedInstances, r.with_history = s.temporalApplied, r.masked = s.spatialPrefilterApplied;
    return r;
}

GpuSelectionSubmission submission(const ::Chosen& r) {
    GpuSelectionSubmission s;
    s.ranges = buffer(r.ranges), s.counters = buffer(r.counters), s.indirect = buffer(r.draws);
    s.temporalState = buffer(r.history), s.casterOffsets = buffer(r.offsets);
    s.capacity = r.most, s.submittedInstances = r.instances, s.frameSerial = uint64_t(r.frame), s.submission = size_t(r.submission);
    s.temporalApplied = r.with_history, s.spatialPrefilterApplied = r.masked;
    s.spatialMaintenance = spatial::MortonSnapshotRoute(r.route);
    return s;
}

struct Buffers {
    std::array<int32_t, 13> ids{};
    explicit Buffers(const SpatialDiagnosticInput& i) {
        const auto all = i.handles();
        for (size_t k = 0; k < all.size(); ++k) ids[k] = id(all[k]);
        ids[12] = id(i.build.radixScratch);
    }
    operator fl_arr_int() { return {ids.data(), int64_t(ids.size())}; }
};

::MaskInput maskInput(const SpatialDiagnosticInput& i) {
    ::MaskInput m{};
    static_assert(sizeof m.update == sizeof i.persistent);
    std::memcpy(&m.update, &i.persistent, sizeof m.update);
    m.frame = int64_t(i.frameSerial), m.topology = int64_t(i.topologyRevision), m.bytes = budget(i.maxLogicalBytes), m.work = budget(i.maxBuildWork);
    m.metadata = id(i.metadata), m.store = int32_t(std::min(i.storageSlot, 99u)), m.certified = i.certified, m.verify = i.verifyNegativeMask;
    return m;
}

bool gated(void* gate, int32_t route) {
    const auto& ask = *static_cast<const SpatialRouteGate*>(gate);
    return !ask || ask(spatial::MortonSnapshotRoute(route));
}

} // namespace

uint64_t spatialDiagnosticLogicalBytes(const spatial::MortonBvhPlan& plan) { return uint64_t(nemi_fdg_mask_bytes(int32_t(plan.entries), false)); }
uint64_t spatialPersistentLogicalBytes(const spatial::MortonBvhPlan& plan) { return uint64_t(nemi_fdg_mask_bytes(int32_t(plan.entries), true)); }

GpuSceneInstance makeGpuSceneInstance(const mat4& objectToWorld,
                                     uint32_t primitiveIndex,
                                     uint32_t instanceToken, bool enabled) {
    GpuSceneInstance instance{};
    std::memcpy(instance.objectToWorld, objectToWorld.m,
                sizeof(instance.objectToWorld));
    instance.primitiveIndex = primitiveIndex;
    instance.instanceToken = instanceToken;
    instance.enabled = enabled ? 1u : 0u;
    return instance;
}

ViewConfig cpuReferenceView(const GpuPassConfig& pass,
                            const GpuSceneInstance& instance) {
    mat4 world{};
    std::memcpy(world.m, instance.objectToWorld, sizeof(world.m));
    ViewConfig reference{};
    reference.objectToClip = pass.viewProjection * world;
    reference.width = pass.width;
    reference.height = pass.height;
    reference.clipDepthZeroToOne = pass.clipDepthZeroToOne;
    reference.frustumCull = pass.frustumCull;
    reference.errorThresholdPixels = pass.errorThresholdPixels;
    reference.maxSelectedNodes = pass.maxOutputClusters;
    reference.hysteresisFraction=pass.hysteresisFraction;
    return reference;
}

bool compareGpuSelection(const ModelAsset& source,
                         const std::vector<GpuSceneInstance>& instances,
                         const GpuPassConfig& pass,
                         uint32_t pooledFirstIndex,
                         const GpuSelectionReadback& gpu,
                         std::string* error,
                         const std::vector<uint8_t>* previousRefined) {
    if (error) error->clear();
    auto fail = [&](const std::string& reason) {
        if (error) *error = reason;
        return false;
    };
    if (!gpu.valid() || gpu.counters.overflow || gpu.counters.invalid ||
        gpu.counters.produced != gpu.ranges.size())
        return fail("GPU range readback was incomplete, invalid or overflowed");
    if (source.primitives.empty() || instances.empty())
        return fail("empty Strata source or instance set");
    using Key = std::array<uint32_t, 7>;
    std::vector<Key> expected;
    std::vector<Key> actual;
    std::set<uint32_t> tokens;

    for (const auto& item : gpu.ranges) {
        actual.push_back({item.instanceToken, item.gpuFirstIndex,
                          item.indexCount, item.materialGroup,
                          item.nodeIndex, item.primitiveIndex,
                          item.localFirstIndex});
    }
    if(!std::isfinite(pass.hysteresisFraction) ||
       pass.hysteresisFraction<0.f || pass.hysteresisFraction>.45f)
        return fail("GPU temporal policy invalid for CPU reference");
    std::vector<uint64_t> primitiveIndexOffsets(source.primitives.size());
    std::vector<uint64_t> primitiveNodeOffsets(source.primitives.size());
    uint64_t indexCursor = 0, nodeCursor = 0;
    for (size_t i = 0; i < source.primitives.size(); ++i) {
        primitiveIndexOffsets[i] = indexCursor;
        primitiveNodeOffsets[i] = nodeCursor;
        indexCursor += source.primitives[i].geometry.indices.size();
        nodeCursor += source.primitives[i].geometry.nodes.size();
        if (indexCursor + uint64_t(pooledFirstIndex) >
                std::numeric_limits<uint32_t>::max() ||
            nodeCursor > std::numeric_limits<uint32_t>::max())
            return fail("Strata source exceeds GPU index/node address range");
    }
    if(previousRefined && previousRefined->size()!=nodeCursor)
        return fail("previous GPU temporal mask does not match source metadata nodes");
    for (const auto& instance : instances) {
        if (!instance.enabled) continue;
        if (!instance.instanceToken ||
            !tokens.insert(instance.instanceToken).second ||
            instance.primitiveIndex >= source.primitives.size())
            return fail("GPU instance token or primitive reference invalid");
        const auto& p = source.primitives[instance.primitiveIndex];
        ViewPlan cpu;
        std::string reason;
        ViewConfig cpuView=cpuReferenceView(pass,instance);
        std::vector<uint8_t> localHistory;
        if(previousRefined){
            const size_t begin=size_t(primitiveNodeOffsets[instance.primitiveIndex]);
            localHistory.assign(previousRefined->begin()+begin,
                previousRefined->begin()+begin+p.geometry.nodes.size());
            cpuView.previousRefined=&localHistory;
        }
        if (!planView(p.geometry,cpuView,cpu,&reason))
            return fail("CPU reference selection failed: " + reason);
        // CPU can decide to retain a resident parent under budget pressure.
        // GPU emits overflow instead, so those cases are not equivalent.
        if (cpu.budgetExceeded)
            return fail("CPU reference used a budget fallback; not GPU-parity comparable");
        for (const auto& range : cpu.ranges) {
            const uint64_t offset = uint64_t(pooledFirstIndex) +
                primitiveIndexOffsets[instance.primitiveIndex] + range.firstIndex;
            const uint64_t node = primitiveNodeOffsets[instance.primitiveIndex] +
                range.node;
            if (offset > std::numeric_limits<uint32_t>::max() ||
                node > std::numeric_limits<uint32_t>::max())
                return fail("CPU reference output address overflow");
            expected.push_back({
                instance.instanceToken, uint32_t(offset), range.indexCount,
                range.materialGroup, uint32_t(node), instance.primitiveIndex,
                range.firstIndex
            });
        }
    }
    std::sort(expected.begin(), expected.end());
    std::sort(actual.begin(), actual.end());
    if (expected != actual)
        return fail("Strata GPU/CPU visible cluster mismatch: expected " +
                    std::to_string(expected.size()) + " vs GPU " +
                    std::to_string(actual.size()) + " ranges");
    return true;
}

struct GpuClusterCulling::State {
    static constexpr size_t kFrames = 3, kSlots = 3 * 64, kHistories = 256, kStores = 3;
    gfx::Device* owner = nullptr;
    std::array<gfx::ComputeHandle, 3> kernels{};   // choose, clear, check
    std::vector<::CullSlot> slots = std::vector<::CullSlot>(kSlots);
    std::vector<uint32_t> kept = std::vector<uint32_t>(kSlots * 32);
    std::vector<int64_t> frames = std::vector<int64_t>(kFrames), historyFrames = std::vector<int64_t>(kHistories * kFrames), counts = std::vector<int64_t>(21);
    std::vector<int32_t> used = std::vector<int32_t>(kFrames), historyBuffers = std::vector<int32_t>(kHistories * kFrames);
    std::vector<::CullHistory> histories = std::vector<::CullHistory>(kHistories);
    // Of the mask.
    spatial::GpuKernelSet tree, search, mark, mend;
    spatial::GpuRadixSort sort;
    std::vector<uint32_t> maskKernels;
    std::vector<::MaskLease> leases = std::vector<::MaskLease>(kStores);
    std::vector<int32_t> maskBuffers = std::vector<int32_t>(kStores * 12);
    std::vector<float> domains = std::vector<float>(kStores * 8);

    bool ready(gfx::Device& d, bool draws) {
        if (owner && owner != &d) return false;
        const auto make = [&](gfx::ComputeHandle& to, const compute::Kernel& kernel, const char* label) {
            if (!to.valid()) to = compute::createPipeline(d, kernel, label);
            return to.valid();
        };
        owner = &d;
        return make(kernels[0], compute::strata_select::selectClusters(), "STRATA cluster selection") &&
               (!draws || (make(kernels[1], compute::strata_select::clear(), "STRATA clear") && make(kernels[2], compute::strata_select::finish(), "STRATA selection check")));
    }
    bool masksReady(gfx::Device& d) {
        if (owner && owner != &d) return false;
        if (!maskKernels.empty()) return true;
        owner = &d;
        namespace k = compute;
        if (!spatial::gpuKernelSupported(d, 4) ||
            !tree.create(d, {k::morton_tree::keys(), k::morton_tree::mergeRuns(), k::morton_tree::place(), k::morton_tree::leaves(), k::morton_tree::trees()}, "STRATA tree") ||
            !search.create(d, {k::flat_query::reset(), k::wide_query::query()}, "STRATA tree search") ||
            !mark.create(d, {k::flat_query::reset(), k::candidate_mask::mark()}, "STRATA mask") ||
            !mend.create(d, {k::morton_tree::invert(), k::morton_tree::clear(), k::morton_tree::mark(), k::morton_tree::updateLeaves(), k::morton_tree::updateTrees(),
                             k::morton_tree::packNodes()}, "STRATA tree upkeep"))
            return false;
        sort.initialize(d); // without it a tree sorts by merging
        for (auto set : {tree.kernels(), sort.kernels(), search.kernels(), mark.kernels(), mend.kernels()})
            for (auto h : set) maskKernels.push_back(h.id);
        return true;
    }
    fl_arr_MaskLease leaseRows() { return rows<fl_arr_MaskLease>(leases); }
};
// The rows of a State in the order in which the exports take them.
#define CULL_ROWS(s) words(std::span<const gfx::ComputeHandle>((s).kernels)), rows<fl_arr_CullSlot>((s).slots), rows<fl_arr_u32>((s).kept), rows<fl_arr_long>((s).frames), rows<fl_arr_int>((s).used), \
    rows<fl_arr_CullHistory>((s).histories), rows<fl_arr_long>((s).historyFrames), rows<fl_arr_int>((s).historyBuffers), rows<fl_arr_long>((s).counts)
#define MASK_ROWS(s) rows<fl_arr_u32>((s).maskKernels), (s).leaseRows(), rows<fl_arr_int>((s).maskBuffers), rows<fl_arr_f32>((s).domains)
#define RECEIPT_ROWS(s) rows<fl_arr_CullSlot>((s).slots), rows<fl_arr_long>((s).frames), rows<fl_arr_int>((s).used)
#define RECEIPT_ROWS_KEPT(s) rows<fl_arr_CullSlot>((s).slots), rows<fl_arr_u32>((s).kept), rows<fl_arr_long>((s).frames), rows<fl_arr_int>((s).used)

struct SpatialSceneStores::State {
    std::vector<::SceneStore> stores = std::vector<::SceneStore>(3);
    std::vector<int32_t> buffers = std::vector<int32_t>(3 * 12), next = std::vector<int32_t>(1);
    std::vector<uint64_t> names;
    std::vector<float> boxes, domains = std::vector<float>(3 * 8);
};
#define STORE_ROWS(s, l) rows<fl_arr_SceneStore>((s).stores), rows<fl_arr_int>((s).buffers), rows<fl_arr_u64>((s).names), rows<fl_arr_f32>((s).boxes), rows<fl_arr_f32>((s).domains), \
    rows<fl_arr_int>((s).next), storeLimits(l)

namespace {
::SceneLimits storeLimits(const SpatialSnapshotGpuLimits& l) {
    ::SceneLimits out{};
    out.bytes = budget(l.maxAccelerationBytes), out.work = budget(l.maxMaintenanceWork), out.capacity = int32_t(l.capacity), out.verify = l.verifyNegativeMask;
    return out;
}
::SceneSource sceneSource(const SpatialSceneSource& s) {
    ::SceneSource out{};
    out.owner = uint64_t(uintptr_t(s.owner)), out.model = uint64_t(uintptr_t(s.model)), out.asset = uint64_t(uintptr_t(s.asset));
    out.revision = s.revision, out.scene = s.scene, out.epoch = s.epoch, out.metadata = id(s.metadata);
    return out;
}
} // namespace

SpatialSceneStores::SpatialSceneStores(SpatialSnapshotGpuLimits limits) : limits_(limits), state_(std::make_unique<State>()) {
    if (limits.capacity > 4096) return; // nothing is taken then
    state_->names.resize(size_t(limits.capacity) * 3 * 2);
    state_->boxes.resize(size_t(limits.capacity) * 3 * 8);
}
SpatialSceneStores::~SpatialSceneStores() = default;
uint64_t SpatialSceneStores::bytes() const {
    uint64_t sum = 0;
    for (const auto& s : state_->stores) sum += uint64_t(s.bytes);
    return sum;
}

bool spatialSceneBoxes(std::span<const spatial::GpuBounds> local, const std::vector<GpuSceneInstance>& instances, const GpuPassConfig& pass, SpatialSceneBoxes& out) {
    if (instances.empty() || instances.size() > 4096 || local.size() != instances.size()) return false;
    SpatialSceneBoxes next;
    next.bounds.resize(instances.size());
    const std::span<const GpuSceneInstance> all(instances);
    const ThreadMemory memory;
    if (!nemi_fdg_strata_scene(floats(local), floats(all), words(all), view(pass), floats(one(pass.viewProjection)), floats(std::span<const spatial::GpuBounds>(next.bounds)),
                               floats(one(next.domain)), floats(one(next.query))))
        return false;
    out = std::move(next);
    return true;
}

GpuClusterCulling::GpuClusterCulling() : state_(std::make_unique<State>()) {}
GpuClusterCulling::~GpuClusterCulling() = default;

bool GpuClusterCulling::choose(gfx::Device& dev, int kind, gfx::BufferHandle metadata, std::span<const GpuSceneInstance> instances, const GpuPassConfig& config, uint64_t frame,
                               const SpatialDiagnosticInput* input, const BatchMaskSlice* slice, GpuSelectionSubmission& out) {
    State& s = *state_;
    const auto backend = dev.info().backend;
    if (backend != gfx::Backend::Metal && backend != gfx::Backend::Vulkan) return false;
    const bool healthy = dev.gpuHealthy();
    if ((healthy || kind == CullKind_Plain) && (!s.ready(dev, (backend == gfx::Backend::Vulkan && kind != CullKind_Caster) || config.hysteresisFraction > 0.f) || (input && !s.masksReady(dev)))) return false;
    if (s.owner && s.owner != &dev) return false;
    ::CullSlice part{};
    if (slice) {
        part.frame = int64_t(slice->frame), part.fence = int64_t(slice->fence), part.mask = id(slice->mask), part.metadata = id(slice->metadata);
        part.route = int32_t(slice->route), part.count = slice->count, part.ordinal = slice->ordinal;
    }
    static const SpatialDiagnosticInput nothing{};
    const SpatialDiagnosticInput& from = input ? *input : nothing;
    ::MaskInput mask = maskInput(from);
    Buffers buffers(from);
    ::Chosen chosen{};
    Door door(dev);
    const ThreadMemory memory;
    if (!nemi_fdg_cull_choose(door, CULL_ROWS(s), MASK_ROWS(s), ::CullKind(kind), id(metadata), floats(instances), words(instances), view(config),
                              floats(one(config.viewProjection)), words(one(config.viewProjection)), int64_t(frame), part, {&mask, input ? 1 : 0}, buffers,
                              floats(one(from.domain)), floats(one(from.query)), words(one(from.query)), {&chosen, 1}))
        return false;
    out = submission(chosen);
    return true;
}

bool GpuClusterCulling::dispatch(gfx::Device& dev, gfx::BufferHandle metadata, const std::vector<GpuSceneInstance>& instances, const GpuPassConfig& config, uint64_t frame,
                                 GpuSelectionSubmission& out) {
    return choose(dev, CullKind_Plain, metadata, instances, config, frame, nullptr, nullptr, out);
}
bool GpuClusterCulling::dispatchCompleteCasterFrontier(gfx::Device& dev, gfx::BufferHandle metadata, const GpuSceneInstance& instance, const GpuPassConfig& config,
                                                       GpuSelectionSubmission& out) {
    return choose(dev, CullKind_Caster, metadata, one(instance), config, dev.frameSerial(), nullptr, nullptr, out);
}
bool GpuClusterCulling::dispatchSpatialDiagnostic(gfx::Device& dev, gfx::BufferHandle metadata, const std::vector<GpuSceneInstance>& instances, const GpuPassConfig& config,
                                                  const SpatialDiagnosticInput& input, GpuSelectionSubmission& out) {
    out = {};
    return choose(dev, CullKind_Masked, metadata, instances, config, input.frameSerial, &input, nullptr, out);
}
bool GpuClusterCulling::dispatchVerifiedSpatialIndirectProbe(gfx::Device& dev, gfx::BufferHandle metadata, const GpuSceneInstance& instance, const GpuPassConfig& config,
                                                             const SpatialDiagnosticInput& input, GpuSelectionSubmission& out) {
    out = {};
    return choose(dev, CullKind_Probe, metadata, one(instance), config, input.frameSerial, &input, nullptr, out);
}
bool GpuClusterCulling::dispatchBatchMaskDiagnostic(gfx::Device& dev, gfx::BufferHandle metadata, const GpuSceneInstance& instance, const GpuPassConfig& config,
                                                    const BatchMaskSlice& slice, GpuSelectionSubmission& out, bool production, bool guardedProbe) {
    out = {};
    if (production && guardedProbe) return false;
    const auto kind = production ? CullKind_Production : guardedProbe ? CullKind_GuardedSlice : CullKind_Slice;
    return choose(dev, kind, metadata, one(instance), config, slice.frame, nullptr, &slice, out);
}

bool GpuClusterCulling::canPrepareSpatialDiagnostic(const gfx::Device& dev, const SpatialDiagnosticInput& input) const {
    State& s = *state_;
    if (s.owner && s.owner != &dev) return false;
    Buffers buffers(input);
    Door door(dev);
    const SmallMemory memory;
    return nemi_fdg_cull_free(door, s.leaseRows(), rows<fl_arr_int>(s.maskBuffers), rows<fl_arr_f32>(s.domains), maskInput(input), buffers);
}
void GpuClusterCulling::invalidateSpatialDiagnostic() {
    const SmallMemory memory;
    nemi_fdg_cull_forget(state_->leaseRows());
}

bool GpuClusterCulling::dispatchSpatialScene(gfx::Device& dev, SpatialSceneStores& stores, const SpatialSceneSource& source, const std::vector<GpuSceneInstance>& instances,
                                             const SpatialSceneBoxes& boxes, const GpuPassConfig& config, const SpatialRouteGate& gate, GpuSelectionSubmission& out) {
    out = {};
    State& s = *state_;
    if (instances.empty() || instances.size() != boxes.bounds.size() || instances.size() > stores.limits_.capacity || stores.limits_.capacity > 4096) return false;
    if (!s.ready(dev, dev.info().backend == gfx::Backend::Vulkan) || !s.masksReady(dev)) return false;
    const std::span<const GpuSceneInstance> all(instances);
    ::Chosen chosen{};
    Door door(dev);
    const ThreadMemory memory;
    if (!nemi_fdg_scene_choose(door, CULL_ROWS(s), MASK_ROWS(s), STORE_ROWS(*stores.state_, stores.limits_), sceneSource(source), floats(all), words(all), view(config),
                               floats(one(config.viewProjection)), words(one(config.viewProjection)), floats(std::span<const spatial::GpuBounds>(boxes.bounds)),
                               floats(one(boxes.domain)), floats(one(boxes.query)), {gated, const_cast<SpatialRouteGate*>(&gate)}, {&chosen, 1}))
        return false;
    out = submission(chosen);
    return true;
}
bool GpuClusterCulling::prepareBatchMask(gfx::Device& dev, SpatialSceneStores& stores, const SpatialSceneSource& source, const std::vector<GpuSceneInstance>& instances,
                                         const SpatialSceneBoxes& boxes, const SpatialRouteGate& gate, BatchMaskSlice& out) {
    State& s = *state_;
    if (instances.empty() || instances.size() != boxes.bounds.size() || instances.size() > stores.limits_.capacity || stores.limits_.capacity > 4096) return false;
    if (!s.masksReady(dev)) return false;
    int32_t route = 0;
    Door door(dev);
    const ThreadMemory memory;
    const int32_t at = nemi_fdg_scene_mask(door, MASK_ROWS(s), STORE_ROWS(*stores.state_, stores.limits_), sceneSource(source), words(std::span<const GpuSceneInstance>(instances)),
                                           floats(std::span<const spatial::GpuBounds>(boxes.bounds)), floats(one(boxes.domain)), floats(one(boxes.query)),
                                           {gated, const_cast<SpatialRouteGate*>(&gate)}, {&route, 1});
    if (at < 0) return false;
    out = {buffer(stores.state_->buffers[size_t(at) * 12 + 8]), source.metadata, uint32_t(instances.size()), 0, dev.frameSerial(), dev.gpuSubmissionFence(),
           spatial::MortonSnapshotRoute(route)};
    return true;
}
void GpuClusterCulling::invalidate(SpatialSceneStores& stores) {
    const SmallMemory memory;
    nemi_fdg_scene_forget(state_->leaseRows(), rows<fl_arr_SceneStore>(stores.state_->stores));
}
bool GpuClusterCulling::shutdown(gfx::Device& dev, SpatialSceneStores& stores) {
    if (state_->owner && state_->owner != &dev) return false;
    {
        Door door(dev);
        const ThreadMemory memory;
        if (!nemi_fdg_scene_drop(door, rows<fl_arr_SceneStore>(stores.state_->stores), rows<fl_arr_int>(stores.state_->buffers))) return false;
    }
    auto& s = *stores.state_;
    std::fill(s.stores.begin(), s.stores.end(), ::SceneStore{});
    std::fill(s.buffers.begin(), s.buffers.end(), 0);
    s.next[0] = 0;
    shutdown(dev);
    return true;
}

bool GpuClusterCulling::requestReadback(
    gfx::Device& dev, const GpuSelectionSubmission& submission,
    GpuSelectionReadbackFn callback) {
    if (!callback) return false;
    const auto reject = [&]() {
        GpuSelectionReadback failed;
        callback(std::move(failed));
        return false;
    };
    {
        Door door(dev);
        const SmallMemory memory;
        if (state_->owner != &dev || !submission.valid() || !nemi_fdg_cull_holds(door, RECEIPT_ROWS(*state_), receipt(submission), 0)) return reject();
    }
    struct Pending {
        GpuSelectionReadbackFn callback;
        std::vector<uint8_t> counters;
        std::vector<uint8_t> ranges;
        bool countersReady = false, rangesReady = false, delivered = false;
    };
    auto pending = std::make_shared<Pending>();
    pending->callback = std::move(callback);
    const auto maybeComplete = [](const std::shared_ptr<Pending>& state) {
        if (!state->countersReady || !state->rangesReady ||
            state->delivered) return;
        state->delivered = true;
        GpuSelectionReadback result;
        if (state->counters.size() == sizeof(GpuSelectionCounters)) {
            std::memcpy(&result.counters, state->counters.data(),
                        sizeof(result.counters));
            const size_t produced = result.counters.produced;
            if (result.counters.invalid) {
                result.status = GpuSelectionReadback::Status::Invalid;
            } else if (result.counters.overflow ||
                       produced > state->ranges.size() /
                           sizeof(GpuSelectedCluster)) {
                result.status = GpuSelectionReadback::Status::Overflow;
            } else if (state->ranges.size() % sizeof(GpuSelectedCluster) == 0) {
                result.status = GpuSelectionReadback::Status::Valid;
                result.ranges.resize(produced);
                if (produced)
                    std::memcpy(result.ranges.data(), state->ranges.data(),
                                produced * sizeof(GpuSelectedCluster));
            }
        }
        state->callback(std::move(result));
    };
    const bool first = dev.readBufferAsync(
        submission.counters, sizeof(GpuSelectionCounters),
        [pending, maybeComplete](std::vector<uint8_t> bytes) {
            pending->counters = std::move(bytes);
            pending->countersReady = true;
            maybeComplete(pending);
        });
    const bool second = first && dev.readBufferAsync(
        submission.ranges, size_t(submission.capacity) * sizeof(GpuSelectedCluster),
        [pending, maybeComplete](std::vector<uint8_t> bytes) {
            pending->ranges = std::move(bytes);
            pending->rangesReady = true;
            maybeComplete(pending);
        });
    if (!second) {
        pending->countersReady = pending->rangesReady = true;
        pending->counters.clear();
        pending->ranges.clear();
        maybeComplete(pending);
        return false;
    }
    return true;
}

bool GpuClusterCulling::requestVerifiedSpatialIndirectReadback(gfx::Device& dev, const GpuSelectionSubmission& s, std::function<void(std::vector<uint8_t>)> callback) {
    if (!callback) return false;
    int32_t draws = 0;
    if (state_->owner == &dev) {
        Door door(dev);
        const SmallMemory memory;
        draws = nemi_fdg_cull_holds(door, RECEIPT_ROWS(*state_), receipt(s), 2);
    }
    if (!draws) {
        callback({});
        return false;
    }
    // The device may refuse at once, and may call back before it returns: the caller hears it once.
    struct Delivery {
        bool delivered = false;
        std::function<void(std::vector<uint8_t>)> fn;
    };
    auto delivery = std::make_shared<Delivery>();
    delivery->fn = std::move(callback);
    const auto complete = [delivery](std::vector<uint8_t> bytes) {
        if (delivery->delivered) return;
        delivery->delivered = true;
        delivery->fn(std::move(bytes));
    };
    const bool accepted = dev.readBufferAsync(buffer(draws), size_t(s.capacity) * sizeof(gfx::DrawIndexedIndirectCommand), complete);
    if (!accepted) complete({});
    return accepted;
}

bool GpuClusterCulling::ownsCompleteCasterFrontier(const gfx::Device& dev, const GpuSelectionSubmission& s) const noexcept {
    if (state_->owner != &dev || !s.valid()) return false;
    Door door(dev);
    const SmallMemory memory;
    return nemi_fdg_cull_holds(door, RECEIPT_ROWS(*state_), receipt(s), 1) != 0;
}
bool GpuClusterCulling::ownsVerifiedMetalSelection(const gfx::Device& dev, const GpuSelectionSubmission& s, gfx::BufferHandle metadata, const GpuSceneInstance& instance,
                                                   const GpuPassConfig& pass) const {
    if (state_->owner != &dev || !s.valid()) return false;
    Door door(dev);
    const ThreadMemory memory;
    return nemi_fdg_cull_holds_metal(door, RECEIPT_ROWS_KEPT(*state_), receipt(s), id(metadata), words(one(instance)), view(pass), words(one(pass.viewProjection)));
}
bool GpuClusterCulling::ownsSpatialBatchIndirect(const gfx::Device& dev, gfx::BufferHandle commands, gfx::BufferHandle metadata, uint32_t capacity, uint32_t primitive, uint32_t token,
                                                 uint32_t fallbackFirst, uint32_t fallbackCount, int32_t baseVertex, const mat4& world, const mat4& projection, int width,
                                                 int height) const noexcept {
    if (state_->owner != &dev) return false;
    Door door(dev);
    const SmallMemory memory;
    return nemi_fdg_cull_holds_draws(door, RECEIPT_ROWS_KEPT(*state_), {id(commands), id(metadata), capacity, primitive, token, fallbackFirst, fallbackCount, baseVertex, width, height},
                                     words(one(world)), words(one(projection)));
}
uint32_t GpuClusterCulling::boundedRasterIndices(const gfx::Device& dev, gfx::BufferHandle commands, gfx::BufferHandle metadata, uint32_t capacity, uint32_t primitive, uint32_t token,
                                                 uint32_t fallbackFirst, uint32_t fallbackCount, int32_t baseVertex) const noexcept {
    if (state_->owner != &dev) return 0;
    Door door(dev);
    const SmallMemory memory;
    return uint32_t(nemi_fdg_cull_bounded(door, RECEIPT_ROWS(*state_), {id(commands), id(metadata), capacity, primitive, token, fallbackFirst, fallbackCount, baseVertex, 0, 0}));
}

GpuTemporalStats GpuClusterCulling::temporalStats() const {
    const auto& c = state_->counts;
    GpuTemporalStats t;
    t.retainedBytes = size_t(c[0]), t.histories = size_t(c[1]), t.submitted = uint64_t(c[2]), t.coldStarts = uint64_t(c[3]), t.expired = uint64_t(c[4]);
    t.refused = uint64_t(c[5]), t.peakRetainedBytes = size_t(c[6]), t.peakHistories = size_t(c[7]), t.successfulDispatches = uint64_t(c[8]);
    t.peakSubmissionsPerFrameSlot = size_t(c[9]), t.computeBeginAttempts = uint64_t(c[10]), t.computeEncodersOpened = uint64_t(c[11]);
    t.computeBeginFailures = uint64_t(c[12]), t.computeDispatchAttempts = uint64_t(c[13]), t.computeDispatchAccepted = uint64_t(c[14]);
    t.computeDispatchFailures = uint64_t(c[15]), t.computeGroupsRequested = uint64_t(c[16]), t.temporalResetDispatches = uint64_t(c[17]);
    t.selectionDispatches = uint64_t(c[18]), t.indirectClearDispatches = uint64_t(c[19]), t.safetyDispatches = uint64_t(c[20]);
    return t;
}

void GpuClusterCulling::shutdown(gfx::Device& dev) {
    State& s = *state_;
    if (s.owner && s.owner != &dev) return;
    {
        Door door(dev);
        const ThreadMemory memory;
        nemi_fdg_cull_drop(door, rows<fl_arr_CullSlot>(s.slots), rows<fl_arr_int>(s.historyBuffers));
    }
    for (auto* set : {&s.tree, &s.search, &s.mark, &s.mend}) set->shutdown(dev);
    s.sort.shutdown(dev);
    for (auto kernel : s.kernels)
        if (kernel.valid()) dev.destroyCompute(kernel);
    state_ = std::make_unique<State>();
}
} // namespace nemi::render::strata
