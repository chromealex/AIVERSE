#pragma once
// LIQUA volumetric liquids: CPU reference of the Position Based Fluids solver (Macklin and Mueller 2013).
//
// The solver works in kernel units: every length is divided by the kernel radius h, so h == 1 inside the solver
// and particle positions, distances and kernel values stay near 1. That keeps the deterministic mode (Real = Fixed,
// Q47.16) accurate without special scaling. Positions are stored relative to the container's low corner, so
// they are never negative.
//
// Determinism: every per-particle value is a sum over neighbours of terms that depend only on the pair. In the
// deterministic mode the sum is integer addition, so its order does not matter, and the GPU twin
// (engine/fluid/GpuLiqua.h) returns the same bits. Neighbour lists come from SPATIUM's fixed-radius neighbour grid
// (engine/spatial/GpuNeighborGrid.h): the CPU reference here and the GPU twin use the same lists, including the
// same truncation at maxNeighbors. In the float mode the twin is checked by a stated tolerance.
//
// The template parameter is the scalar (Fixed or FloatReal); simulation code uses LiquaSolver = BasicLiquaSolver<Real>.
#include "engine/core/Fixed.h"
#include "engine/spatial/GpuNeighborGrid.h"
#include <array>
#include <cstdint>
#include <vector>

namespace aiverse::fluid {

// Quantisation of kernel-unit positions to the integer points of the neighbour grid.
inline constexpr int32_t kLiquaGridScale = 4096;          // integer units per kernel radius
inline constexpr int32_t kLiquaGridRadius = kLiquaGridScale + 16; // query radius: a superset of r < 1
inline constexpr uint32_t kLiquaMaxNeighborsLimit = 128;

template <class S>
struct BasicLiquaParams {
    S h = S::fromRatio(1, 10);                // kernel radius, metres
    S spacing = S::fromRatio(1, 2);           // rest spacing between particles, kernel units
    S dt = S::fromRatio(1, 120);              // substep, seconds
    BasicVec3<S> gravity{S{}, S::fromRatio(-981, 100), S{}}; // m/s^2
    BasicVec3<S> boxLo{S{}, S{}, S{}};        // container, metres
    BasicVec3<S> boxHi{S::fromInt(1), S::fromInt(1), S::fromInt(1)};
    int iterations = 3;                       // density constraint iterations per substep
    S relaxation = S::fromRatio(1, 100);      // epsilon of the lambda denominator (constraint softness)
    S viscosity = S::fromRatio(1, 50);        // XSPH velocity smoothing c
    S tensileK = S::fromRatio(1, 1000);       // artificial pressure k (anti-clumping)
    S tensileDq = S::fromRatio(1, 5);         // artificial pressure reference distance, kernel units
    S particleRadius = S::fromRatio(1, 4);    // distance kept from the container walls, kernel units
    uint32_t maxNeighbors = 64;
};

// Validation of user parameters; the solver refuses to run with invalid ones.
template <class S>
inline bool validLiquaParams(const BasicLiquaParams<S>& p) {
    const S zero{};
    if (!(p.h > zero) || !(p.spacing > zero) || !(p.dt > zero) || p.iterations < 1 || p.iterations > 16) return false;
    if (p.spacing > S::fromInt(1) || p.particleRadius < zero || p.relaxation < zero || p.viscosity < zero) return false;
    if (!(p.tensileDq > zero) || !(p.tensileDq < S::fromInt(1))) return false;
    if (p.maxNeighbors < 1 || p.maxNeighbors > kLiquaMaxNeighborsLimit) return false;
    const BasicVec3<S> size = p.boxHi - p.boxLo;
    if (!(size.x > zero) || !(size.y > zero) || !(size.z > zero)) return false;
    // Integer grid must stay inside the neighbour grid's coordinate and cell limits.
    for (S a : {size.x / p.h, size.y / p.h, size.z / p.h})
        if (a > S::fromInt(100000)) return false;
    return true;
}

// Unnormalised poly6 kernel in kernel units: (1 - r^2)^3 for r^2 < 1.
template <class S>
inline S liquaPoly6(S r2) {
    const S one = S::fromInt(1);
    if (!(r2 < one)) return S{};
    const S t = one - r2;
    return t * t * t;
}

// Spiky gradient magnitude matched to the poly6 normalisation: (64/7) (1 - r)^2 / r, so that
// gradient = d * liquaSpikyOverR(r) for the offset d = p_i - p_j. Zero outside the kernel and at r == 0.
template <class S>
inline S liquaSpikyOverR(S r2, S kg) {
    const S one = S::fromInt(1);
    if (!(r2 < one) || !(r2 > S{})) return S{};
    const S r = fxSqrt(r2);
    if (!(r > S{})) return S{};
    const S t = one - r;
    return kg * t * t / r;
}

// Rest density of a cubic lattice with the given spacing (self included), in the same unnormalised units.
template <class S>
inline S liquaLatticeDensity(S spacing) {
    S sum{};
    const int64_t n = (S::fromInt(1) / spacing).toInt() + 1;
    for (int64_t z = -n; z <= n; ++z)
        for (int64_t y = -n; y <= n; ++y)
            for (int64_t x = -n; x <= n; ++x) {
                const S r2 = spacing * spacing * S::fromInt(x * x + y * y + z * z);
                sum += liquaPoly6(r2);
            }
    return sum;
}

// Derived constants shared by the CPU reference and the GPU twin (uploaded once).
template <class S>
struct BasicLiquaConstants {
    S invD0;            // 1 / rest density
    S kg;               // spiky gradient scale (64/7)
    S invWdq;           // 1 / poly6(tensileDq^2)
    S invDt;            // 1 / dt
    BasicVec3<S> gravityDt; // gravity * dt in kernel units per second
    BasicVec3<S> lo, hi;    // clamp box in kernel units
    std::array<uint32_t, 3> gridDims{}; // neighbour grid cells per axis
};

template <class S>
inline BasicLiquaConstants<S> liquaConstants(const BasicLiquaParams<S>& p) {
    BasicLiquaConstants<S> c{};
    const S one = S::fromInt(1);
    c.invD0 = one / liquaLatticeDensity(p.spacing);
    c.kg = S::fromRatio(64, 7);
    c.invWdq = one / liquaPoly6(p.tensileDq * p.tensileDq);
    c.invDt = one / p.dt;
    const S invH = one / p.h;
    c.gravityDt = p.gravity * (invH * p.dt);
    const BasicVec3<S> size = (p.boxHi - p.boxLo) * invH;
    c.lo = {p.particleRadius, p.particleRadius, p.particleRadius};
    c.hi = {size.x - p.particleRadius, size.y - p.particleRadius, size.z - p.particleRadius};
    const S axis[3] = {size.x, size.y, size.z};
    for (int a = 0; a < 3; ++a)
        c.gridDims[a] = uint32_t((axis[a] * S::fromInt(kLiquaGridScale)).floorInt() / kLiquaGridRadius) + 1u;
    return c;
}

template <class S>
inline S liquaClamp(S v, S lo, S hi) { return v < lo ? lo : (hi < v ? hi : v); }

template <class S>
class BasicLiquaSolver {
public:
    using V3 = BasicVec3<S>;

