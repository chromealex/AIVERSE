// Calls ao_passes.fdg, ao_frames.fdg, ao_steady.fdg and ao_ring.fdg for the pictures with shadows in corners.
#include "engine/render/LumaWeaveHybridAoComposite.h"
#include "engine/render/LumaWeaveHybridAoGeometryRing.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstring>

namespace nemi::render::hybrid {
using namespace fledge::detail;

namespace {
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(gfx::ComputeHandle h) { return int32_t(h.id); }

template<class T> Items numbers(const T& uniforms) { return items(std::span(reinterpret_cast<const float*>(&uniforms), sizeof uniforms / 4)); }
template<class T> Items words(const T& uniforms) { return items(std::span(reinterpret_cast<const uint32_t*>(&uniforms), sizeof uniforms / 4)); }

AoTraceScene traced(const HybridAoSoftwareScene& s) {
    AoTraceScene t{};
    t.nodes = value(s.nodes), t.triangles = value(s.triangles), t.copies = value(s.instances), t.holes = value(s.alphaTriangles), t.texels = value(s.alphaTexels);
    t.node_count = s.nodeCount, t.triangle_count = s.triangleCount, t.visits = s.maxVisits, t.root = s.rootIndex, t.copy_count = s.instanceCount;
    t.texel_count = s.alphaTexelCount, t.source = s.historySource;
    t.origin = {s.origin[0], s.origin[1], s.origin[2]};
    t.pad = s.boundsPadding, t.error = s.distanceError, t.edge_guard = s.barycentricGuard, t.side_guard = s.parallelGuard, t.through = s.transmissionTolerance;
    t.good = s.valid(), t.fence = int64_t(s.submissionFence), t.visit_work = int64_t(s.visitWork());
    return t;
}

// The order is that of the numbers in ao_frames.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    switch (which) {
    case 0: return createHybridAoReceivers(d);
    case 1: return createHybridAoRays(d);
    case 8: return createHybridAoWeighted(d);
    case 9: return createHybridAoTemporal(d);
    case 10: return createHybridAoPoseHistoryBounds(d);
    default: return createHybridAoSoftwareTrace(d, which - 2 & 1, which - 2 & 6, which - 2 & 4);
    }
}
int32_t traceKernel(const HybridAoSoftwareScene& s) { return 2 + int32_t(s.instanced()) + (s.transmission() ? 4 : s.cutout() ? 2 : 0); }

struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t which) { return id(made(*static_cast<gfx::Device*>(d), which)); }, &device};
    }
};
struct MovedKernel {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t) { return id(createHybridAoRigidMotion(*static_cast<gfx::Device*>(d))); }, &device};
    }
};
} // namespace

// ---- single steps

bool dispatchHybridAoReceivers(gfx::Device& dev, gfx::ComputeHandle p, gfx::TextureHandle depth, gfx::TextureHandle surface, HybridLightingBuffer out,
                               const HybridAoReceiverParams& u, uint64_t budget) {
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_places(door.door(), id(p), int32_t(depth.id), int32_t(surface.id), value(out), numbers(u), words(u), most(budget));
}

bool dispatchHybridAoRays(gfx::Device& dev, gfx::ComputeHandle p, HybridLightingBuffer receivers, HybridLightingBuffer rays, HybridLightingBuffer ranges, uint32_t count,
                          uint32_t perReceiver, uint32_t frame, uint64_t budget) {
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_rays(door.door(), id(p), value(receivers), value(rays), value(ranges), count, perReceiver, frame, most(budget));
}

bool dispatchHybridAoWeighted(gfx::Device& dev, gfx::ComputeHandle p, HybridLightingBuffer evidence, HybridLightingBuffer rays, HybridLightingBuffer ranges,
                              HybridLightingBuffer output, const uint32_t (&counts)[4], uint64_t budget) {
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_sums(door.door(), id(p), value(evidence), value(rays), value(ranges), value(output), items(std::span(counts)), most(budget));
}

bool dispatchHybridAoSoftwareTrace(gfx::Device& dev, gfx::ComputeHandle p, const HybridAoSoftwareScene& s, HybridLightingBuffer rays, HybridLightingBuffer output,
                                   uint32_t count, float error, float tolerance, uint64_t work, HybridLightingBuffer prefixRays, HybridLightingBuffer prefixEvidence,
                                   HybridLightingBuffer decisions) {
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_trace(door.door(), id(p), traced(s), value(rays), value(output), count, error, tolerance, most(work), value(prefixRays), value(prefixEvidence),
                             value(decisions));
}

