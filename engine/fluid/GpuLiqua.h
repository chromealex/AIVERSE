#pragma once
// GPU twin of the LIQUA substep (engine/fluid/Liqua.h): Vulkan, GLES 3.1 and Metal from one kernel body per pass.
// Each pass follows the CPU reference's operation order term by term; neighbour lists come from SPATIUM's
// GpuNeighborGrid on the same quantised points as gpuNeighborReference, so both sides visit the same neighbours.
//   deterministic mode (Fixed): bit for bit with BasicLiquaSolver<Fixed> after any number of substeps;
//   float mode (FloatReal on the CPU, float on the GPU): within a stated tolerance for one substep.
// Passes: predict (+ grid points) -> neighbour grid -> iterations x (lambda, delta, apply) -> velocity -> viscosity.
// Buffers stay on the GPU between substeps; read back only for parity checks or CPU consumers.
#include "Liqua.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/liqua.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace nemi::fluid {

// Real constants in the uniform word array (index of the real, not of the word).
enum GpuLiquaConst : uint32_t {
    kLqInvD0 = 0, kLqKg, kLqInvWdq, kLqInvDt, kLqDt, kLqRelax, kLqOpen, kLqTensileK,
    kLqGravity = 8, kLqLo = 11, kLqHi = 14, kLqSize = 17, kLqBoundary = 20, kLqSdfOrigin = 37, kLqSdfInvCell = 40,
    kLqRadius = 41, kLqAmbient = 42, kLqMaterials = 43, kLqMaterialReals = 10,
    kLqZone = kLqMaterials + kLqMaterialReals * kLiquaMaxMaterials,   // x z radius top bottom (kernel units)
    kLqConstCount = kLqZone + 5
};
static_assert(kLqZone == 123);
static_assert(kLqBoundary + kLiquaBoundarySamples + 1 == kLqSdfOrigin);
static_assert(kLqConstCount * 2 <= 64 * 4);
// Per-particle layouts (reals): state x y z vx vy vz temperature material; lam lambda ratio bgrad(3) cohesion phi;
// vtmp vx vy vz viscosity phi.
inline constexpr uint32_t kLqStateReals = 8, kLqLamReals = 7, kLqVtmpReals = 5;

struct alignas(16) GpuLiquaParams {
    std::array<uint32_t, 4> info{};                      // particles, maxNeighbors, bodies, first body real in sdf buffer
    std::array<uint32_t, 4> sdf{};                       // SDF samples per axis, enabled
    std::array<std::array<uint32_t, 4>, 64> c{};         // kLqConstCount reals as words
};
static_assert(sizeof(GpuLiquaParams) == 1056);

struct GpuLiquaBuffers {
    gfx::BufferHandle state;          // kLqStateReals per particle (gpuLiquaPackState)
    gfx::BufferHandle pred;           // 3 reals per particle
    gfx::BufferHandle lam;            // kLqLamReals per particle (gpuLiquaPackLam sets the cohesion slot)
    gfx::BufferHandle sdf;            // gpuLiquaPackSdf: SDF samples then bodies (16 reals each), kernel units
    gfx::BufferHandle contact;        // 4 reals per particle: body push xyz, body index + 1
    gfx::BufferHandle bodyOut;        // 6 reals per body: push sum xyz, moment sum xyz (BasicLiquaSolver::bodyPush)
    gfx::BufferHandle delta;          // 3 reals per particle (after the iterations: new temperature in slot 0)
    gfx::BufferHandle vtmp;           // kLqVtmpReals per particle
    spatial::GpuNeighborBuffers grid; // points / pairs / radix scratch / ranges / neighbour rows
};

template <class S>
inline GpuLiquaParams gpuLiquaParams(const BasicLiquaSolver<S>& s) {
    const auto& c = s.constants();
    const auto& p = s.params();
    std::vector<uint32_t> w;
    for (S v : {c.invD0, c.kg, c.invWdq, c.invDt, p.dt, p.relaxation, p.open ? S::fromInt(1) : S{}, p.tensileK,
                c.gravityDt.x, c.gravityDt.y, c.gravityDt.z, c.lo.x, c.lo.y, c.lo.z, c.hi.x, c.hi.y, c.hi.z,
                c.size.x, c.size.y, c.size.z})
        compute::gpuRealAppend(w, v);
    for (S v : c.boundary) compute::gpuRealAppend(w, v);
    const auto& sdf = s.sdf();
    for (S v : {sdf.origin.x, sdf.origin.y, sdf.origin.z, s.sdfInvCell(), p.particleRadius, p.ambientTemp})
        compute::gpuRealAppend(w, v);
    for (const auto& m : p.materials)
        for (S v : {m.viscosity, m.viscosityCold, m.hotTemp, m.coldTemp, m.cohesion, m.coolRate, m.diffusion, m.solidTemp,
                    m.yieldSpeed, m.solidifies ? S::fromInt(1) : S{}})
            compute::gpuRealAppend(w, v);
    for (S v : {c.zoneX, c.zoneZ, c.zoneR, c.zoneTop, c.zoneBottom}) compute::gpuRealAppend(w, v);   // 123..127
    GpuLiquaParams g;
    g.info = {uint32_t(s.size()), p.maxNeighbors, uint32_t(s.bodies().size()), uint32_t(sdf.values.size())};
    g.sdf = {sdf.dims[0], sdf.dims[1], sdf.dims[2], sdf.values.empty() ? 0u : 1u};
    for (size_t k = 0; k < w.size(); ++k) g.c[k / 4][k % 4] = w[k];
    return g;
}