    bool configure(const BasicLiquaParams<S>& p) {
        if (!validLiquaParams(p)) return false;
        params_ = p;
        c_ = liquaConstants(p);
        const uint64_t cells = uint64_t(c_.gridDims[0]) * c_.gridDims[1] * c_.gridDims[2];
        if (cells > spatial::kGpuNeighborMaxCells) return false;
        configured_ = true;
        return true;
    }
    bool configured() const { return configured_; }
    const BasicLiquaParams<S>& params() const { return params_; }
    const BasicLiquaConstants<S>& constants() const { return c_; }

    // Adds a particle at a world position (metres) with a world velocity (m/s). Positions outside the container
    // are clamped into it. Returns false when the solver is not configured or the grid limit is reached.
    bool addParticle(V3 worldPos, V3 worldVel = {}) {
        if (!configured_ || x_.size() >= spatial::kMaxGpuQueryEntries) return false;
        const S invH = S::fromInt(1) / params_.h;
        V3 k = (worldPos - params_.boxLo) * invH;
        k = {liquaClamp(k.x, c_.lo.x, c_.hi.x), liquaClamp(k.y, c_.lo.y, c_.hi.y), liquaClamp(k.z, c_.lo.z, c_.hi.z)};
        x_.push_back(k);
        v_.push_back(worldVel * invH);
        return true;
    }
    // Fills an axis-aligned world box with particles on the rest lattice. Returns the number added.
    uint32_t fillBox(V3 lo, V3 hi) {
        if (!configured_) return 0;
        const S step = params_.spacing * params_.h;
        uint32_t n = 0;
        const S half = step / 2;
        for (S z = lo.z + half; z < hi.z; z += step)
            for (S y = lo.y + half; y < hi.y; y += step)
                for (S x = lo.x + half; x < hi.x; x += step) {
                    if (!addParticle({x, y, z})) return n;
                    ++n;
                }
        return n;
    }

