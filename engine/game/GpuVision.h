// GPU twin of the flat-map vision pass (Vulkan, GLES 3.1, Metal from one body), bit-identical to the reference:
// for every viewer the cells of its sight box are tested exactly like visionFlatViewerCells (VisionLos.h), the code
// visionFlatRef / visionFlatFast use: sight ellipse dx^2 + e2 dy^2 <= r^2, then the integer line-of-sight march
// (sample cells rounded half away from zero with C++ truncating division, products in int64 on (lo, hi) pairs) or
// the cliff-level rule. One thread per box cell; the result is one flag per box cell in the reference's visiting
// order, so a caller that replays the flags viewer by viewer reproduces the same visible-cell lists.
// Limits: r <= 4096, map side <= 32768, |height| < 2^40 (1/64 units).
#pragma once
#include "VisionLos.h"
#include "engine/compute/shaders/generated/flat_vision.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <optional>
#include <vector>

namespace nemi::game {

struct alignas(16) GpuVisionParams {
    std::array<uint32_t, 4> info{};   // box cells in total, viewers, W, H
    std::array<int32_t, 4> cfg{};     // e2, targetUp lo, targetUp hi
};

// Per cell 5 uints: occ (int64), base (int64), level (int8 sign-extended).
inline std::vector<uint32_t> gpuVisionPackCells(const std::vector<int64_t>& occ, const std::vector<int64_t>& base,
                                                const std::vector<int8_t>& level) {
    std::vector<uint32_t> out(occ.size() * 5);
    for (size_t i = 0; i < occ.size(); ++i) {
        const uint64_t o = uint64_t(occ[i]), b = uint64_t(base[i]);
        out[i * 5] = uint32_t(o); out[i * 5 + 1] = uint32_t(o >> 32);
        out[i * 5 + 2] = uint32_t(b); out[i * 5 + 3] = uint32_t(b >> 32);
        out[i * 5 + 4] = uint32_t(int32_t(level[i]));
    }
    return out;
}

// Per viewer 8 ints: cx, cy, r, first box cell, eye lo, eye hi, mode, 0. Returns the box cell total.
inline std::optional<uint32_t> gpuVisionPackViewers(const std::vector<VisionFlatViewer>& viewers, std::vector<int32_t>& out) {
    out.assign(viewers.size() * 8, 0);
    uint64_t first = 0;
    for (size_t v = 0; v < viewers.size(); ++v) {
        const auto& w = viewers[v];
        if (w.r > 4096 || w.mode > 1) return std::nullopt;
        const uint64_t eye = uint64_t(w.eye);
        int32_t* o = out.data() + v * 8;
        o[0] = w.cx; o[1] = w.cy; o[2] = w.r; o[3] = int32_t(first);
        o[4] = int32_t(uint32_t(eye)); o[5] = int32_t(uint32_t(eye >> 32)); o[6] = int32_t(w.mode);
        if (w.r >= 0) first += uint64_t(2 * w.r + 1) * uint64_t(2 * w.r + 1);
        if (first > spatial::kMaxGpuQueryEntries) return std::nullopt;
    }
    return uint32_t(first);
}

inline std::optional<GpuVisionParams> gpuVisionParams(uint32_t total, uint32_t viewers, int W, int H, int e2, int64_t targetUp) {
    if (!total || !viewers || W <= 0 || H <= 0 || W > 32768 || H > 32768 || e2 < 0) return std::nullopt;
    GpuVisionParams p;
    p.info = {total, viewers, uint32_t(W), uint32_t(H)};
    const uint64_t t = uint64_t(targetUp);
    p.cfg = {e2, int32_t(uint32_t(t)), int32_t(uint32_t(t >> 32)), 0};
    return p;
}

// cells: gpuVisionPackCells (W*H*5 uints); viewers: gpuVisionPackViewers; flags: one uint per box cell.
class GpuVisionFlat {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::flat_vision::see()}, "GPU flat vision");
    }
    bool dispatch(gfx::Device& d, gfx::BufferHandle cells, gfx::BufferHandle viewers, gfx::BufferHandle flags,
                  const GpuVisionParams& p) {
        const uint32_t n = p.info[0];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || !p.info[1] ||
            !spatial::gpuBuffersDistinct({cells, viewers, flags})) return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t cellCount = size_t(p.info[2]) * size_t(p.info[3]);
        if (!bufferFits(d, cells, cellCount * 20) || !bufferFits(d, viewers, size_t(p.info[1]) * 32) ||
            !bufferFits(d, flags, size_t(n) * 4)) return false;
        return set_.encode(d, 0, {cells, viewers, flags}, &p, sizeof p, n);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::game
