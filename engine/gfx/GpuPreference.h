// Which GPU a machine with several of them (laptops: integrated + discrete) draws on. One process-wide
// preference, read by every backend that can choose: Vulkan, Direct3D 11, Metal, WebGL2 and WebGPU. OpenGL
// has no call to choose; there the platform layer asks the driver (engine/platform/windows, .../linux).
// The platform resolves it before the device exists: AIVERSE_GPU, --gpu, game.json "gpu" (docs/gpu-choice.md).
#pragma once
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

namespace aiverse::gfx {

enum class GpuPreference : uint8_t {
    HighPerformance,   // default: the discrete GPU
    LowPower,          // the integrated GPU: battery, quiet fans
    System             // the engine does not choose: the driver and the OS settings decide
};

inline const char* gpuPreferenceName(GpuPreference p) {
    return p == GpuPreference::LowPower ? "low-power" : p == GpuPreference::System ? "system" : "high-performance";
}
// False (and `out` untouched) for anything but the three names.
inline bool parseGpuPreference(const std::string& s, GpuPreference& out) {
    for (GpuPreference p : {GpuPreference::HighPerformance, GpuPreference::LowPower, GpuPreference::System})
        if (s == gpuPreferenceName(p)) { out = p; return true; }
    return false;
}

namespace detail {
inline GpuPreference& gpuPreferenceStorage() {
    static GpuPreference value = [] {   // tools and tests that create a device without platform::run
        GpuPreference p = GpuPreference::HighPerformance;
        if (const char* e = std::getenv("AIVERSE_GPU")) parseGpuPreference(e, p);
        return p;
    }();
    return value;
}
} // namespace detail
// Set on the main thread before the first device is created.
inline void setGpuPreference(GpuPreference p) { detail::gpuPreferenceStorage() = p; }
inline GpuPreference gpuPreference() { return detail::gpuPreferenceStorage(); }

enum class GpuKind : uint8_t { Other, Software, Virtual, Integrated, Discrete };
struct GpuCandidate {
    GpuKind kind = GpuKind::Other;
    uint64_t memoryBytes = 0;   // device-local memory; decides between two GPUs of one kind
    bool usable = true;         // can draw and present here
};
// Index of the GPU to use, -1 when none is usable. Equal candidates keep the driver's order. System takes the
// first real GPU: a software rasterizer is never preferred over hardware.
inline int chooseGpu(const std::vector<GpuCandidate>& gpus, GpuPreference pref) {
    auto rank = [pref](GpuKind k) {
        const bool low = pref == GpuPreference::LowPower;
        switch (k) {
            case GpuKind::Discrete: return low ? 3 : 4;
            case GpuKind::Integrated: return pref == GpuPreference::HighPerformance ? 3 : 4;
            case GpuKind::Virtual: return 2;
            default: return 1;
        }
    };
    int best = -1;
    for (size_t i = 0; i < gpus.size(); ++i) {
        if (!gpus[i].usable) continue;
        if (best < 0) { best = int(i); continue; }
        const GpuCandidate& a = gpus[i];
        const GpuCandidate& b = gpus[size_t(best)];
        const int ra = rank(a.kind), rb = rank(b.kind);
        if (ra > rb || (ra == rb && pref == GpuPreference::HighPerformance && a.kind == b.kind && a.memoryBytes > b.memoryBytes)) best = int(i);
    }
    return best;
}

} // namespace aiverse::gfx
