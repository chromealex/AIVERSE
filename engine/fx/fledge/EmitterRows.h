#pragma once
// Rows of numbers that the emitters of the GPU have in common (engine/fledge/fx_arena.fdg, fx_emitter.fdg).
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraFxGpuBillboardRenderer.h"
#include "engine/fx/SpectraFxGpuLod.h"
#include "engine/fx/SpectraFxGpuSpawnScheduler.h"
#include <array>
#include <bit>

namespace nemi::fx::rows {
inline int64_t bits(float x) { return std::bit_cast<int32_t>(x); }

// particle_draw.fdg
inline std::array<float, 14> look(const SpectraFxGpuBillboardRenderer::Appearance& a) {
    return {a.color.x, a.color.y, a.color.z, a.radius, a.additive ? 1.f : 0.f, float(a.shape), a.crystalThicknessRatio, a.crystalNormal.x, a.crystalNormal.y,
            a.crystalNormal.z, a.crystalVariation, a.crystalTumbleTurns, a.crystalEdgeAA ? 1.f : 0.f, a.crystalSeed <= 0xffffffu ? float(a.crystalSeed) : 1e9f};
}
// A step of particle_pool.fdg without its time.
inline std::array<float, 9> surroundings(const SpectraFxGpuEnvironment& e) {
    return {e.acceleration.x, e.acceleration.y, e.acceleration.z, e.damping, e.groundHeight, e.restitution, e.tangentRetention, e.collideGround ? 1.f : 0.f,
            e.reportImpacts ? 1.f : 0.f};
}
// GpuBirths of gpu_particles.fdg, as births_at of fx_backend.fdg reads them.
inline std::array<int64_t, 10> births(const SpectraFxGpuSpawnSettings& s) {
    return {bits(s.particlesPerSecond), bits(s.particlesPerMeter), s.startupBurst, bits(s.lifetime), bits(s.speed), bits(s.spread), s.seed,
            s.maxSpawnsPerFrame, int64_t(s.shape), bits(s.radius)};
}
inline std::array<int64_t, 4> distances(const SpectraFxGpuLodSettings& l) {
    return {bits(l.nearDistance), bits(l.farDistance), bits(l.farSpawnScale), bits(l.cullBeyondFar ? 1.f : 0.f)};
}
inline std::array<float, 23> view(const render::mat4& m, render::float3 right, render::float3 up, float opacity = 1.f) {
    std::array<float, 23> v{};
    std::copy(m.m, m.m + 16, v.begin());
    const float rest[7] = {right.x, right.y, right.z, up.x, up.y, up.z, opacity};
    std::copy(rest, rest + 7, v.begin() + 16);
    return v;
}
inline std::array<float, 5> tint(const LiveFxAppearance& a) { return {a.tint[0], a.tint[1], a.tint[2], a.tint[3], a.size}; }
inline std::array<float, 5> flow(const LiveSpawnEmission& e) { return {e.particlesPerSecond, e.particlesPerMeter, e.particleLifetime, e.particleSpeed, e.spread}; }
inline LiveFxAppearance tintOf(const float* v) { return {{v[0], v[1], v[2], v[3]}, v[4]}; }
inline LiveSpawnEmission flowOf(const float* v) { return {v[0], v[1], v[2], v[3], v[4]}; }

// A number that no other look or births have.
inline int64_t number(bool ofLook) {
    if (ofLook) {
        LiveGpuFxAppearanceData d;
        LiveGpuFxAppearanceState::activate(d);
        return int64_t(d.publication_);
    }
    LiveSpawnEmissionData d;
    LiveSpawnEmissionRevision::activate(d);
    return int64_t(d.publication_);
}

struct Inside {
    explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
    ~Inside() { nemi_fdg_memory_use(before); }
    fl_memory* before;
};
} // namespace nemi::fx::rows
