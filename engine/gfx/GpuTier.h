// One list of weak mobile GPUs for every quality default (shadows, materials, lights, PRISMA, particles).
// Measured: Galaxy A05s (Adreno 610, 2400x1080, GLES 3.2) ran skirmish at 1.6 fps on the Medium tiers
// (shadows ~0.5 s, materials ~0.23 s a frame); entry-level Adreno 6xx and Bifrost G3x/G5x belong here.
#pragma once
#include <string>

namespace aiverse::gfx {

inline bool isWeakMobileGpu(const std::string& name) {
    for (const char* weak : {"Mali-4", "Mali-T", "Mali-G31", "Mali-G51", "Mali-G52",
                             "Adreno (TM) 3", "Adreno (TM) 4", "Adreno (TM) 50", "Adreno (TM) 51",
                             "Adreno (TM) 60", "Adreno (TM) 610", "Adreno (TM) 612", "Adreno (TM) 613",
                             "PowerVR SGX", "PowerVR Rogue GE", "PowerVR Rogue GX6"})
        if (name.find(weak) != std::string::npos) return true;
    return false;
}

// Mobile GPU families (phones / tablets): ray tracing there runs at most as the hybrid tier.
inline bool isMobileGpu(const std::string& name) {
    for (const char* mobile : {"Adreno", "Mali", "PowerVR", "Xclipse", "Immortalis", "Apple A"})
        if (name.find(mobile) != std::string::npos) return true;
    return false;
}

// Ray-traced reflection tiers (PRISMA rayTracedReflections, RtQualityGovernor): Off = SSR / raster only,
// Hybrid = SSR first and rays where it misses, Full = rays for every eligible pixel.
// Ceiling per device: no ray tracing or no bindless tables, or a weak mobile GPU -> Off; another mobile GPU
// -> Hybrid; everything else -> Full.
enum class RayTracingTier : int { Off = 0, Hybrid = 1, Full = 2 };
inline RayTracingTier rayTracingTierFor(const std::string& name, bool rayTracing, bool bindlessTables) {
    if (!rayTracing || !bindlessTables || isWeakMobileGpu(name)) return RayTracingTier::Off;
    return isMobileGpu(name) ? RayTracingTier::Hybrid : RayTracingTier::Full;
}
inline const char* rayTracingTierName(RayTracingTier t) {
    return t == RayTracingTier::Full ? "full" : t == RayTracingTier::Hybrid ? "hybrid" : "off";
}

} // namespace aiverse::gfx
