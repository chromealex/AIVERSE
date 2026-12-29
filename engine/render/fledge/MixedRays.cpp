// Calls mixed_rays.fdg for LumaWeaveHybrid{BackendPolicy,LightingDispatch,EvidenceFusion,EvidenceConvert,MaterialQuery,NativeQuery,NativeBatch,NativeRuntime,
// NativeAoFrame,TraceFrame,AoOwner}.h.
#include "engine/render/LumaWeaveHybridAoOwner.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <array>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(HybridTraceFrameBuffers) == sizeof(MixedRow) && sizeof(HybridNativePackParams) == sizeof(MixedPack) && sizeof(HybridTraceFrameBudget) == sizeof(MixedWork));

namespace {
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(auto handle) { return int32_t(handle.id); }

// The order is that of the numbers in mixed_rays.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which, uint32_t textures) {
    switch (which) {
    case 0: return createHybridMaterialQuery(d, textures);
    case 1: return createHybridNativePack(d);
    case 2: return createHybridEvidenceFusion(d);
    case 3: return createHybridAoReceivers(d);
    case 4: return createHybridAoRays(d);
    case 5: return createHybridEvidenceConvert(d);
    default: return createHybridAoWeighted(d);
    }
}
struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t which, int32_t textures) { return id(made(*static_cast<gfx::Device*>(d), which, uint32_t(textures))); }, &device};
    }
};

enum Step { SCREEN, SOFTWARE, PACK, ORDER, CONVERT };
using Go = std::function<bool(int32_t)>;
struct Steps {
    const Go& go;
    template<class Function> operator Function() const {
        return {[](void* p, int32_t which) { return (*static_cast<const Go*>(p))(which); }, const_cast<Go*>(&go)};
    }
};

MixedScene scene(const RtFrameResources& s) {
    return {.tree = s.tlas.id, .materials = s.materials.id, .instances = s.instances.id, .table = s.textures.id, .textures = s.textureCapacity,
            .instance_count = s.instanceRecords, .material_count = s.materialRecords, .ready = s.available};
}
Items geometry(const RtFrameResources& s) { return items(std::span(s.geometry)); }
MixedWish wish(const HybridBackendRequest& a, const HybridBackendResources& b) {
    return {.enabled = a.enabled, .hardware = a.allowNative, .software = a.allowSoftware, .screen = a.allowScreen, .real_hardware = a.requireHardware,
            .have_screen = b.screenReady, .have_software = b.softwareReady, .have_scene = b.nativeSceneReady, .have_kernel = b.nativeKernelReady, .have_small = b.softwareGlesReady};
}
} // namespace

HybridTraceBackend selectHybridBackend(gfx::Device& d, const HybridBackendRequest& req, const HybridBackendResources& res) {
    gfx::DeviceDoor door(d);
    return HybridTraceBackend(nemi_fdg_mixed_who(door.door(), wish(req, res)));
}
bool dispatchHybridLightingResolve(gfx::Device& d, gfx::ComputeHandle pipeline, bool evidence, HybridLightingBuffer input, HybridLightingBuffer sdf, HybridLightingBuffer output,
                                   uint32_t count, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_light(door.door(), id(pipeline), evidence, value(input), value(sdf), value(output), count, most(budget));
}
bool dispatchHybridEvidenceFusion(gfx::Device& d, gfx::ComputeHandle p, HybridLightingBuffer in, HybridLightingBuffer out, uint32_t count, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_fuse(door.door(), id(p), value(in), value(out), count, most(budget));
}
bool dispatchHybridEvidenceConvert(gfx::Device& d, gfx::ComputeHandle p, HybridLightingBuffer in, HybridLightingBuffer out, uint32_t count, float maxWidth, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_one_distance(door.door(), id(p), value(in), value(out), count, maxWidth, most(budget));
}
bool dispatchHybridMaterialQuery(gfx::Device& d, gfx::ComputeHandle p, const RtFrameResources& s, HybridLightingBuffer rays, HybridLightingBuffer hits, uint32_t count,
                                 uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_solid(door.door(), id(p), scene(s), geometry(s), value(rays), value(hits), count, most(budget));
}
bool dispatchHybridNativeQuery(gfx::Device& d, gfx::ComputeHandle p, gfx::AccelerationStructureHandle tlas, HybridLightingBuffer rays, HybridLightingBuffer hits, uint32_t count,
                               uint32_t mask, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_triangles(door.door(), id(p), id(tlas), value(rays), value(hits), count, mask, most(budget));
}
bool dispatchHybridNativePack(gfx::Device& d, gfx::ComputeHandle p, const HybridTraceFrameBuffers& b, const HybridNativePackParams& u, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_pack(door.door(), id(p), value(b), value(u), most(budget));
}
bool encodeHybridNativeBatch(gfx::Device& d, const RtFrameResources& s, gfx::ComputeHandle query, gfx::ComputeHandle pack, gfx::ComputeHandle fuse, const HybridTraceFrameBuffers& b,
                             const HybridNativePackParams& u, uint64_t budget, const HybridOrder& order) {
    gfx::DeviceDoor door(d);
    const Go go = [&](int32_t) { return order(); };
    const ThreadMemory memory;
    return nemi_fdg_mixed_batch(door.door(), id(query), id(pack), id(fuse), scene(s), geometry(s), value(b), value(u), most(budget), Steps{go});
}

