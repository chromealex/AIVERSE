// The C++ side of engine/fledge/particle_draw.fdg.
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraFxGpuBillboardRenderer.h"
#include "engine/render/shaders/generated/particle_crystals.h"
#include "engine/render/shaders/generated/particle_dots.h"
#include <algorithm>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
template<size_t N> fl_arr_long row(const std::array<int64_t, N>& r) { return {const_cast<int64_t*>(r.data()), int64_t(N)}; }

std::string told(int code, const gfx::Device& device) {
    const SmallMemory memory;
    std::string s = text(nemi_fdg_particle_error(code));
    return code == 2 || code > 21 ? s + device.lastError() : s;
}

using Look = std::array<float, 14>;
Look look(const SpectraFxGpuBillboardRenderer::Appearance& a) {
    return {a.color.x, a.color.y, a.color.z, a.radius, a.additive ? 1.f : 0.f, float(a.shape), a.crystalThicknessRatio, a.crystalNormal.x, a.crystalNormal.y,
            a.crystalNormal.z, a.crystalVariation, a.crystalTumbleTurns, a.crystalEdgeAA ? 1.f : 0.f, float(a.crystalSeed)};
}
fl_arr_f32 row(Look& l) { return {l.data(), int64_t(l.size())}; }
fl_arr_u32 own(std::array<uint32_t, 8>& w) { return {w.data(), 8}; }
} // namespace

bool SpectraFxGpuOrder::done(int code) {
    if (code >= 0) error_ = told(code, *device_);
    return code == 0;
}

bool SpectraFxGpuOrder::make(gfx::Device& device, uint32_t count, bool sorts, gfx::ComputeHandle shared) {
    release();
    device_ = &device;
    const auto kernel = sorts ? compute::particles::sortByDepth() : compute::particles::packSeen();
    gfx::DeviceDoor door(device);
    const SmallMemory memory;
    return done(nemi_fdg_particle_order(door.door(), row(row_), count, sorts, const_cast<compute::Kernel*>(&kernel), int32_t(shared.id)));
}

void SpectraFxGpuOrder::release() {
    if (ready()) {
        gfx::DeviceDoor door(*device_);
        const SmallMemory memory;
        nemi_fdg_particle_order_drop(door.door(), row(row_));
    }
    device_ = nullptr;
}

bool SpectraFxGpuOrder::preparedFor(const SpectraFxGpuEvolution& particles) const {
    if (!ready()) return false;
    gfx::DeviceDoor door(*device_);
    return nemi_fdg_particle_is_made(door.door(), row(row_), {const_cast<int64_t*>(particles.numbers()), 32});
}

uint64_t SpectraFxGpuOrder::nominalGpuBytes() const { return uint64_t(nemi_fdg_particle_order_bytes(row(row_))); }

uint32_t SpectraFxGpuOrder::frame(int what) const {
    const uint64_t at = ready() ? device_->frameSerial() : 0;
    return at ? uint32_t(row_[4 + (at % kBufferedFrames) * 5 + size_t(what)]) : 0;
}

bool SpectraFxGpuCompaction::prepare(const SpectraFxGpuEvolution& particles) {
    if (!ready()) return false;
    gfx::DeviceDoor door(*device_);
    const SmallMemory memory;
    return done(nemi_fdg_particle_pack(door.door(), row(row_), {const_cast<int64_t*>(particles.numbers()), 32}));
}

bool SpectraFxGpuAlphaSort::prepare(const SpectraFxGpuEvolution& particles, render::float3 eye, render::float3 ahead) {
    if (!ready()) return false;
    gfx::DeviceDoor door(*device_);
    const SmallMemory memory;
    return done(nemi_fdg_particle_sort(door.door(), row(row_), {const_cast<int64_t*>(particles.numbers()), 32}, eye.x, eye.y, eye.z, ahead.x, ahead.y, ahead.z));
}

bool SpectraFxGpuBillboardRenderer::requiresCrystalIdentity(const Appearance& a) noexcept {
    Look l = look(a);
    return nemi_fdg_particle_needs_names(row(l));
}

bool SpectraFxGpuBillboardRenderer::validAppearance(const Appearance& a) noexcept {
    Look l = look(a);
    return a.crystalSeed <= 0xffffffu && nemi_fdg_particle_is_look(row(l));
}

bool SpectraFxGpuBillboardRenderer::composeLiveBillboard(const Appearance& base, const LiveFxAppearance& value, Appearance& out) noexcept {
    if (base.shape != Shape::Billboard || !value.valid() || !validAppearance(base)) return false;
    auto next = base;
    next.color = {base.color.x * value.tint[0], base.color.y * value.tint[1], base.color.z * value.tint[2]};
    next.radius = base.radius * value.size;
    if (!validAppearance(next)) return false;
    out = next;
    return true;
}

bool SpectraFxGpuBillboardRenderer::made(int code) {
    error_ = told(code, *device_);
    return code == 0;
}

bool SpectraFxGpuBillboardRenderer::init(gfx::Device& device) {
    release();
    device_ = &device;
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    using namespace render::particle_dots;
    return made(nemi_fdg_particle_draw_make(door.door(), own(with_), false, given(kVertex), given(kFragment), given(kMetal)));
}

bool SpectraFxGpuBillboardRenderer::prepareAppearance(const Appearance& a) {
    if (!ready() || !validAppearance(a)) return false;
    if (a.shape == Shape::Billboard || with_[5]) return true;
    gfx::DeviceDoor door(*device_);
    const ThreadMemory memory;
    using namespace render::particle_crystals;
    return made(nemi_fdg_particle_draw_make(door.door(), own(with_), true, given(kVertex), given(kFragment), given(kMetal)));
}

void SpectraFxGpuBillboardRenderer::release() {
    if (ready()) {
        gfx::DeviceDoor door(*device_);
        const SmallMemory memory;
        nemi_fdg_particle_draw_drop(door.door(), own(with_));
    }
    device_ = nullptr;
}

bool SpectraFxGpuBillboardRenderer::draw(const SpectraFxGpuEvolution& particles, const render::mat4& viewProj, render::float3 right, render::float3 up,
                                         const Appearance& a, const SpectraFxGpuCompaction* packed, const SpectraFxGpuAlphaSort* sorted, float opacity,
                                         gfx::TextureHandle tints) {
    if (!ready()) return false;
    std::array<float, 23> view{};
    std::copy(viewProj.m, viewProj.m + 16, view.begin());
    const float rest[7] = {right.x, right.y, right.z, up.x, up.y, up.z, opacity};
    std::copy(rest, rest + 7, view.begin() + 16);
    Look l = look(a);
    gfx::DeviceDoor door(*device_);
    const SmallMemory memory;
    return nemi_fdg_particle_draw(door.door(), own(with_), {const_cast<int64_t*>(particles.numbers()), 32}, sorted ? row(sorted->row_) : fl_arr_long{},
                                  packed ? row(packed->row_) : fl_arr_long{}, fl_arr_f32{view.data(), int64_t(view.size())}, row(l), int32_t(tints.id));
}
} // namespace nemi::fx