bool dispatchHybridAoTemporal(gfx::Device& dev, gfx::ComputeHandle p, HybridLightingBuffer raw, HybridLightingBuffer receivers, HybridLightingBuffer prev,
                              HybridLightingBuffer out, const HybridAoTemporalUniforms& u, uint64_t budget, HybridLightingBuffer motion) {
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_mix(door.door(), id(p), value(raw), value(receivers), value(prev), value(out), value(motion), numbers(u), words(u), most(budget));
}

bool encodeHybridAoPoseHistoryBounds(gfx::Device& d, gfx::ComputeHandle pipeline, const HybridAoPoseHistoryInput& in, const HybridAoReactiveHistory& proof,
                                     HybridLightingBuffer target, uint32_t pixels) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_ao_posed(door.door(), id(pipeline), value(in.nodes), in.nodeCount, items(std::span(in.packet.leaves)), int32_t(in.packet.count),
                             {in.origin[0], in.origin[1], in.origin[2]}, proof.halo, in.matches(proof, d.gpuSubmissionFence()), value(target), pixels);
}

bool dispatchHybridAoComposite(gfx::Device& dev, gfx::ComputeHandle pipeline, gfx::TextureHandle scene, gfx::TextureHandle depth, gfx::TextureHandle surface,
                               HybridLightingBuffer ao, const HybridAoCompositeInput& input, const HybridAoCompositeUniforms& u) {
    const auto& region = input.receiverRegion;
    const bool good = input.valid() && u.extent[0] == input.width && u.extent[1] == input.height && u.flags[2] == (input.darkenOnly ? 1u : 0u) &&
                      u.depthSettings[1] == (input.referenceSurface.valid() ? 1.f : 0.f) && u.settings[0] == input.strength && u.settings[1] == input.worldPlaneTolerance &&
                      u.settings[2] == input.worldDistanceTolerance && u.settings[3] == input.normalThreshold && u.depthSettings[2] == (region.enabled ? 1.f : 0.f) &&
                      u.depthSettings[3] == (region.boundedY ? 1.f : 0.f) && std::equal(region.bounds.begin(), region.bounds.end(), u.receiverBounds) &&
                      std::equal(region.yBounds.begin(), region.yBounds.end(), u.receiverYBounds) && u.receiverYBounds[2] == 0 && u.receiverYBounds[3] == 0;
    const int32_t pictures[]{int32_t(scene.id), int32_t(input.indirectDiffuse.id), int32_t(depth.id), int32_t(surface.id), int32_t(input.output.id), int32_t(input.referenceSurface.id)};
    const auto kernel = compute::ao_screen::apply();
    const bool metal = dev.info().backend == gfx::Backend::Metal;
    int32_t slots[5];
    for (int i = 0; i < 5; ++i) slots[i] = kernel.textureSlot(metal, i);
    gfx::DeviceDoor door(dev);
    const ThreadMemory memory;
    return nemi_fdg_ao_put(door.door(), id(pipeline), items(std::span(pictures)), items(std::span(slots)), value(ao), numbers(u), words(u), good,
                           dev.info().backend == gfx::Backend::GLES3);
}

// ---- rays of a picture

struct HybridAoSoftwareOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    AoLookState state{.slot = -1};
    std::array<uint32_t, 12> kernels{};
    std::array<AoLook, 3> rooms{};

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), Kernels{door.device()}, {&state, 1}, items(std::span(kernels)), items(std::span(rooms)), more...);
    }
};
HybridAoSoftwareOwner::HybridAoSoftwareOwner() = default;
HybridAoSoftwareOwner::~HybridAoSoftwareOwner() = default;

uint64_t HybridAoSoftwareOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& r : kept_->rooms) n += uint64_t(r.bytes);
    return n;
}
bool HybridAoSoftwareOwner::canShutdown(uint64_t completed) const {
    if (!kept_) return true;
    return !kept_->state.busy && !kept_->state.broken &&
           std::none_of(kept_->rooms.begin(), kept_->rooms.end(), [&](const AoLook& r) { return r.broken || uint64_t(r.fence) > completed; });
}
void HybridAoSoftwareOwner::shutdownAfterGpuIdle() {
    if (kept_) kept_->with(nemi_fdg_ao_look_drop);
    kept_.reset();
}

