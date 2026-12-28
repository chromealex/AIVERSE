// GPU twin of the terrain brushes in TerrainBrush.h (Vulkan / GLES 3.1 / Metal, one kernel body each).
//  - sculpt: one dab over its sample rect (raise, lower, set, flatten, noise, smooth, erode, stamp). The grid lives in
//    two int buffers (one int per int16 sample): the dab reads `grid` and writes `scratch` over the rect, then the
//    rect is copied back, so `grid` always holds the current heights and smooth / erode read the pre-dab snapshot
//    exactly like the CPU. Flatten's weighted mean runs in one invocation in the CPU's row-major order.
//  - splat: material paint in place on RGBA8 samples packed in one uint each (samples are independent).
// Check: Tolerance (authoring data, not simulation state; float mode): per sample at most one height step
// (1/16 world unit) and one splat step (1/255) from the CPU reference; the differences come from sqrt vs hypot and
// GPU division / fused multiply-add. Fixture: tests/render/compute_gpu_terrain_brush_fixture.h. Switch CPU<->GPU
// only between strokes (a new stroke is the safe point), never inside one.
#pragma once
#include "TerrainBrush.h"
#include "engine/compute/shaders/generated/terrain_brush.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <cstring>

namespace nemi::world::terrain_brush {

struct alignas(16) GpuTerrainBrushParams {
    std::array<uint32_t, 4> info{};   // op | layer, sw, sh, seed
    std::array<int32_t, 4> rect{};    // i0, j0, i1, j1 (inclusive)
    std::array<float, 4> a{};         // cx, cz, rs (samples), strength
    std::array<float, 4> b{};         // hardness, noise scale s1, cos(angle), sin(angle)
    std::array<uint32_t, 4> c{};      // stamp w, stamp h, has stamp, k
    std::array<float, 4> e{};         // 1/k, radius, 0, 0
};

// Buffer layouts: heights as one int per sample (sign-extended int16); splat as one uint per sample (RGBA8, layer 0
// in the low byte); stamp as floats; target: one float.
inline std::vector<int32_t> gpuPackHeights(const int16_t* s, size_t n) { return std::vector<int32_t>(s, s + n); }
inline std::vector<uint32_t> gpuPackSplat(const uint8_t* rgba, size_t samples) {
    std::vector<uint32_t> out(samples);
    std::memcpy(out.data(), rgba, samples * 4);   // little-endian byte order = layer 0 in the low byte on every target
    return out;
}

class GpuTerrainBrush {
    spatial::GpuKernelSet set_;
    enum K { Target, Sculpt, Copy, Splat };
    static bool rectThreads(const Rect& r, uint32_t& threads) {
        if (r.empty()) return false;
        const uint64_t n = uint64_t(r.i1 - r.i0 + 1) * uint64_t(r.j1 - r.j0 + 1);
        if (!n || n > spatial::kMaxGpuQueryEntries) return false;
        threads = uint32_t(n);
        return true;
    }
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::terrain_brush::measure(), compute::terrain_brush::sculpt(), compute::terrain_brush::keep(),
             compute::terrain_brush::paint()}, "GPU terrain brush");
    }
    // One sculpt dab (applyDab twin). grid / scratch: sw*sh ints; stamp: stampW*stampH floats (any buffer of >= 16
    // bytes when the dab has no stamp); target: >= 1 float. False = nothing encoded (use the CPU reference).
    bool dab(gfx::Device& d, gfx::BufferHandle grid, gfx::BufferHandle scratch, gfx::BufferHandle stamp, gfx::BufferHandle target,
             int sw, int sh, int k, const Dab& dab, int stampW = 0, int stampH = 0) {
        if (!set_.ready(d) || !d.frameSerial() || sw <= 0 || sh <= 0 || k <= 0 || !spatial::gpuBuffersDistinct({grid, scratch, stamp, target}))
            return false;
        const HeightGrid shape{nullptr, sw, sh, k};
        const Rect r = dabRect(shape, dab.x, dab.z, dab.radius);
        uint32_t threads = 0;
        if (!rectThreads(r, threads)) return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t samples = size_t(sw) * size_t(sh);
        const bool hasStamp = dab.op == Op::Stamp && stampW >= 2 && stampH >= 2;
        if (!bufferFits(d, grid, samples * 4) || !bufferFits(d, scratch, samples * 4) || !bufferFits(d, target, 4) ||
            (hasStamp && !bufferFits(d, stamp, size_t(stampW) * size_t(stampH) * 4)))
            return false;
        GpuTerrainBrushParams p;
        p.info = {uint32_t(dab.op), uint32_t(sw), uint32_t(sh), dab.seed};
        p.rect = {r.i0, r.j0, r.i1, r.j1};
        p.a = {dab.x * float(k), dab.z * float(k), std::max(dab.radius, 0.25f) * float(k), dab.strength};
        p.b = {dab.hardness, 3.0f / std::max(dab.radius, 0.5f), std::cos(dab.angle), std::sin(dab.angle)};
        p.c = {uint32_t(std::max(stampW, 0)), uint32_t(std::max(stampH, 0)), hasStamp ? 1u : 0u, uint32_t(k)};
        p.e = {1.0f / float(k), dab.radius, 0, 0};
        if (dab.op == Op::Flatten && !set_.encode(d, Target, {grid, target}, &p, sizeof p, 1)) return false;
        return set_.encode(d, Sculpt, {grid, scratch, stamp, target}, &p, sizeof p, threads) &&
               set_.encode(d, Copy, {scratch, grid}, &p, sizeof p, threads);
    }
    // Material paint (paintSplat twin) in place on sw*sh packed RGBA8 samples.
    bool paint(gfx::Device& d, gfx::BufferHandle splat, int sw, int sh, int k, float x, float z, float radius, int layer, float strength,
               float hardness) {
        if (!set_.ready(d) || !d.frameSerial() || sw <= 0 || sh <= 0 || k <= 0) return false;
        const Rect r = splatRect(sw, sh, k, x, z, radius);
        uint32_t threads = 0;
        if (!rectThreads(r, threads)) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, splat, size_t(sw) * size_t(sh) * 4)) return false;
        GpuTerrainBrushParams p;
        p.info = {uint32_t(std::clamp(layer, 0, 3)), uint32_t(sw), uint32_t(sh), 0};
        p.rect = {r.i0, r.j0, r.i1, r.j1};
        p.a = {x * float(k), z * float(k), std::max(radius, 0.25f) * float(k), strength};
        p.b = {hardness, 0, 0, 0};
        p.c = {0, 0, 0, uint32_t(k)};
        p.e = {1.0f / float(k), radius, 0, 0};
        return set_.encode(d, Splat, {splat}, &p, sizeof p, threads);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::world::terrain_brush
