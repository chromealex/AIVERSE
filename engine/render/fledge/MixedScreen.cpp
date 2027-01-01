// Calls mixed_screen.fdg for LumaWeaveHybrid{DepthDispatch,DepthResources,FusedDispatch,ViewRuntime,Coordinator,CompositeBridge}.h.
#include "engine/render/LumaWeaveHybridAtlasPack.h"
#include "engine/render/LumaWeaveHybridComposite.h"
#include "engine/render/LumaWeaveHybridCompositeBridge.h"
#include "engine/render/LumaWeaveHybridDepthDispatch.h"
#include "engine/render/LumaWeaveHybridDepthPass.h"
#include "engine/render/LumaWeaveHybridDepthResources.h"
#include "engine/render/LumaWeaveHybridResolve.h"
#include "engine/render/LumaWeaveHybridStreamingDepth.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <optional>

namespace nemi::render::hybrid {
using namespace fledge::detail;

static_assert(sizeof(HybridPipelines) == sizeof(MixedKernels) && sizeof(CompositeInputs) == sizeof(MixedLight));

namespace {
constexpr size_t kViews = 32, kTextures = 22, kFound = 2;
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(auto handle) { return int32_t(handle.id); }
Items numbers(const FusedUniforms& u) { return items(std::span(reinterpret_cast<const float*>(&u), sizeof u / 4)); }
Items words(const FusedUniforms& u) { return items(std::span(reinterpret_cast<const uint32_t*>(&u), sizeof u / 4)); }

// The order is that of the numbers in mixed_screen.fdg.
gfx::ComputeHandle made(gfx::Device& d, int32_t which) {
    switch (which) {
    case 0: return createStreamingDepthPipeline(d);
    case 1: return createDepthPipeline(d);
    case 2: return createPackPipeline(d);
    case 3: return createFusedPipeline(d);
    case 4: return createResolvePipeline(d);
    case 5: return createCompositePipeline(d, true);
    default: return createCompositePipeline(d);
    }
}
struct Kernels {
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* d, int32_t which) { return id(made(*static_cast<gfx::Device*>(d), which)); }, &device};
    }
};
} // namespace

// ---- depth

bool dispatchDepthLevel(gfx::Device& d, gfx::ComputeHandle pipeline, gfx::TextureHandle source, gfx::TextureHandle destination, uint32_t width, uint32_t height, bool reversedZ,
                        bool reduce, uint32_t shift) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_level(door.door(), id(pipeline), id(source), id(destination), width, height, reversedZ, reduce, shift);
}

bool DepthResources::allocate(gfx::Device& d, const ViewResourceKey& key, uint64_t budget, bool farOnly, bool tiled) {
    if (tiled && !farOnly) return false;
    if (count_) return matches(key) && bytes_ <= budget && farOnly_ == farOnly && tiled_ == tiled;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    const MixedLevels made = nemi_fdg_mixed_levels(door.door(), key.width, key.height, most(budget), farOnly, tiled, items(std::span(textures_)));
    if (!made.count) return false;
    key_ = key, farOnly_ = farOnly, tiled_ = tiled, count_ = uint32_t(made.count), bytes_ = uint64_t(made.bytes);
    return true;
}

// ---- rays

gfx::TextureHandle allocateFusedHits(gfx::Device& d, uint32_t w, uint32_t h, uint64_t budget) {
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return {uint32_t(nemi_fdg_mixed_hits(door.door(), w, h, most(budget)))};
}

bool dispatchFused(gfx::Device& d, gfx::ComputeHandle pipeline, gfx::TextureHandle atlas, gfx::TextureHandle depth, gfx::TextureHandle surface, gfx::TextureHandle output,
                   const CompactAtlas& layout, FusedUniforms u, uint32_t w, uint32_t h, uint32_t budget, gfx::BufferHandle rays, uint64_t rayCapacity) {
    DepthCopy places[15]{};
    const auto some = [](uint32_t v) { return int32_t(std::min<uint32_t>(v, INT32_MAX)); };
    for (size_t i = 0; i < 15; ++i) {
        const auto& l = layout.levels[i];
        places[i] = {.x = some(l.x), .y = some(l.y), .width = some(l.width), .height = some(l.height), .groups_x = 0, .groups_y = 0};
    }
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_trace(door.door(), id(pipeline), id(atlas), id(depth), id(surface), id(output),
                                {.bytes = most(layout.bytes), .count = some(layout.count), .width = some(layout.width), .height = some(layout.height), .unused = 0}, items(std::span(places)), numbers(u),
                                words(u), w, h, budget, id(rays), most(rayCapacity));
}