template <class S>
inline std::vector<uint32_t> gpuLiquaPackState(const BasicLiquaSolver<S>& s) {
    std::vector<uint32_t> w;
    w.reserve(s.size() * kLqStateReals * compute::kGpuRealWords<S>);
    for (size_t i = 0; i < s.size(); ++i) {
        const auto& x = s.positions()[i];
        const auto& v = s.velocities()[i];
        for (S r : {x.x, x.y, x.z, v.x, v.y, v.z, s.temperatures()[i], S::fromInt(s.materials()[i])}) compute::gpuRealAppend(w, r);
    }
    return w;
}
// lam with the cohesion slot of every particle filled (the other slots are written by the solver).
template <class S>
inline std::vector<uint32_t> gpuLiquaPackLam(const BasicLiquaSolver<S>& s) {
    std::vector<uint32_t> w;
    for (size_t i = 0; i < s.size(); ++i)
        for (uint32_t k = 0; k < kLqLamReals; ++k)
            compute::gpuRealAppend(w, k == 5 ? s.params().materials[s.materials()[i]].cohesion : S{});
    return w;
}
// Positions, velocities and temperatures from a read-back state buffer.
template <class S>
inline void gpuLiquaUnpackState(const std::vector<uint32_t>& w, size_t count, std::vector<BasicVec3<S>>& x,
                                std::vector<BasicVec3<S>>& v, std::vector<S>& t) {
    x.resize(count); v.resize(count); t.resize(count);
    auto r = [&](size_t k) { return compute::gpuRealRead(w.data(), k, S{}); };
    for (size_t i = 0; i < count; ++i) {
        const size_t b = i * kLqStateReals;
        x[i] = {r(b), r(b + 1), r(b + 2)};
        v[i] = {r(b + 3), r(b + 4), r(b + 5)};
        t[i] = r(b + 6);
    }
}

template <class S>
inline std::vector<uint32_t> gpuLiquaPack(const std::vector<BasicVec3<S>>& v) {
    std::vector<uint32_t> w;
    w.reserve(v.size() * 3 * compute::kGpuRealWords<S>);
    for (const auto& e : v) { compute::gpuRealAppend(w, e.x); compute::gpuRealAppend(w, e.y); compute::gpuRealAppend(w, e.z); }
    return w;
}
template <class S>
inline std::vector<BasicVec3<S>> gpuLiquaUnpack(const std::vector<uint32_t>& w, size_t count) {
    std::vector<BasicVec3<S>> v(count);
    for (size_t i = 0; i < count; ++i)
        v[i] = {compute::gpuRealRead(w.data(), i * 3, S{}), compute::gpuRealRead(w.data(), i * 3 + 1, S{}),
                compute::gpuRealRead(w.data(), i * 3 + 2, S{})};
    return v;
}
template <class S>
inline std::vector<uint32_t> gpuLiquaPackSdf(const BasicLiquaSolver<S>& s) {
    std::vector<uint32_t> w;
    for (S v : s.sdf().values) compute::gpuRealAppend(w, v);
    for (const auto& b : s.bodies()) {
        compute::gpuRealAppend(w, S::fromInt(int64_t(b.shape)));
        for (const auto& v : {b.center, b.halfExtents, b.axes[0], b.axes[1], b.axes[2]}) {
            compute::gpuRealAppend(w, v.x); compute::gpuRealAppend(w, v.y); compute::gpuRealAppend(w, v.z);
        }
    }
    if (w.empty()) w.assign(4, 0u);
    return w;
}
// Bytes of one per-particle buffer holding `reals` reals per particle.
template <class S>
inline size_t gpuLiquaBytes(size_t particles, size_t reals) { return particles * reals * compute::kGpuRealWords<S> * 4; }

namespace gpu_liqua_detail {
enum class Pass : uint32_t { Predict, Lambda, Delta, Apply, Velocity, Viscosity, Clear, Bodies, Heat, Material, Total };
} // namespace gpu_liqua_detail