namespace {
// Measures the trace alone on the card.
class TraceScope {
public:
    TraceScope(gfx::Device& d, HybridAoTraceMeasurement* out) : d_(d), out_(out) {
        if (!out_) return;
        try { tag_ = d_.gpuScopeTimingRouter().begin(d_); } catch (...) {}
        if (tag_) *out_ = {tag_, d_.gpuSubmissionFence()};
    }
    TraceScope(const TraceScope&) = delete;
    TraceScope& operator=(const TraceScope&) = delete;
    ~TraceScope() { finish(false); }
    void finish(bool keep) noexcept {
        if (!tag_) return;
        try { d_.endGpuScope(); } catch (...) { keep = false; }
        if (!keep) d_.gpuScopeTimingRouter().cancel(tag_), *out_ = {};
        tag_ = 0;
    }

private:
    gfx::Device& d_;
    HybridAoTraceMeasurement* out_{};
    uint64_t tag_{};
};
} // namespace

HybridAoFrameResult HybridAoSoftwareOwner::run(gfx::Device& d, const HybridAoSoftwareScene& scene, uint64_t token, gfx::TextureHandle depth, gfx::TextureHandle surface,
                                               const HybridAoReceiverParams& receiver, const HybridAoViewRequest& request, uint32_t frame, const Consumer& consume,
                                               const Observer& observe, const Tracer& traceOverride, HybridAoTraceMeasurement* measurement) {
    if (measurement) *measurement = {};
    HybridAoFrameResult out{};
    const uint64_t fence = d.gpuSubmissionFence();
    if ((kept_ && &kept_->door.device() != &d) || !hybridAoTraceBackend(d, scene.instanced(), scene.cutout()) || !scene.matchesView(token, fence) ||
        !request.validForSoftware(scene.maxVisits, scene.instanced(), scene.cutout(), scene.transmission()) || !depth.valid() || !surface.valid() || depth.id == surface.id ||
        receiver.dimensions[0] != request.width || receiver.dimensions[1] != request.height)
        return out;
    if (!kept_) kept_ = std::make_unique<Kept>(d);
    Kept& k = *kept_;
    if (k.state.busy) return out;   // a picture inside of a picture
    AoLookAsk a{};
    a.depth = int32_t(depth.id), a.surface = int32_t(surface.id), a.trace = traceKernel(scene), a.good = true, a.through = scene.transmission();
    a.count = int64_t(request.width) * request.height, a.each = request.samples, a.frame = frame, a.memory = most(request.memoryBudget);
    a.error = request.distanceError, a.tolerance = request.tolerance;
    const uint32_t rays = uint32_t(a.count * a.each);
    const auto same = [&] { return d.gpuHealthy() && d.gpuSubmissionFence() == fence; };
    k.state.slot = -1;
    try {
        k.with(nemi_fdg_ao_look_open, a, numbers(receiver), words(receiver));
        if (k.state.slot < 0) return out;
        const AoLook& room = k.rooms[size_t(k.state.slot)];
        const HybridLightingBuffer given = value(room.rays), found = value(room.found);
        if (k.state.encoded) {
            TraceScope scope(d, measurement);
            bool done = false;
            if (traceOverride) {
                try { done = traceOverride(d, given, found, rays); } catch (...) {}
            }
            if (!done && same()) done = k.with(nemi_fdg_ao_look_trace, a, traced(scene));
            scope.finish(done && same());
            out.encoded = done && same() && k.with(nemi_fdg_ao_look_sum, a);
        }
        if (out.encoded) {
            out.consumed = consume(d, value(room.out), value(room.places), request.width, request.height);
            if (observe && out.consumed && same()) {
                try { observe(d, given, found, rays); } catch (...) {}
            }
        }
    } catch (...) { out.consumed = false; }
    if (k.state.slot < 0) return out;
    out.fenced = k.with(nemi_fdg_ao_look_close, int64_t(fence));
    if (measurement && measurement->tag && (!out.consumed || !out.fenced)) d.gpuScopeTimingRouter().cancel(measurement->tag), *measurement = {};
    return out;
}

// ---- where rigid things were

struct HybridAoRigidMotionOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    std::array<uint32_t, 1> kernels{};
    std::array<AoMoved, 3> rooms{};
};
HybridAoRigidMotionOwner::HybridAoRigidMotionOwner() = default;
HybridAoRigidMotionOwner::~HybridAoRigidMotionOwner() = default;