// ---- cameras

struct HybridViews {
    HybridViews() {
        for (size_t i = 0; i < kViews; ++i) runtimes[i].all_ = this, runtimes[i].at_ = i;
    }
    std::optional<gfx::DeviceDoor> door;   // the device, once it has started
    MixedAll state = nemi_fdg_mixed_nothing();
    HybridPipelines kernels{};
    std::array<MixedView, kViews> views{};
    std::array<gfx::TextureHandle, kViews * kTextures> textures{};
    std::array<HybridViewRuntime, kViews> runtimes;

    std::span<gfx::TextureHandle> of(size_t view) { return std::span(textures).subspan(view * kTextures, kTextures); }
    HybridViewRuntime* camera(const ViewResourceKey& key, uint64_t w, uint64_t h, uint32_t limit, uint64_t completed, uint32_t modes) {
        if (!door) return nullptr;
        const MixedView a{.world = key.world, .camera = key.camera, .device = key.deviceGeneration, .width = key.width, .height = key.height, .reversed = key.reversedZ,
                          .w = uint32_t(w), .h = uint32_t(h), .modes = modes, .streaming = false, .levels = 0, .bytes = 0, .serial = 0, .limit = limit, .shown = 0};
        const ThreadMemory memory;
        const int32_t at = nemi_fdg_mixed_camera(door->door(), {&state, 1}, items(std::span(&kernels, 1)), items(std::span(views)), items(std::span(textures)), a, most(completed));
        return at < 0 ? nullptr : &runtimes[size_t(at)];
    }
    bool stop(uint64_t completed, bool idle) {
        if (!door) {
            if (!idle && state.used && (!state.submitted || most(completed) < state.submitted)) return false;
            state = nemi_fdg_mixed_nothing();
            return true;
        }
        const ThreadMemory memory;
        if (!nemi_fdg_mixed_stop(door->door(), {&state, 1}, items(std::span(&kernels, 1)), items(std::span(views)), items(std::span(textures)), most(completed), idle)) return false;
        door.reset();
        return true;
    }
};

HybridCoordinator::HybridCoordinator() : all_(std::make_unique<HybridViews>()) {}
HybridCoordinator::~HybridCoordinator() = default;

