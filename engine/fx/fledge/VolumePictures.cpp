// The C++ side of engine/fledge/volume_pictures.fdg.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/volume_view.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuVolumeRenderer.h"
#include "engine/fx/SpectraSceneVolumetricParticles.h"
#include <algorithm>
#include <optional>

namespace nemi::spectra::volume {
using namespace fledge::detail;

namespace {
// What Fledge reads as f32, u32 and int at the places that exports/view_pictures.fdg names.
struct Words {
    float view[16]{}, inverse[16]{}, near[16]{}, from[3]{};
    float sun[7]{}, embers[3]{1, 1, 1};
    int32_t width = 0, height = 0;
    uint32_t scene = 0, depth = 0;
    float far, ambient, reach, lean, fill;
    uint32_t steps, shadows, hot, least;
    int32_t cells, always, filtered, first, before;
    functional::ScreenQualityPolicy screen;
    uint32_t times, oldest, slow, fast;
    Material look{};
    int32_t sound = 0;

    explicit Words(const RenderSettings& s)
        : far(s.maxDistance), ambient(s.ambient), reach(s.shadowDistance), lean(s.anisotropy), fill(s.scatterFill), steps(s.steps), shadows(s.shadowSteps),
          hot(s.adaptiveHotWeight), least(s.batchMinPrimarySteps), cells(s.spatialFunctionCulling), always(s.forceSpatialFunctionCulling),
          filtered(s.filteredContinuousLod), first(s.filteredFirstTransition),
          before(s.screenQualityState && s.screenQualityState->initialized ? int32_t(s.screenQualityState->tier) : -1), screen(s.screenQuality),
          times(s.timingQuality.enabled), oldest(s.timingQuality.maxAge), slow(s.timingQuality.overSamples), fast(s.timingQuality.underSamples) {}

    void put(const render::PostFrame& f, gfx::TextureHandle sceneOf, gfx::TextureHandle depthOf, const Material& material) {
        const auto back = f.viewProj.inverse();
        std::copy_n(f.viewProj.m, 16, view);
        std::copy_n(back.m, 16, inverse);
        std::copy_n(f.hasRelativeViewProj ? f.relativeViewProj.m : f.viewProj.m, 16, near);
        if (f.hasRelativeViewProj) put(from, f.cameraPos);
        put(sun, f.lighting.sunDir);
        sun[3] = f.lighting.sunIntensity;
        put(sun + 4, f.lighting.sunColor);
        width = f.width;
        height = f.height;
        scene = sceneOf.id;
        depth = depthOf.id;
        look = material;
    }
    static void put(float* to, float3 v) { to[0] = v.x, to[1] = v.y, to[2] = v.z; }

    fl_arr_f32 floats() { return {view, int64_t(sizeof(Words) / 4)}; }
    fl_arr_u32 whole() { return {reinterpret_cast<uint32_t*>(this), int64_t(sizeof(Words) / 4)}; }
    fl_arr_int ints() { return {reinterpret_cast<int32_t*>(this), int64_t(sizeof(Words) / 4)}; }
};
static_assert(sizeof(Words) == 109 * 4 && offsetof(Words, width) == 61 * 4 && offsetof(Words, steps) == 70 * 4 && offsetof(Words, screen) == 79 * 4 &&
              offsetof(Words, look) == 94 * 4 && sizeof(PointLight) == 32 && std::is_trivially_copyable_v<Words>);

template<class T> fl_arr_f32 numbers(const T* rows, size_t count = 1) {
    return {reinterpret_cast<float*>(const_cast<T*>(rows)), int64_t(count * sizeof(T) / 4)};
}

// The first questions of `ask` in exports/view_pictures.fdg: the memory of the device. `closing`: no new account.
int64_t account(gfx::Device& device, std::shared_ptr<gfx::GpuAllocationBudget>& budget, bool closing, int32_t what, int64_t a, int64_t b) {
    switch (what) {
    case 0:
        if (!budget && !closing) budget = device.acquireGpuAllocationBudget();
        return budget != nullptr;
    case 1: return budget->reserve(size_t(a));
    case 2: return budget->retire(size_t(a), uint64_t(b)), 0;
    default: return budget->collect(uint64_t(a)), 0;
    }
}
} // namespace

// The device and those who share its clock and its memory, as Fledge asks for them.
struct GpuVolumeRenderer::Call {
    GpuVolumeRenderer& r;
    gfx::Device& device;
    bool closing = false;
    gfx::DeviceDoor door{device};
    std::optional<compute::Kernel> made{};
    int32_t got[2] = {0, -1};