uint64_t HybridAoRigidMotionOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& r : kept_->rooms) n += uint64_t(r.bytes);
    return n;
}
bool HybridAoRigidMotionOwner::canShutdown(uint64_t completed) const {
    return !kept_ || std::none_of(kept_->rooms.begin(), kept_->rooms.end(), [&](const AoMoved& r) { return r.broken || uint64_t(r.fence) > completed; });
}
void HybridAoRigidMotionOwner::shutdownAfterGpuIdle() {
    if (kept_) {
        const ThreadMemory memory;
        nemi_fdg_ao_moved_drop(kept_->door.door(), items(std::span(kept_->kernels)), items(std::span(kept_->rooms)));
    }
    kept_.reset();
}
HybridAoMotionInput HybridAoRigidMotionOwner::run(gfx::Device& dev, gfx::TextureHandle identity, std::span<const HybridAoRigidMotionRow> rows,
                                                  HybridLightingBuffer receivers, const HybridAoReceiverParams& receiver, const HybridAoTemporalSettings& temporal,
                                                  const HybridAoRigidMotionSettings& config) {
    HybridAoMotionInput out{};
    const auto& size = receiver.dimensions;
    const uint64_t n = uint64_t(size[0]) * size[1], full = uint64_t(size[2]) * size[3];
    if ((kept_ && &kept_->door.device() != &dev) || !dev.gpuHealthy() || !config.valid() || !temporal.valid() || !temporal.motionGeometryCertified || !n || n > UINT32_MAX / 4 ||
        n > config.workBudget || !full || full > config.targetBudget / config.targetStride() || rows.empty() || rows.size() > config.maxRows || !identity.valid() ||
        !receivers.handle.valid() || n > receivers.bytes / 48)
        return out;
    if (!kept_) kept_ = std::make_unique<Kept>(dev);
    AoMovedAsk a{};
    a.identity = int32_t(identity.id), a.deformed = config.includeDeformed, a.good = true, a.places = value(receivers);
    a.low_w = size[0], a.low_h = size[1], a.width = size[2], a.height = size[3], a.memory = most(config.memoryBudget);
    const ThreadMemory memory;
    const int which = nemi_fdg_ao_moved(kept_->door.door(), MovedKernel{dev}, items(std::span(kept_->kernels)), items(std::span(kept_->rooms)), a,
                                        items(std::span(reinterpret_cast<const uint32_t*>(rows.data()), rows.size_bytes() / 4)));
    if (which < 0) return out;
    out.guides = value(kept_->rooms[size_t(which)].places);
    out.world = temporal.world, out.camera = temporal.camera, out.epoch = temporal.epoch, out.sceneRevision = temporal.sceneRevision;
    out.sequence = temporal.sequence, out.previousSequence = temporal.sequence - 1;
    out.width = size[0], out.height = size[1], out.fullWidth = size[2], out.fullHeight = size[3], out.certified = true;
    return out;
}

// ---- the pictures before

struct HybridAoTemporalOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    AoSteadyState state{.entry = -1, .target = -1};
    std::array<uint32_t, 12> kernels{};
    std::array<AoPast, 4> entries{};
    std::array<AoPastBuffer, 12> buffers{};
    std::array<uint32_t, 4 * 32> keys{};
    std::array<float, 4 * 16> views{};

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), Kernels{door.device()}, {&state, 1}, items(std::span(kernels)), items(std::span(entries)), items(std::span(buffers)), items(std::span(keys)),
                    items(std::span(views)), more...);
    }
};
HybridAoTemporalOwner::HybridAoTemporalOwner() = default;
HybridAoTemporalOwner::~HybridAoTemporalOwner() = default;

uint64_t HybridAoTemporalOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& e : kept_->entries) n += uint64_t(e.bytes);
    return n;
}
void HybridAoTemporalOwner::invalidate(uint64_t world, uint64_t camera) {
    if (!kept_) return;
    for (auto& e : kept_->entries)
        if (e.world == world && e.camera == camera) e.valid = false;
}
bool HybridAoTemporalOwner::canShutdown(uint64_t completed) const { return !kept_ || kept_->with(nemi_fdg_ao_steady_can_go, most(completed)); }
void HybridAoTemporalOwner::shutdownAfterGpuIdle() {
    if (kept_) kept_->with(nemi_fdg_ao_steady_drop);
    kept_.reset();
}

namespace {
// Everything that has to stay the same for a value of the picture before to be used.
struct SteadyKey {
    std::array<uint32_t, 32> words{};
    size_t n = 0;
    template<class T> void add(const T& x) {
        if constexpr (std::is_same_v<T, bool>) words[n++] = x;
        else std::memcpy(&words[n], &x, sizeof x), n += sizeof x / 4;
    }
};
} // namespace

