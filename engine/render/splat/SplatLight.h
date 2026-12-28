// Light probe from a splat scan (stage G6, docs/splats.md): the irradiance a point inside a scanned place receives
// from the scan itself, as L1 spherical harmonics in the layout of bake::LightProbeGrid (12 floats: a.rgb, bx.rgb,
// by.rgb, bz.rgb; irradiance(n) = a + bx n.x + by n.y + bz n.z). Each splat with opacity a, mean scale r at
// distance s along unit d contributes its colour c (sRGB approximated by gamma 2) over the solid angle
// w = min(a pi r^2 / s^2, 2 pi): M0 += c w, M1 += c w d. When the weights add up to more than the full sphere
// (dense scans overlap) both moments are scaled down to 4 pi. Then a = M0 / 4, b = M1 / 2 (least-squares L1 fit of
// the radiance, convolved with the cosine lobe). Occlusion between splats is ignored: an approximation for ambient
// light of models placed in the scan, not a renderer of the scan.
//
// CPU reference in engine/fledge/splat_ground.fdg; GPU twin GpuSplatLight.h, check Tolerance (baked data): the splats are split into
// kSplatLightLanes strided lanes summed in the same order on both sides; stated bound: every coefficient within
// 1e-4 relative of the largest one (checked by tests/render/splat_gpu_fixture.h).
#pragma once
#include "SplatProxy.h"

#include <array>
#include <span>
#include <vector>

namespace nemi::render::splat {

inline constexpr uint32_t kSplatLightLanes = 4096;
inline constexpr float kSplatLightPi = 3.14159265358979f;

struct alignas(16) SplatLightUniforms {
    float probe[4];      // x, y, z, 0 (object space)
    uint32_t info[4];    // splats, lanes, 0, 0
};

// Linear colour per splat (rgb, 0), from SH DC like splatBaseColour, squared (gamma 2).
std::vector<float> packSplatLightColours(const SplatCloud& c);

// Lanes -> the 12 probe coefficients (shared by both paths).
std::array<float, 12> finishSplatLight(std::span<const float> lanes, uint32_t laneCount, float* totalWeight = nullptr);

std::array<float, 12> splatLightProbeCpu(const SplatCloud& c, const float probe[3], float* totalWeight = nullptr);

// Irradiance of the probe for normal n (as bake::LightProbeGrid::irradiance).
std::array<float, 3> splatLightIrradiance(const std::array<float, 12>& c, const float n[3]);

} // namespace nemi::render::splat