    fl_arr_long row() { return {r.row_.data(), int64_t(r.row_.size())}; }
    fl_arr_long views() { return {r.views_.data(), int64_t(r.views_.size())}; }
    fl_arr_f64 shares() { return {reinterpret_cast<double*>(r.views_.data()), int64_t(r.views_.size())}; }
    fl_arr_int to() { return {got, 2}; }

    static int64_t ask(void* self, int32_t what, int64_t a, int64_t b) {
        auto& c = *static_cast<Call*>(self);
        auto& times = c.device.gpuScopeTimingRouter();
        switch (what) {
        case 4: return times.poll(c.device), 0;
        case 5: return int64_t(times.begin(c.device));
        case 6: return c.device.endGpuScope(), 0;
        case 7: return times.cancel(uint64_t(a)), 0;
        default: return account(c.device, c.r.budget_, c.closing, what, a, b);
        }
    }
    static double time(void* self, int64_t tag) {
        const auto sample = static_cast<Call*>(self)->device.gpuScopeTimingRouter().take(uint64_t(tag));
        return !sample ? -1 : sample->valid ? std::max(sample->milliseconds, 0.) : 0;
    }
    static void* kernel(void* self, int32_t which) {
        using namespace compute::volume_view;
        auto& made = static_cast<Call*>(self)->made;
        made.emplace(which == 0 ? gas() : which == 1 ? compute::volume_view::shapes() : which == 2 ? shapesInGas() : manyShapes());
        return &*made;
    }