HybridAoTemporalResult HybridAoTemporalOwner::run(gfx::Device& dev, HybridLightingBuffer raw, HybridLightingBuffer receivers, const HybridAoViewRequest& request,
                                                  const HybridAoTemporalSettings& settings, const HybridAoReceiverParams& receiver, const float (&viewProjection)[16],
                                                  uint64_t tableRevision, const std::function<bool(HybridLightingBuffer)>& consume, const HybridAoMotionInput& motion,
                                                  uint32_t traceSource, const HybridAoReactiveHistory& reactive, const HybridAoPoseHistoryInput& pose) {
    HybridAoTemporalResult result{};
    if (kept_ && (kept_->state.busy || kept_->state.broken || &kept_->door.device() != &dev)) return result;
    const uint64_t n = uint64_t(request.width) * request.height, fence = dev.gpuSubmissionFence();
    const auto& size = receiver.dimensions;
    const uint64_t poseWork = reactive.gpuBounds ? hybridAoPoseHistoryBuildWork(reactive.poseSources) : 0;
    const uint64_t pixelWork = 10 + 2ull * reactive.count + (reactive.gpuBounds ? kHybridAoPoseHistoryMembershipWork : 0u);
    const uint64_t records = n + (reactive.gpuBounds ? kHybridAoPoseHistoryBoxes : 0u);
    AoSteadyAsk a{};
    a.good = settings.valid() && request.baseValid() && request.completeCoverage && tableRevision && traceSource <= 9 && reactive.valid() &&
             settings.reactiveGeometryCertified == reactive.enabled() &&
             (!reactive.enabled() || (reactive.matches(settings.world, settings.sceneRevision, settings.sequence) && tableRevision == reactive.revision &&
                                      reactive.halo >= double(request.radius) + request.bias + request.epsilon + request.distanceError + settings.worldTolerance)) &&
             dev.gpuHealthy() && n && n <= UINT32_MAX / 80 && records <= settings.memoryBudget / (3 * 80) && (!reactive.gpuBounds || (pose.matches(reactive, fence) && traceSource == 5)) &&
             (!settings.motionGeometryCertified || motion.matches(settings, request.width, request.height, size[2], size[3])) && poseWork <= settings.workBudget &&
             n <= (settings.workBudget - poseWork) / pixelWork && request.width == size[0] && request.height == size[1] && raw.handle.valid() && receivers.handle.valid() &&
             n <= raw.bytes / 32 && n <= receivers.bytes / 48 && std::all_of(viewProjection, viewProjection + 16, [](float x) { return std::isfinite(x); });
    if (!a.good) return invalidate(settings.world, settings.camera), result;
    if (!kept_) kept_ = std::make_unique<Kept>(dev);
    Kept& k = *kept_;
    a.world = settings.world, a.camera = settings.camera, a.sequence = settings.sequence, a.before = reactive.previousSequence;
    a.reactive = reactive.enabled(), a.groups = reactive.gpuBounds;
    a.raw = value(raw), a.places = value(receivers), a.moved = value(motion.guides), a.nodes = value(pose.nodes), a.node_count = pose.nodeCount;
    a.posed = int32_t(pose.packet.count), a.at = {pose.origin[0], pose.origin[1], pose.origin[2]}, a.halo = reactive.halo;
    a.memory = most(settings.memoryBudget), a.work = most(settings.workBudget), a.pose_work = int64_t(poseWork);

    SteadyKey key;
    key.add(settings.epoch), key.add(settings.sceneRevision), key.add(settings.staticGeometryCertified), key.add(settings.motionGeometryCertified);
    key.add(settings.reactiveGeometryCertified), key.add(settings.worldTolerance), key.add(settings.normalThreshold), key.add(settings.historyWeight);
    key.add(settings.minConfidence), key.add(settings.maxFrames), key.add(request.width), key.add(request.height), key.add(request.samples), key.add(request.radius);
    key.add(request.bias), key.add(request.epsilon), key.add(request.clearDepth), key.add(request.distanceError), key.add(request.tolerance);
    key.add(request.completeCoverage), key.add(request.certifiedMaterialRecords), key.add(tableRevision), key.add(traceSource), key.add(size[2]), key.add(size[3]);
    key.add(receiver.flags[0]), key.add(receiver.flags[1]);

    HybridAoTemporalUniforms u{};
    u.extent[0] = request.width, u.extent[1] = request.height, u.extent[3] = receiver.flags[0];
    u.settings[0] = settings.worldTolerance, u.settings[1] = settings.normalThreshold, u.settings[2] = settings.historyWeight, u.settings[3] = settings.minConfidence;
    u.control[0] = settings.maxFrames, u.control[1] = receiver.flags[1], u.control[2] = settings.motionGeometryCertified, u.control[3] = reactive.count;
    u.gpuControl[0] = reactive.gpuBounds;
    for (uint32_t i = 0; i < reactive.count; ++i) {
        std::copy_n(reactive.boxes[i].lo.begin(), 3, u.reactiveLo[i]);
        std::copy_n(reactive.boxes[i].hi.begin(), 3, u.reactiveHi[i]);
    }
    k.state.entry = -1;
    try {
        k.with(nemi_fdg_ao_steady_open, a, items(std::span(key.words)), numbers(u), words(u), items(std::span(pose.packet.leaves)));
        if (k.state.entry < 0) return result;
        result.encoded = k.state.encoded, result.historyUsed = k.state.used;
        if (result.encoded) {
            // The boxes of posed models behind the places are not pixels.
            HybridLightingBuffer pixels = value(k.buffers[size_t(k.state.entry * 3 + k.state.target)].buffer);
            pixels.bytes = n * 80;
            result.consumed = consume(pixels);
        }
    } catch (...) { result.consumed = false; }
    if (k.state.entry >= 0) k.with(nemi_fdg_ao_steady_close, a, items(std::span(key.words)), items(std::span(viewProjection)), int64_t(fence), result.consumed);
    return result;
}