// One GpuLiquaSolver compiles the kernels for one numeric mode (deterministic: Fixed words, else float words).
class GpuLiquaSolver {
    using Pass = gpu_liqua_detail::Pass;
    spatial::GpuKernelSet set_;
    spatial::GpuNeighborGrid grid_;
    bool deterministic_ = true;

public:
    static bool supported(const gfx::Device& d) {
        return spatial::gpuKernelSupported(d, 4) && spatial::GpuNeighborGrid::supported(d);
    }
    bool deterministic() const { return deterministic_; }
    bool initialize(gfx::Device& d, bool deterministic) {
        if (!supported(d)) return false;
        if (set_.ready(d) && deterministic_ != deterministic) return false;
        deterministic_ = deterministic;
        namespace kernels = compute::liqua; // in the order of Pass
        const bool exact = deterministic;
        if (!set_.initialize(d, {kernels::predict(exact), kernels::pressure(exact), kernels::correct(exact), kernels::apply(exact),
                                 kernels::velocity(exact), kernels::viscosity(exact), kernels::clear(exact), kernels::bodies(exact),
                                 kernels::heat(exact), kernels::settle(exact)}, "LIQUA GPU solver")) return false;
        if (!grid_.initialize(d)) { set_.shutdown(d); return false; }
        return true;
    }
    // Encodes one substep (no completion). `grid` comes from BasicLiquaSolver::neighborParams() for the same
    // particle count; `iterations` from its params. False: nothing usable was written.
    bool step(gfx::Device& d, const GpuLiquaBuffers& b, const GpuLiquaParams& p, const spatial::GpuNeighborParams& grid,
              int iterations) {
        const uint32_t n = p.info[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || grid.info[0] != n ||
            grid.info[3] != p.info[1] || iterations < 1 || iterations > 16) return false;
        if (!spatial::gpuBuffersDistinct({b.state, b.pred, b.lam, b.delta, b.vtmp, b.sdf, b.contact, b.bodyOut, b.grid.points,
                                          b.grid.neighbors}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t real = deterministic_ ? 8 : 4;
        const size_t sdfCount = p.sdf[3] ? size_t(p.sdf[0]) * p.sdf[1] * p.sdf[2] : 0;
        if (p.sdf[3] && (p.sdf[0] < 2 || p.sdf[1] < 2 || p.sdf[2] < 2)) return false;
        const uint32_t bodies = p.info[2];
        if (bodies > kLiquaMaxBodies || (sdfCount && p.info[3] != sdfCount)) return false;
        if (!bufferFits(d, b.sdf, std::max<size_t>((sdfCount + size_t(bodies) * 16) * real, 16)) ||
            !bufferFits(d, b.contact, n * 4 * real) || !bufferFits(d, b.bodyOut, std::max<size_t>(size_t(bodies) * 6 * real, 16)))
            return false;
        if (!bufferFits(d, b.state, n * kLqStateReals * real) || !bufferFits(d, b.pred, n * 3 * real) ||
            !bufferFits(d, b.lam, n * kLqLamReals * real) || !bufferFits(d, b.delta, n * 3 * real) ||
            !bufferFits(d, b.vtmp, n * kLqVtmpReals * real))
            return false;
        const auto rows = b.grid.neighbors;
        if (!set_.encode(d, size_t(Pass::Predict), {b.state, b.pred, b.grid.points}, &p, sizeof p, n)) return false;
        if (bodies && !set_.encode(d, size_t(Pass::Clear), {b.contact}, &p, sizeof p, n)) return false;
        if (!grid_.build(d, b.grid, grid)) return false;
        for (int it = 0; it < iterations; ++it) {
            if (!set_.encode(d, size_t(Pass::Lambda), {b.pred, rows, b.lam, b.sdf}, &p, sizeof p, n)) return false;
            if (!set_.encode(d, size_t(Pass::Delta), {b.pred, rows, b.lam, b.delta}, &p, sizeof p, n)) return false;
            if (!set_.encode(d, size_t(Pass::Apply), {b.pred, b.delta, b.sdf, b.contact}, &p, sizeof p, n)) return false;
        }
        if (!set_.encode(d, size_t(Pass::Velocity), {b.pred, b.state, b.vtmp, b.lam}, &p, sizeof p, n)) return false;
        if (!set_.encode(d, size_t(Pass::Viscosity), {b.pred, b.vtmp, rows, b.state}, &p, sizeof p, n)) return false;
        if (!set_.encode(d, size_t(Pass::Heat), {b.pred, rows, b.state, b.delta}, &p, sizeof p, n)) return false;
        if (!set_.encode(d, size_t(Pass::Material), {b.state, b.delta}, &p, sizeof p, n)) return false;
        return !bodies || set_.encode(d, size_t(Pass::Bodies), {b.pred, b.contact, b.sdf, b.bodyOut}, &p, sizeof p, bodies);
    }
    void shutdown(gfx::Device& d) {
        set_.shutdown(d);
        grid_.shutdown(d);
    }
};

} // namespace nemi::fluid