HybridTraceFrameResult encodeHybridTraceFrame(gfx::Device& d, const HybridBackendRequest& request, const HybridBackendResources& resources, const RtFrameResources& s,
                                              gfx::ComputeHandle native, gfx::ComputeHandle fusion, const HybridTraceFrameBuffers& b, uint32_t count,
                                              const HybridTraceFrameBudget& limits, uint64_t total, const HybridTraceStep& screen, const HybridTraceStep& software,
                                              const HybridTracePack& pack, const HybridOrder& order) {
    const HybridTraceFrameBudget w{uint64_t(most(limits.screen)), uint64_t(most(limits.native)), uint64_t(most(limits.software)), uint64_t(most(limits.packing)),
                                   uint64_t(most(limits.fusion))};
    gfx::DeviceDoor door(d);
    const MixedWish a = wish(request, resources);
    const Go go = [&](int32_t step) {
        switch (step) {
        case SCREEN: return screen(b, count, limits.screen);
        case SOFTWARE: return software(b, count, limits.software);
        case PACK: {
            const int32_t part = nemi_fdg_mixed_takes_part(a, nemi_fdg_mixed_who(door.door(), a), value(w));
            return pack(b, count, part & 1, part & 2, part & 4, limits.packing);
        }
        default: return order();
        }
    };
    const ThreadMemory memory;
    return HybridTraceFrameResult(nemi_fdg_mixed_frame(door.door(), a, scene(s), geometry(s), id(native), id(fusion), value(b), count, value(w), most(total), Steps{go}));
}

// ---- room for rays of the hardware

struct HybridNativeRuntime::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    MixedRoom room{};
};
struct HybridNativeAccess {
    static MixedRoom* room(HybridNativeRuntime& r) { return r.kept_ ? &r.kept_->room : nullptr; }
};
HybridNativeRuntime::HybridNativeRuntime() = default;
HybridNativeRuntime::~HybridNativeRuntime() = default;

bool HybridNativeRuntime::initialize(gfx::Device& d, uint32_t capacity, uint32_t textures, uint64_t budget) {
    if (kept_) return false;
    kept_ = std::make_unique<Kept>(d);
    const ThreadMemory memory;
    const bool ok = nemi_fdg_mixed_make_room(kept_->door.door(), Kernels{d}, {&kept_->room, 1}, capacity, textures, most(budget));
    if (!kept_->room.made) kept_.reset();
    return ok;
}
bool HybridNativeRuntime::acquire(uint64_t completed, HybridLightingBuffer& rays) {
    rays = {};
    if (!kept_ || !nemi_fdg_mixed_take(kept_->door.door(), {&kept_->room, 1}, most(completed))) return false;
    rays = value(kept_->room.b.rays);
    return true;
}
bool HybridNativeRuntime::encode(const RtFrameResources& s, const HybridNativePackParams& params, uint64_t budget, const HybridOrder& order) {
    if (!kept_) return false;
    const Go go = [&](int32_t) { return order(); };
    const ThreadMemory memory;
    return nemi_fdg_mixed_encode(kept_->door.door(), {&kept_->room, 1}, scene(s), geometry(s), value(params), most(budget), Steps{go});
}
HybridLightingBuffer HybridNativeRuntime::result() const {
    return kept_ && kept_->room.leased && kept_->room.encoded ? HybridLightingBuffer(value(kept_->room.b.fused)) : HybridLightingBuffer{};
}
bool HybridNativeRuntime::finish(uint64_t fence) { return kept_ && nemi_fdg_mixed_give_back({&kept_->room, 1}, most(fence)); }
uint64_t HybridNativeRuntime::bytes() const { return kept_ ? uint64_t(kept_->room.capacity) * 224 : 0; }
void HybridNativeRuntime::shutdownAfterGpuIdle() {
    if (kept_) {
        const ThreadMemory memory;
        nemi_fdg_mixed_drop_room(kept_->door.door(), {&kept_->room, 1});
    }
    kept_.reset();
}

namespace {
bool corners(gfx::Device& d, HybridNativeRuntime& runtime, const RtFrameResources& s, const MixedCorners& c, const HybridNativePackParams& params, uint64_t completed, uint64_t budget,
             const Go& go) {
    MixedRoom* room = HybridNativeAccess::room(runtime);
    if (!room) return false;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_corners(door.door(), {room, 1}, scene(s), geometry(s), c, value(params), most(completed), most(budget), Steps{go});
}
} // namespace