// ---- trees of the processor on the card

namespace {
Items rows(const std::vector<SdfGpuNode>& v) { return items(std::span(reinterpret_cast<const uint32_t*>(v.data()), v.size() * 12)); }
Items rows(const std::vector<SdfGpuTriangle>& v) { return items(std::span(reinterpret_cast<const uint32_t*>(v.data()), v.size() * 12)); }

bool put(gfx::DeviceDoor& door, TreeUpload& u, bool other, const SdfGpuBvhPacket& old, const SdfGpuBvhPacket& p, uint64_t budget, uint64_t completed) {
    if (p.nodes.size() > UINT32_MAX || p.triangles.size() > UINT32_MAX) return false;
    const ThreadMemory memory;
    return nemi_fdg_tree_upload(door.door(), {&u, 1}, other, rows(old.nodes), rows(old.triangles), rows(p.nodes), rows(p.triangles), most(budget), most(completed));
}

std::optional<SdfBvhSubmissionView> lent(gfx::DeviceDoor& door, TreeUpload& u, const SdfGpuBvhPacket& p, uint64_t version) {
    if (!u.valid || !p.originKnown || !p.origin.finite() || !std::isfinite(p.coordinateError) || p.coordinateError < 0) return std::nullopt;
    const ThreadMemory memory;
    if (!nemi_fdg_tree_lend(door.door(), {&u, 1}, most(version))) return std::nullopt;
    return SdfBvhSubmissionView{{u.nodes}, {u.triangles}, uint32_t(p.nodes.size()), uint32_t(p.triangles.size()), version, uint64_t(u.lent), p.origin, p.coordinateError};
}

bool lendable(gfx::Device& dev, const HybridAoSoftwareCertificate& cert, uint64_t currentView) {
    return cert.valid() && !cert.alphaCutoutCertified && !cert.transmissionCertified && cert.sceneToken == currentView && dev.supportsCompute() && hybridAoTraceBackend(dev);
}

std::optional<HybridAoSoftwareScene> sceneOf(gfx::Device& dev, const std::optional<SdfBvhSubmissionView>& view, const HybridAoSoftwareCertificate& cert, uint64_t currentView) {
    if (!view || view->coordinateError > double(cert.distanceError) || view->coordinateError > double(cert.boundsPadding)) return std::nullopt;
    // The shader subtracts an origin of floats: one that would be rounded is refused.
    const double o[]{view->origin.x, view->origin.y, view->origin.z};
    HybridAoSoftwareScene s{};
    for (unsigned i = 0; i < 3; ++i) {
        if (!std::isfinite(o[i]) || std::abs(o[i]) > 1e6) return std::nullopt;
        s.origin[i] = float(o[i]);
        if (double(s.origin[i]) != o[i]) return std::nullopt;
    }
    s.nodes = {view->nodes, uint64_t(view->nodeCount) * sizeof(SdfGpuNode)};
    s.triangles = {view->triangles, uint64_t(view->triangleCount) * sizeof(SdfGpuTriangle)};
    s.nodeCount = view->nodeCount, s.triangleCount = view->triangleCount, s.maxVisits = cert.maxVisits;
    s.sceneToken = cert.sceneToken, s.revision = cert.geometryRevision, s.submissionFence = view->submissionFence;
    s.boundsPadding = cert.boundsPadding, s.distanceError = cert.distanceError;
    s.barycentricGuard = cert.barycentricGuard, s.parallelGuard = cert.parallelGuard;
    s.snapshotCertified = cert.snapshotCertified, s.opaqueTwoSided = cert.opaqueTwoSided;
    s.completeCoverage = cert.completeCoverage, s.numericsCertified = cert.numericsCertified;
    if (!s.matchesView(currentView, dev.gpuSubmissionFence())) return std::nullopt;
    return s;
}
} // namespace

