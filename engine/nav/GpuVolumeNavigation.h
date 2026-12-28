#pragma once
#include "engine/compute/shaders/generated/volume_paths.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "VolumeNavigation.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of VolumeNavigation.h, bit-identical, one thread per query:
//  - Search: findVolumePath, an A* over 26 neighbours (keys (f, g, cell), no corner cutting, link edges after the 26
//            steps with the LinkHeuristic bound over the octile-3D metric, nearest expanded cell for partial paths).
//            Results: (found, expanded, cell count, status: 2 heap overflow, 4 path overflow); the raw cell path with
//            kGpuVolumeViaLink on cells entered through a link. Smoothing is volumeLineClear on those cells.
//  - Line:   volumeLineClear in Q47.16 (quarter-cell samples, Fixed::fromRatio by 64-bit long division).
// Volume buffer (uint): blocked flag per cell, then GridLinks::gpuSection at word N.
inline constexpr uint32_t kGpuVolumeViaLink = 0x80000000u;

struct alignas(16) GpuVolumeParams {
    std::array<uint32_t, 4> dims{};    // nx, ny, nz, link section offset (N)
    std::array<uint32_t, 4> info{};    // queries, links (0 = none), scratch stride, heap capacity
    std::array<uint32_t, 4> geo{};     // origin x lo, hi, y lo, hi
    std::array<uint32_t, 4> geo2{};    // origin z lo, hi, cell lo, hi
    std::array<uint32_t, 4> extra{};   // path capacity, 0, 0, 0
};
inline uint32_t gpuVolumeScratchStride(uint32_t cells, uint32_t edges) { return 2 * cells + 2 * edges; }

// Volume words: blocked flags, then the link section (if any).
inline std::vector<uint32_t> gpuVolumeWords(const VolumeGrid& g, const GridLinks* links) {
    std::vector<uint32_t> w(g.blocked.begin(), g.blocked.end());
    if (links && !links->empty()) { const auto s = links->gpuSection(); w.insert(w.end(), s.begin(), s.end()); }
    else w.push_back(0);
    return w;
}
inline GpuVolumeParams gpuVolumeParams(const VolumeGrid& g, uint32_t queries, uint32_t links, uint32_t stride, uint32_t heapCap, uint32_t pathCap) {
    GpuVolumeParams p;
    const uint32_t N = uint32_t(g.blocked.size());
    auto w = [](Real f) { const uint64_t r = uint64_t(q16(f)); return std::array<uint32_t, 2>{uint32_t(r), uint32_t(r >> 32)}; };
    const auto ox = w(g.origin.x), oy = w(g.origin.y), oz = w(g.origin.z), c = w(g.cell);
    p.dims = {uint32_t(g.nx), uint32_t(g.ny), uint32_t(g.nz), N};
    p.info = {queries, links, stride, heapCap};
    p.geo = {ox[0], ox[1], oy[0], oy[1]};
    p.geo2 = {oz[0], oz[1], c[0], c[1]};
    p.extra = {pathCap, 0, 0, 0};
    return p;
}

class GpuVolumeNavigation {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Search, Line };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 6); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::volume_paths::search(), compute::volume_paths::line()}, "NAV GPU volume"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    bool encodeSearch(gfx::Device& d, gfx::BufferHandle vox, gfx::BufferHandle queries, gfx::BufferHandle scratch, gfx::BufferHandle heap,
                      gfx::BufferHandle results, gfx::BufferHandle path, const GpuVolumeParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({vox, queries, scratch, heap, results, path})) return false;
        return set_.encode(d, Search, {vox, queries, scratch, heap, results, path}, &p, sizeof p, p.info[0]);
    }
    bool encodeLines(gfx::Device& d, gfx::BufferHandle vox, gfx::BufferHandle segments, gfx::BufferHandle out, const GpuVolumeParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({vox, segments, out})) return false;
        return set_.encode(d, Line, {vox, segments, out}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