    size_t size() const { return x_.size(); }
    // Kernel-unit state (relative to the container's low corner) for tests, the GPU twin and renderers.
    const std::vector<V3>& positions() const { return x_; }
    const std::vector<V3>& velocities() const { return v_; }
    std::vector<V3>& mutablePositions() { return x_; }
    std::vector<V3>& mutableVelocities() { return v_; }
    V3 worldPosition(size_t i) const { return params_.boxLo + x_[i] * params_.h; }
    V3 worldVelocity(size_t i) const { return v_[i] * params_.h; }
    // Density ratio rho / rho0 of each particle from the last constraint pass (diagnostics).
    const std::vector<S>& densityRatio() const { return density_; }
    const std::vector<uint32_t>& neighborRows() const { return rows_; }

    // One substep: predict, neighbour lists, density constraint iterations, velocity update, XSPH viscosity.
    void step() {
        if (!configured_ || x_.empty()) return;
        const size_t n = x_.size();
        p_.resize(n); lambda_.resize(n); delta_.resize(n); vtmp_.resize(n); density_.resize(n);
        for (size_t i = 0; i < n; ++i) predict(i);
        buildNeighbors();
        for (int it = 0; it < params_.iterations; ++it) {
            for (size_t i = 0; i < n; ++i) lambdaPass(i);
            for (size_t i = 0; i < n; ++i) deltaPass(i);
            for (size_t i = 0; i < n; ++i) applyPass(i);
        }
        for (size_t i = 0; i < n; ++i) velocityPass(i);
        for (size_t i = 0; i < n; ++i) viscosityPass(i);
    }

    // Value bits of the whole state (positions and velocities), for replays and checksums.
    uint64_t hash() const {
        uint64_t h = 1469598103934665603ull;
        auto mix = [&](uint64_t v) { for (int b = 0; b < 8; ++b) { h ^= (v >> (b * 8)) & 0xffu; h *= 1099511628211ull; } };
        mix(x_.size());
        for (size_t i = 0; i < x_.size(); ++i) {
            mix(x_[i].x.bits()); mix(x_[i].y.bits()); mix(x_[i].z.bits());
            mix(v_[i].x.bits()); mix(v_[i].y.bits()); mix(v_[i].z.bits());
        }
        return h;
    }

    // Neighbour grid parameters for the current particle count (shared with the GPU twin).
    spatial::GpuNeighborParams neighborParams() const {
        spatial::GpuNeighborParams g{};
        g.origin = {0, 0, 0, 0};
        g.dims = {c_.gridDims[0], c_.gridDims[1], c_.gridDims[2], c_.gridDims[0] * c_.gridDims[1] * c_.gridDims[2]};
        g.info = {uint32_t(x_.size()), uint32_t(kLiquaGridRadius), uint32_t(kLiquaGridRadius), params_.maxNeighbors};
        return g;
    }
    static std::array<int32_t, 4> gridPoint(const V3& k) {
        const S q = S::fromInt(kLiquaGridScale);
        return {int32_t((k.x * q).floorInt()), int32_t((k.y * q).floorInt()), int32_t((k.z * q).floorInt()), 0};
    }