struct SdfBvhUpload::Kept {
    std::optional<gfx::DeviceDoor> door;
    TreeUpload state{};
    SdfGpuBvhPacket mirror;
};
SdfBvhUpload::SdfBvhUpload() : kept_(std::make_unique<Kept>()) {}
SdfBvhUpload::~SdfBvhUpload() = default;

bool SdfBvhUpload::upload(gfx::Device& dev, const SdfGpuBvhPacket& p, uint64_t budget, uint64_t completed) {
    auto& k = *kept_;
    SdfGpuBvhPacket next;
    try { next = p; } catch (...) { return false; }
    const bool other = k.state.known && &k.door->device() != &dev;
    if (!k.state.known) k.door.emplace(dev);
    if (!put(*k.door, k.state, other, k.mirror, p, budget, completed)) return false;
    k.mirror = std::move(next);
    return true;
}
uint64_t SdfBvhUpload::contentVersion() const { return kept_->state.valid ? uint64_t(kept_->state.version) : 0; }
std::optional<SdfBvhSubmissionView> SdfBvhUpload::borrowForSubmission(gfx::Device& dev, uint64_t expectedVersion) {
    if (!kept_->state.known || &kept_->door->device() != &dev) return std::nullopt;
    return lent(*kept_->door, kept_->state, kept_->mirror, expectedVersion);
}
bool SdfBvhUpload::markUse() { return kept_->state.valid && (kept_->state.waits = true); }
void SdfBvhUpload::markSubmitted(uint64_t fence) { nemi_fdg_tree_submitted({&kept_->state, 1}, most(fence)); }
gfx::BufferHandle SdfBvhUpload::nodes() const { return {kept_->state.valid ? kept_->state.nodes : 0}; }
gfx::BufferHandle SdfBvhUpload::triangles() const { return {kept_->state.valid ? kept_->state.triangles : 0}; }
bool SdfBvhUpload::shutdown(uint64_t completed) {
    if (kept_->state.known && !nemi_fdg_tree_can_go(kept_->door->door(), kept_->state, most(completed))) return false;
    shutdownAfterGpuIdle();
    return true;
}
void SdfBvhUpload::shutdownAfterGpuIdle() {
    if (kept_->state.known) nemi_fdg_tree_drop(kept_->door->door(), {&kept_->state, 1});
    kept_->mirror = {};
    kept_->door.reset();
}

std::optional<HybridAoSoftwareScene> borrowHybridAoSoftwareScene(gfx::Device& dev, SdfBvhUpload& upload, const HybridAoSoftwareCertificate& cert, uint64_t currentView) {
    if (!lendable(dev, cert, currentView)) return std::nullopt;
    return sceneOf(dev, upload.borrowForSubmission(dev, cert.uploadVersion), cert, currentView);
}

struct HybridAoGeometryRing::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    AoRingState state{};
    std::array<AoRingSlot, 3> slots{};
    std::array<TreeUpload, 3> uploads{};
    std::array<std::shared_ptr<const SdfGpuBvhPacket>, 3> packets;   // what is on the card

    template<class Call, class... More> auto with(Call call, More... more) {
        const ThreadMemory memory;
        return call(door.door(), {&state, 1}, items(std::span(slots)), items(std::span(uploads)), more...);
    }
    void forget() {
        for (size_t i = 0; i < 3; ++i)
            if (!uploads[i].known) packets[i].reset();
    }
};
HybridAoGeometryRing::HybridAoGeometryRing() = default;
HybridAoGeometryRing::~HybridAoGeometryRing() = default;

