// GPU twins of the map generator's integer algorithms (Vulkan, GLES 3.1, Metal from one body), bit-identical
// to the CPU references:
//  - GpuGenNoise: GenNoise.h valueNoise2, gradNoise2, gradNoise3, fbm2, fbm3 (octaves, gain, ridged mix,
//    domain warp, value basis) for a batch of points. Every int64 product and arithmetic shift of the CPU
//    code is done on (lo, hi) pairs with 32-bit operations (engine/compute/shaders/wide.fdg), so the result is the
//    same int32 on every backend. Limits (checked by gpuGenNoiseParams / gpuGenNoiseFits): octaves 0..30,
//    gain <= 65536, |coordinate| < 2^32 (Q16, i.e. 65536 lattice cells); the generator stays far inside.
//  - GpuGenDistance: distanceToSources (GenDistance.h), the capped 8-neighbour water distance. The BFS
//    result is the unique min(cap, chessboard distance to a source), which cap Jacobi passes of
//    d = min(d, neighbour + 1) reproduce exactly.
// The generator itself still runs on the CPU at match start (lockstep needs the same map everywhere, and a
// map is generated once); the twins let tools and previews fill large fields on the GPU with the same values.
#pragma once
#include "GenDistance.h"
#include "GenNoise.h"
#include "engine/compute/shaders/generated/map_noise.h"
#include "engine/compute/shaders/generated/map_distance.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <optional>
#include <vector>

namespace nemi::gen {

enum class GpuGenNoiseKind : uint32_t { Value2 = 0, Gradient2 = 1, Gradient3 = 2, Fbm2 = 3, Fbm3 = 4 };

struct GpuGenNoiseRequest {
    GpuGenNoiseKind kind = GpuGenNoiseKind::Fbm2;
    uint32_t seed = 1;
    Fbm fbm{};                 // used by Fbm2 / Fbm3
};

struct alignas(16) GpuGenNoiseParams {
    std::array<uint32_t, 4> info{};    // count, kind, octaves, value basis
    std::array<uint32_t, 4> seeds{};   // seed
    std::array<int32_t, 4> shape{};    // gain, ridged, warp
};

inline std::optional<GpuGenNoiseParams> gpuGenNoiseParams(const GpuGenNoiseRequest& r, uint32_t count) {
    if (!count || count > spatial::kMaxGpuQueryEntries || uint32_t(r.kind) > 4) return std::nullopt;
    if (r.fbm.octaves < 0 || r.fbm.octaves > 30 || r.fbm.gain > kOne) return std::nullopt;
    GpuGenNoiseParams p;
    p.info = {count, uint32_t(r.kind), uint32_t(r.fbm.octaves), r.fbm.value ? 1u : 0u};
    p.seeds = {r.seed, 0, 0, 0};
    p.shape = {r.fbm.gain, r.fbm.ridged, r.fbm.warp, 0};
    return p;
}

constexpr int64_t kGpuGenCoordinateLimit = int64_t(1) << 32;
inline bool gpuGenNoiseFits(int64_t x, int64_t y, int64_t z) {
    auto ok = [](int64_t v) { return v > -kGpuGenCoordinateLimit && v < kGpuGenCoordinateLimit; };
    return ok(x) && ok(y) && ok(z);
}

inline int32_t gpuGenNoiseReference(const GpuGenNoiseRequest& r, int64_t x, int64_t y, int64_t z) {
    switch (r.kind) {
        case GpuGenNoiseKind::Value2: return valueNoise2(x, y, r.seed);
        case GpuGenNoiseKind::Gradient2: return gradNoise2(x, y, r.seed);
        case GpuGenNoiseKind::Gradient3: return gradNoise3(x, y, z, r.seed);
        case GpuGenNoiseKind::Fbm2: return fbm2(x, y, r.seed, r.fbm);
        default: return fbm3(x, y, z, r.seed, r.fbm);
    }
}

// points: 3 x int64 per point (x, y, z; z ignored by the 2D kinds); out: int32 per point.
class GpuGenNoise {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 2); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::map_noise::noise()}, "GPU map generator noise");
    }
    bool dispatch(gfx::Device& d, gfx::BufferHandle points, gfx::BufferHandle out, const GpuGenNoiseParams& p) {
        const uint32_t n = p.info[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({points, out})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, points, size_t(n) * 24) || !bufferFits(d, out, size_t(n) * 4)) return false;
        return set_.encode(d, 0, {points, out}, &p, sizeof p, n);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

struct alignas(16) GpuGenDistanceParams { std::array<uint32_t, 4> info{}; };

// src: uint32 per cell (0 / nonzero); a, b: int32 per cell. After run() the result is in b when cap is odd
// (resultInB), otherwise in a.
class GpuGenDistance {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::map_distance::begin(), compute::map_distance::relax()}, "GPU map generator distance");
    }
    static bool resultInB(int cap) { return cap % 2 == 1; }
    bool run(gfx::Device& d, int w, int h, int cap, gfx::BufferHandle src, gfx::BufferHandle a, gfx::BufferHandle b) {
        if (!set_.ready(d) || !d.frameSerial() || w <= 0 || h <= 0 || cap < 0 || cap > 4096) return false;
        const uint64_t n = uint64_t(w) * uint64_t(h);
        if (n > spatial::kMaxGpuQueryEntries || !spatial::gpuBuffersDistinct({src, a, b})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, src, n * 4) || !bufferFits(d, a, n * 4) || !bufferFits(d, b, n * 4)) return false;
        GpuGenDistanceParams p;
        p.info = {uint32_t(w), uint32_t(h), uint32_t(cap), 0};
        if (!set_.encode(d, 0, {src, a}, &p, sizeof p, uint32_t(n))) return false;
        for (int pass = 0; pass < cap; ++pass)
            if (!set_.encode(d, 1, {pass % 2 ? b : a, pass % 2 ? a : b}, &p, sizeof p, uint32_t(n))) return false;
        return true;
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::gen