    // Passes, public so the GPU twin's tests can compare intermediate buffers.
    const std::vector<V3>& predicted() const { return p_; }
    const std::vector<S>& lambdas() const { return lambda_; }

private:
    V3 clampBox(V3 k) const {
        return {liquaClamp(k.x, c_.lo.x, c_.hi.x), liquaClamp(k.y, c_.lo.y, c_.hi.y), liquaClamp(k.z, c_.lo.z, c_.hi.z)};
    }
    void predict(size_t i) {
        v_[i] += c_.gravityDt;
        p_[i] = clampBox(x_[i] + v_[i] * params_.dt);
    }
    void buildNeighbors() {
        points_.resize(p_.size());
        for (size_t i = 0; i < p_.size(); ++i) points_[i] = gridPoint(p_[i]);
        rows_ = spatial::gpuNeighborReference(points_, neighborParams());
    }
    template <class F>
    void forNeighbors(size_t i, F&& f) const {
        const uint32_t stride = params_.maxNeighbors + 1;
        const uint32_t* row = rows_.data() + i * stride;
        const uint32_t count = row[0] < params_.maxNeighbors ? row[0] : params_.maxNeighbors;
        for (uint32_t k = 0; k < count; ++k) f(row[1 + k]);
    }
    void lambdaPass(size_t i) {
        const V3 pi = p_[i];
        S rho = S::fromInt(1); // self term poly6(0)
        V3 gradI{};
        S sumGrad2{};
        forNeighbors(i, [&](uint32_t j) {
            const V3 d = pi - p_[j];
            const S r2 = d.dot(d);
            rho += liquaPoly6(r2);
            const V3 g = d * (liquaSpikyOverR(r2, c_.kg) * c_.invD0);
            gradI += g;
            sumGrad2 += g.dot(g);
        });
        const S ratio = rho * c_.invD0;
        density_[i] = ratio;
        S cst = ratio - S::fromInt(1);
        if (cst < S{}) cst = S{};
        sumGrad2 += gradI.dot(gradI);
        lambda_[i] = -cst / (sumGrad2 + params_.relaxation);
    }
    void deltaPass(size_t i) {
        const V3 pi = p_[i];
        const S li = lambda_[i];
        V3 acc{};
        forNeighbors(i, [&](uint32_t j) {
            const V3 d = pi - p_[j];
            const S r2 = d.dot(d);
            const S w = liquaPoly6(r2) * c_.invWdq;
            const S w2 = w * w;
            const S scorr = -(params_.tensileK * (w2 * w2));
            acc += d * ((li + lambda_[j] + scorr) * liquaSpikyOverR(r2, c_.kg));
        });
        delta_[i] = acc * (-c_.invD0);
    }
    void applyPass(size_t i) { p_[i] = clampBox(p_[i] + delta_[i]); }
    void velocityPass(size_t i) { vtmp_[i] = (p_[i] - x_[i]) * c_.invDt; }
    void viscosityPass(size_t i) {
        const V3 pi = p_[i];
        const V3 vi = vtmp_[i];
        V3 acc{};
        forNeighbors(i, [&](uint32_t j) {
            const V3 d = pi - p_[j];
            acc += (vtmp_[j] - vi) * liquaPoly6(d.dot(d));
        });
        v_[i] = vi + acc * (params_.viscosity * c_.invD0);
        x_[i] = pi;
    }

    BasicLiquaParams<S> params_{};
    BasicLiquaConstants<S> c_{};
    bool configured_ = false;
    std::vector<V3> x_, v_, p_, delta_, vtmp_;
    std::vector<S> lambda_, density_;
    std::vector<std::array<int32_t, 4>> points_;
    std::vector<uint32_t> rows_;
};

using LiquaParams = BasicLiquaParams<Real>;
using LiquaSolver = BasicLiquaSolver<Real>;

} // namespace aiverse::fluid