uint64_t HybridAoGeometryRing::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& s : kept_->slots) n += uint64_t(s.bytes);
    return n;
}
HybridAoPublicationStatus HybridAoGeometryRing::status() const { return kept_ ? HybridAoPublicationStatus(kept_->state.status) : HybridAoPublicationStatus::Idle; }
void HybridAoGeometryRing::trimCompleted(uint64_t target, uint64_t completed) {
    if (!kept_) return;
    kept_->with(nemi_fdg_ao_ring_trim, most(target), most(std::min(completed, kept_->door.device().gpuCompletedFence())));
    kept_->forget();
}
bool HybridAoGeometryRing::canShutdown(uint64_t completed) const {
    if (!kept_) return true;
    completed = std::min(completed, kept_->door.device().gpuCompletedFence());
    return std::none_of(kept_->slots.begin(), kept_->slots.end(), [&](const AoRingSlot& s) { return s.broken || uint64_t(s.fence) > completed; });
}
void HybridAoGeometryRing::shutdownAfterGpuIdle() {
    if (!kept_) return;
    kept_->with(nemi_fdg_ao_ring_drop);
    kept_->forget();
}

std::optional<HybridAoSoftwareScene> HybridAoGeometryRing::publish(gfx::Device& d, const HybridAoGeometrySnapshot& v, uint64_t token, uint64_t budget) {
    const bool idle = kept_ && std::none_of(kept_->uploads.begin(), kept_->uploads.end(), [](const TreeUpload& u) { return u.known; });
    if (!kept_ || (idle && &kept_->door.device() != &d)) {
        auto next = std::make_unique<Kept>(d);
        if (kept_) next->state.serial = kept_->state.serial, next->uploads = kept_->uploads;
        kept_ = std::move(next);
    }
    Kept& k = *kept_;
    auto cert = v.certificate;
    cert.uploadVersion = 1;   // the other fields are checked before anything is made
    AoRingAsk a{};
    a.good = &k.door.device() == &d && v.packet && v.sourceId && !v.certificate.uploadVersion && lendable(d, cert, token);
    if (a.good) {
        const auto& p = *v.packet;
        a.source = v.sourceId, a.revision = cert.geometryRevision, a.most = most(budget);
        a.x = p.origin.x, a.y = p.origin.y, a.z = p.origin.z, a.error = p.coordinateError;
        a.good = p.originKnown && p.origin.finite() && std::isfinite(p.coordinateError) && p.coordinateError >= 0 && p.coordinateError <= double(cert.distanceError) &&
                 p.coordinateError <= double(cert.boundsPadding) && !p.nodes.empty() && !p.triangles.empty() && p.nodes.size() <= UINT32_MAX && p.triangles.size() <= UINT32_MAX;
        a.nodes = uint32_t(p.nodes.size()), a.triangles = uint32_t(p.triangles.size());
        for (double o : {p.origin.x, p.origin.y, p.origin.z}) a.good &= std::abs(o) <= 1e6 && double(float(o)) == o;
    }
    const uint64_t completed = d.gpuCompletedFence();
    const int which = k.with(nemi_fdg_ao_ring_choose, a);
    k.forget();
    if (which < 0) return std::nullopt;
    auto& upload = k.uploads[size_t(which)];
    auto& packet = k.packets[size_t(which)];
    if (k.state.fill) {
        static const SdfGpuBvhPacket none;
        bool ok = false, failed = false;
        try {
            ok = put(k.door, upload, false, packet ? *packet : none, *v.packet, budget, completed);
        } catch (...) { failed = true; }
        if (ok) packet = v.packet;
        if (!k.with(nemi_fdg_ao_ring_filled, which, a, ok, failed)) return std::nullopt;
    }
    if (!k.with(nemi_fdg_ao_ring_use, which, most(budget))) return std::nullopt;
    cert.uploadVersion = uint64_t(upload.version);
    cert.geometryRevision = uint64_t(k.slots[size_t(which)].serial);   // two makers of scenes may count the same
    auto scene = sceneOf(d, lent(k.door, upload, *packet, cert.uploadVersion), cert, token);
    if (!scene) return std::nullopt;
    scene->historySource = 2;
    k.state.status = int32_t(HybridAoPublicationStatus::Ready);
    return scene;
}
} // namespace nemi::render::hybrid