bool encodeHybridNativeAoFrame(gfx::Device& d, HybridNativeRuntime& runtime, const RtFrameResources& s, gfx::ComputeHandle generate, gfx::ComputeHandle resolve,
                               HybridLightingBuffer receivers, HybridLightingBuffer ranges, HybridLightingBuffer aoEvidence, HybridLightingBuffer output, uint32_t count,
                               uint32_t samples, uint32_t frame, uint64_t completed, HybridNativePackParams params, uint64_t budget, const HybridNativeAoConvert& convert,
                               const HybridOrder& order) {
    const MixedCorners c{.receivers = value(receivers), .ranges = value(ranges), .evidence = value(aoEvidence), .out = value(output), .count = count, .each = samples, .turn = frame,
                         .generate = id(generate), .resolve = id(resolve), .one = 0, .width = 0};
    const Go go = [&](int32_t step) { return step == CONVERT ? convert(runtime.result(), aoEvidence, count * samples) : order(); };
    return corners(d, runtime, s, c, params, completed, budget, go);
}
bool encodeHybridNativeAoGpu(gfx::Device& d, HybridNativeRuntime& runtime, const RtFrameResources& s, gfx::ComputeHandle generate, gfx::ComputeHandle convert,
                             gfx::ComputeHandle resolve, HybridLightingBuffer receivers, HybridLightingBuffer ranges, HybridLightingBuffer evidence, HybridLightingBuffer output,
                             uint32_t count, uint32_t samples, uint32_t frame, uint64_t completed, HybridNativePackParams params, float maxWidth, uint64_t budget,
                             const HybridOrder& order) {
    if (!convert.valid() || !(maxWidth >= 0 && maxWidth <= 1e6)) return false;
    const MixedCorners c{.receivers = value(receivers), .ranges = value(ranges), .evidence = value(evidence), .out = value(output), .count = count, .each = samples, .turn = frame,
                         .generate = id(generate), .resolve = id(resolve), .one = id(convert), .width = maxWidth};
    const Go go = [&](int32_t) { return order(); };
    return corners(d, runtime, s, c, params, completed, budget, go);
}

// ---- shadows in corners for a camera

struct HybridAoOwner::Kept {
    explicit Kept(gfx::Device& d) : door(d) {}
    gfx::DeviceDoor door;
    std::array<MixedRoom, 3> rooms{};
    std::array<MixedLook, 3> looks{};
};
HybridAoOwner::HybridAoOwner() = default;
HybridAoOwner::~HybridAoOwner() = default;

uint64_t HybridAoOwner::bytes() const {
    uint64_t n = 0;
    if (kept_)
        for (const auto& l : kept_->looks) n += uint64_t(l.pixels) * (96 + 256 * uint64_t(l.each));
    return n;
}

HybridAoFrameResult HybridAoOwner::run(gfx::Device& d, const RtFrameResources& s, gfx::TextureHandle depth, gfx::TextureHandle surface, const HybridAoReceiverParams& receiver,
                                       const HybridAoViewRequest& request, uint32_t frame, const Consumer& consume) {
    HybridAoFrameResult out{};
    if ((kept_ && &kept_->door.device() != &d) || !request.valid() || receiver.dimensions[0] != request.width || receiver.dimensions[1] != request.height) return out;
    if (!kept_) kept_ = std::make_unique<Kept>(d);
    Kept& k = *kept_;
    void* door = k.door.door();
    const Items rooms = items(std::span(k.rooms)), looks = items(std::span(k.looks));
    const MixedAsk a{.depth = id(depth), .surface = id(surface), .pixels = int64_t(request.width) * request.height, .each = request.samples, .turn = frame,
                     .memory = most(request.memoryBudget), .work = most(request.workBudget), .error = request.distanceError, .tolerance = request.tolerance,
                     .complete = request.completeCoverage, .good = true};
    const MixedScene given = scene(s);
    const uint64_t fence = d.gpuSubmissionFence();
    const ThreadMemory memory;
    const int32_t at = nemi_fdg_mixed_open(door, Kernels{d}, rooms, looks, a, given);
    if (at < 0) return out;
    const MixedLook& look = k.looks[size_t(at)];
    try {
        out.encoded = nemi_fdg_mixed_draw(door, rooms, looks, at, a, given, geometry(s), items(std::span(reinterpret_cast<const float*>(&receiver), sizeof receiver / 4)),
                                          items(std::span(reinterpret_cast<const uint32_t*>(&receiver), sizeof receiver / 4)));
        out.consumed = out.encoded && consume(d, value(look.out), value(look.places), request.width, request.height);
    } catch (...) { out.consumed = false; }
    if (look.leased) out.fenced = nemi_fdg_mixed_close(door, rooms, looks, at, most(fence));
    return out;
}
bool HybridAoOwner::canShutdown(uint64_t completed) const {
    return !kept_ || std::none_of(kept_->looks.begin(), kept_->looks.end(), [&](const MixedLook& l) { return l.leased || l.broken || uint64_t(l.fence) > completed; });
}
bool HybridAoOwner::shutdown(uint64_t completed) {
    if (!canShutdown(completed)) return false;
    shutdownAfterGpuIdle();
    return true;
}
void HybridAoOwner::shutdownAfterGpuIdle() {
    if (kept_) {
        const ThreadMemory memory;
        for (int32_t i = 0; i < 3; ++i) nemi_fdg_mixed_drop_look(kept_->door.door(), items(std::span(kept_->rooms)), items(std::span(kept_->looks)), i);
    }
    kept_.reset();
}
} // namespace nemi::render::hybrid