    // `f` with the arguments that every function of these exports begins with.
    template<class F, class... A> auto with(F f, A... rest) {
        return f(door.door(), row(), views(), shares(), {&ask, this}, {&time, this}, {&kernel, this}, rest...);
    }
    gfx::TextureHandle take(const fl_str& error) {
        r.error_ = text(error);
        if (r.row_[13]) r.device_ = &device;
        return {uint32_t(got[0])};
    }
};

bool PointLight::valid() const {
    const SmallMemory memory;
    return nemi_fdg_volume_lamp_fits(numbers(this));
}

bool RenderSettings::valid() const {
    Words w(*this);
    const SmallMemory memory;
    return nemi_fdg_volume_wish_fits(w.floats(), w.whole(), w.ints(), int64_t(timingQualityKey), timingQuality.targetMs,
                                     numbers(pointLights.data(), pointLights.size()));
}

bool supportsVolumeRender(const gfx::Device& device) {
    gfx::DeviceDoor door(const_cast<gfx::Device&>(device));
    const SmallMemory memory;
    return nemi_fdg_volume_can_draw(door.door());
}

bool composeLiveVolumeMaterial(const Material& base, const fx::LiveFxAppearance& value, Material& out) noexcept {
    if (!base.valid() || !value.valid() || value.size != 1.f) return false;
    Material next;
    {
        const SmallMemory memory;
        nemi_fdg_volume_tint(numbers(&base), numbers(value.tint.data(), 4), numbers(&next));
    }
    if (!next.valid()) return false;
    out = next;
    return true;
}

void GpuVolumeRenderer::shutdown() {
    if (device_) {
        Call c{*this, *device_, true};
        const ThreadMemory memory;
        c.with(nemi_fdg_volume_shut);
    }
    device_ = nullptr;
    budget_.reset();
}

void GpuVolumeRenderer::releaseTimingQuality(uint64_t key) {
    if (!device_) return;
    Call c{*this, *device_};
    const ThreadMemory memory;
    c.with(nemi_fdg_volume_release_times, int64_t(key));
}

gfx::TextureHandle GpuVolumeRenderer::draw(gfx::Device& d, GpuGasGrid& grid, const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth,
                                           const Material& material, const RenderSettings& settings, render::float3 emberTint) {
    const auto gas = grid.view();
    Words w(settings);
    w.put(frame, scene, depth, material);
    Words::put(w.embers, emberTint);
    w.sound = (!device_ || device_ == &d) && material.valid();
    float box[13] = {gas.origin.x, gas.origin.y, gas.origin.z, gas.cellSize, gas.valid() && gas.device == &d ? float(gas.dimension) : 0};
    Call c{*this, d};
    const ThreadMemory memory;
    return c.take(c.with(nemi_fdg_volume_show_gas, w.floats(), w.whole(), w.ints(), int64_t(0), settings.timingQuality.targetMs,
                         numbers(settings.pointLights.data(), settings.pointLights.size()), fl_arr_f32{box, 13}, int32_t(gas.cells.id), float(gas.tick) * kTick, c.to()));
}

gfx::TextureHandle GpuVolumeRenderer::shapes(gfx::Device& d, const functional::Definition& definition, float seconds, float level, const render::PostFrame& frame,
                                             gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material, const RenderSettings& settings,
                                             const GpuVolumeView* gas, const functional::HybridSettings& hybrid) {
    Words w(settings);
    w.put(frame, scene, depth, material);
    w.sound = (!device_ || device_ == &d) && material.valid() && definition.valid();
    float box[13] = {};
    if (gas) {
        static_assert(sizeof(hybrid) == 8 * 4);
        Words::put(box, gas->origin);
        box[3] = gas->cellSize;
        box[4] = float(gas->dimension);
        std::copy_n(&hybrid.gasDensity, 8, box + 5);
    }
    Call c{*this, d};
    const ThreadMemory memory;
    const auto shapesOf = numbers(&definition);
    const auto picture = c.take(c.with(nemi_fdg_volume_show_shapes, w.floats(), w.whole(), w.ints(), int64_t(settings.timingQualityKey),
                                       settings.timingQuality.targetMs, numbers(settings.pointLights.data(), settings.pointLights.size()), fl_arr_f32{box, 13},
                                       int32_t(gas ? gas->cells.id : 0), shapesOf, fl_arr_u32{reinterpret_cast<uint32_t*>(shapesOf.ptr), shapesOf.len}, seconds, level, c.to()));
    if (c.got[1] >= 0 && settings.screenQualityState) *settings.screenQualityState = {true, uint32_t(c.got[1])};
    return picture;
}

gfx::TextureHandle GpuVolumeRenderer::drawFunctional(gfx::Device& d, const functional::Definition& definition, float seconds, uint32_t detail,
                                                     const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material,
                                                     const RenderSettings& settings) {
    return shapes(d, definition, seconds, float(detail), frame, scene, depth, material, settings, nullptr, {});
}

gfx::TextureHandle GpuVolumeRenderer::drawHybridContinuous(gfx::Device& d, GpuGasGrid& grid, const functional::Definition& definition, float seconds, float level,
                                                           const render::PostFrame& frame, gfx::TextureHandle scene, gfx::TextureHandle depth,
                                                           const Material& material, const RenderSettings& settings, const functional::HybridSettings& hybrid) {
    const auto gas = grid.view();
    if (!gas.valid() || gas.device != &d || !hybrid.valid()) {
        error_ = "Invalid hybrid gas field or mixing settings";
        return {};
    }
    return shapes(d, definition, seconds, level, frame, scene, depth, material, settings, &gas, hybrid);
}

gfx::TextureHandle GpuVolumeRenderer::drawFunctionalBatch(gfx::Device& d, const functional::BatchSource* sources, size_t count, const render::PostFrame& frame,
                                                          gfx::TextureHandle scene, gfx::TextureHandle depth, const Material& material,
                                                          const RenderSettings& settings) {
    const auto fail = [&](const char* why) {
        error_ = why;
        return gfx::TextureHandle{};
    };
    Words w(settings);
    w.put(frame, scene, depth, material);
    w.sound = (!device_ || device_ == &d) && material.valid();
    const auto lamps = numbers(settings.pointLights.data(), settings.pointLights.size());
    const double target = settings.timingQuality.targetMs;
    const int64_t key = int64_t(settings.timingQualityKey);
    Call c{*this, d};
    const ThreadMemory memory;
    error_ = text(nemi_fdg_volume_many_fault(c.door.door(), c.row(), w.floats(), w.whole(), w.ints(), key, target, lamps,
                                             settings.screenQualityState || w.cells || w.filtered || w.first));
    if (!error_.empty()) return {};
    const auto width = unsigned(frame.width), height = unsigned(frame.height);
    std::array<functional::BatchSource, functional::kBatchEffects> chosen{};
    if (settings.screenQuality.enabled) {
        if (!functional::selectBatchScreenQuality(sources, count, settings.screenQuality, frame.viewProj, width, height, settings.steps, settings.shadowSteps,
                                                  chosen, w.steps, w.shadows))
            return fail("Invalid batch screen quality");
        sources = chosen.data();
    }
    functional::BatchPacket packet;
    if (!functional::compileBatch(sources, count, packet)) return fail("Functional batch capacity or source rejected");
    if (settings.batchTileCulling && packet.count) {
        const fl_arr_f32 view{w.view, 16}, back{w.inverse, 16};
        functional::BatchTiles tiles;
        // A view that cannot be turned back well shows all of them everywhere.
        if (nemi_fdg_volume_undoes(view, back, .0001f) && nemi_fdg_volume_undoes(back, view, .0001f) &&
            functional::buildBatchTiles(packet, frame.viewProj, width, height, tiles) && !functional::appendBatchTiles(packet, tiles))
            return fail("Invalid batch tile packet");
    }
    return c.take(c.with(nemi_fdg_volume_show_many, w.floats(), w.whole(), w.ints(), key, target, lamps, numbers(packet.parts.data(), packet.parts.size()),
                         numbers(packet.masks.data(), packet.masks.size()), fl_arr_u32{&packet.count, 4}, fl_arr_f32{&packet.lo.x, 7}, c.to()));
}

} // namespace nemi::spectra::volume