bool HybridCoordinator::init(gfx::Device& d, uint64_t budget) {
    auto& a = *all_;
    if (a.door && &a.door->device() != &d) return false;
    const bool fresh = !a.door;
    if (fresh) a.door.emplace(d);
    const ThreadMemory memory;
    const bool ok = nemi_fdg_mixed_start(a.door->door(), Kernels{d}, {&a.state, 1}, items(std::span(&a.kernels, 1)), most(budget));
    if (!ok && fresh) a.door.reset();
    return ok;
}
uint64_t HybridCoordinator::bytes() const {
    uint64_t n = 0;
    for (const auto& v : all_->views) n += uint64_t(v.bytes);
    return n;
}
bool HybridCoordinator::observeFrame(float gpuMs, float targetMs, bool thermalPressure) { return nemi_fdg_mixed_took({&all_->state, 1}, gpuMs, targetMs, thermalPressure); }
bool HybridCoordinator::observeMobileFrame(uint64_t serial, float gpuMs, float targetMs, ThermalPressure thermal, bool memoryPressure) {
    return nemi_fdg_mixed_phone_took({&all_->state, 1}, most(serial), gpuMs, targetMs, int32_t(thermal), memoryPressure);
}
void HybridCoordinator::setMobileQualityCeiling(ResolutionTier tier) { nemi_fdg_mixed_phone_best({&all_->state, 1}, int32_t(tier)); }
TraceExtent HybridCoordinator::traceExtent(uint32_t w, uint32_t h) const {
    const MixedSize s = nemi_fdg_mixed_size(all_->state, w, h, -1);
    return {uint32_t(s.w), uint32_t(s.h), uint32_t(s.each)};
}
HybridViewRuntime* HybridCoordinator::acquireMobileView(const ViewResourceKey& key, uint32_t limit, uint64_t completed, ResolutionTier ceiling, uint32_t modes) {
    const MixedSize s = nemi_fdg_mixed_size(all_->state, key.width, key.height, int32_t(ceiling));
    return all_->camera(key, uint64_t(s.w), uint64_t(s.h), limit, completed, modes);
}
HybridViewRuntime* HybridCoordinator::acquireAdaptive(const ViewResourceKey& key, uint32_t limit, uint64_t completed, uint32_t modes) {
    const auto e = traceExtent(key.width, key.height);
    return all_->camera(key, e.width, e.height, limit, completed, modes);
}
HybridViewRuntime* HybridCoordinator::acquire(const ViewResourceKey& key, uint32_t w, uint32_t h, uint32_t limit, uint64_t completed, uint32_t modes) {
    return all_->camera(key, w, h, limit, completed, modes);
}
const HybridPipelines& HybridCoordinator::pipelines() const { return all_->kernels; }
bool HybridCoordinator::extendedComposite() const { return all_->state.guided; }
gfx::ComputeHandle HybridCoordinator::compositePipeline() const { return {all_->state.all}; }
void HybridCoordinator::markSubmitted(uint64_t fence) { nemi_fdg_mixed_submitted({&all_->state, 1}, most(fence)); }
bool HybridCoordinator::remove(uint64_t world, uint64_t camera, uint64_t completed) {
    auto& a = *all_;
    if (!a.door) return false;
    const ThreadMemory memory;
    return nemi_fdg_mixed_remove(a.door->door(), {&a.state, 1}, items(std::span(a.views)), items(std::span(a.textures)), world, camera, most(completed));
}
bool HybridCoordinator::shutdown(uint64_t completed) { return all_->stop(completed, false); }
void HybridCoordinator::shutdownAfterGpuIdle() { all_->stop(0, true); }

uint64_t HybridViewRuntime::bytes() const { return all_ ? uint64_t(all_->views[at_].bytes) : 0; }
gfx::TextureHandle HybridViewRuntime::result(uint32_t mode) const {
    return all_ && mode < 3 && (all_->views[at_].shown >> mode & 1) ? all_->of(at_)[kFound + mode] : gfx::TextureHandle{};
}
bool HybridViewRuntime::run(gfx::Device& d, const HybridPipelines& p, gfx::TextureHandle depth, gfx::TextureHandle surface, gfx::TextureHandle scene, FusedUniforms u,
                            uint32_t budget, uint32_t modes) {
    if (!all_) return false;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    return nemi_fdg_mixed_look(door.door(), value(p), {&all_->views[at_], 1}, items(all_->of(at_)), id(depth), id(surface), id(scene), numbers(u), words(u), budget, modes);
}
bool HybridViewRuntime::retire(LumaWeaveTextureRetirement& q, uint64_t fence) {
    if (!all_) return false;
    const auto own = all_->of(at_);
    if (!q.prepare(size_t(std::count_if(own.begin(), own.end(), [](auto t) { return t.valid(); })))) return false;
    for (auto& t : own) q.retire(t, fence);
    all_->views[at_] = {};
    return true;
}
void HybridViewRuntime::releaseAfterCompletion(gfx::Device& d) {
    if (!all_) return;
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    nemi_fdg_mixed_drop_view(door.door(), {&all_->views[at_], 1}, items(all_->of(at_)));
}

CompositeResult compositeView(gfx::Device& d, const HybridCoordinator& coordinator, const HybridViewRuntime& view, const CompositeInputs& in, gfx::TextureHandle output, uint32_t w,
                              uint32_t h, uint32_t requested) {
    const auto a = view.result(0), b = view.result(1), c = view.result(2);
    gfx::DeviceDoor door(d);
    const ThreadMemory memory;
    const auto modes = uint32_t(nemi_fdg_mixed_compose(door.door(), id(coordinator.compositePipeline()), coordinator.extendedComposite(), value(in),
                                                       (a.valid() ? 1 : 0) + (b.valid() ? 2 : 0) + (c.valid() ? 4 : 0), a.id, b.id, c.id, id(output), w, h, requested));
    return {modes != 0, modes};
}
} // namespace nemi::render::hybrid
