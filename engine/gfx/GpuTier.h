// One list of weak mobile GPUs for every quality default (shadows, materials, lights, PRISMA, particles).
// Measured: Galaxy A05s (Adreno 610, 2400x1080, GLES 3.2) ran skirmish at 1.6 fps on the Medium tiers
// (shadows ~0.5 s, materials ~0.23 s a frame); entry-level Adreno 6xx and Bifrost G3x/G5x belong here.
// The names are in engine/fledge/gpu_choice.fdg.
#pragma once
#include <string>

namespace nemi::gfx {

bool isWeakMobileGpu(const std::string& name);
// Mobile GPU families (phones / tablets): ray tracing there runs at most as the hybrid tier.
bool isMobileGpu(const std::string& name);

// Ray-traced reflection tiers (PRISMA rayTracedReflections, RtQualityGovernor): Off = SSR / raster only,
// Hybrid = SSR first and rays where it misses, Full = rays for every eligible pixel.
// Ceiling per device: no ray tracing or no bindless tables, or a weak mobile GPU -> Off; another mobile GPU
// -> Hybrid; everything else -> Full.
enum class RayTracingTier : int { Off = 0, Hybrid = 1, Full = 2 };
RayTracingTier rayTracingTierFor(const std::string& name, bool rayTracing, bool bindlessTables);
inline const char* rayTracingTierName(RayTracingTier t) {
    return t == RayTracingTier::Full ? "full" : t == RayTracingTier::Hybrid ? "hybrid" : "off";
}

} // namespace nemi::gfx