namespace nemi::spectra {
using namespace fledge::detail;

namespace {
struct Over {
    gfx::Device& device;
    std::shared_ptr<gfx::GpuAllocationBudget>& budget;
    bool closing = false;
    static int64_t ask(void* self, int32_t what, int64_t a, int64_t b) {
        auto& o = *static_cast<Over*>(self);
        return volume::account(o.device, o.budget, o.closing, what, a, b);
    }
};
} // namespace

void VolumetricParticleDepthTarget::clear() {
    if (device_) {
        Over over{*device_, budget_, true};
        gfx::DeviceDoor door(*device_);
        const ThreadMemory memory;
        nemi_fdg_volume_drop_over(door.door(), {row_.data(), int64_t(row_.size())}, {&Over::ask, &over});
    }
    error_.clear();
}

gfx::TextureHandle VolumetricParticleDepthTarget::compose(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                                          const std::function<bool(gfx::TextureHandle)>& draw) {
    Over over{device, budget_};
    int32_t got[2] = {};
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    error_ = text(nemi_fdg_volume_draw_over(
        door.door(), {row_.data(), int64_t(row_.size())}, {&Over::ask, &over}, frame.width, frame.height, int32_t(color.id), int32_t(depth.id),
        {[](void* self, int32_t of) { return (*static_cast<const std::function<bool(gfx::TextureHandle)>*>(self))({uint32_t(of)}); },
         const_cast<std::function<bool(gfx::TextureHandle)>*>(&draw)},
        {got, 2}));
    device_ = &device;
    return {uint32_t(got[0])};
}
} // namespace nemi::spectra
