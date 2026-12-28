#pragma once
#include "engine/compute/shaders/generated/sparse_paths.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "SparseVolumeAnyAngle.h"
#include <array>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twins of SparseVolumeAnyAngle.h, bit-identical, from one shader body (Vulkan, GLES 3.1, Metal):
//  - Line:   sparseLineWalk, one thread per segment. Segments: 2 uvec4 per query, (a.xyz, skip bricks 0 / 1) and
//            (b.xyz, 0) as int bits. Out: uvec4 (clear, crossings, plain steps, brick jumps) per segment.
//  - Search: sparseAnyAngleSearch (Theta* or Lazy Theta*, info.y), one thread per query. Queries: 2 uvec4,
//            (start.xyz, max expansions) and (goal.xyz, 0). Results: uvec4 (status, expanded, vertex count, cost);
//            path: 2 uint per vertex (key low, key high | kGpuSparseViaLink when entered over a link), keys as
//            sparseVoxelKey. Status: 1 reached, 2 heap overflow, 4 path overflow, 8 node table full,
//            16 partial (path to the nearest expanded voxel), 32 start or goal solid. A result with 2 / 4 / 8 is
//            not a valid comparison; size the buffers with the helpers below. Resumable: with step.x pops per
//            dispatch a search that is not finished writes status 64 (pending) and keeps its state in scratch; the
//            host dispatches again with step.y = 0 until no result is pending (short submissions on mobile GPUs,
//            where one long search lost the device on Adreno). Results are identical for any budget.
// Every value is an integer: the line walk compares crossings with 32 x 32 -> 64-bit products (mul32 of
// number.fdg) and divides 64 / 32 bits for the brick jumps; euclid is the whole root of 100 * d^2 in 64 bits. The
// heap orders (f, h, key high, key low) like the CPU tuple (f, h, key), a strict total order, so the pop sequence
// and every label are identical. Labels live in a per-thread open-addressing table (4 words per voxel: key low, key
// high, g, parent slot | closed << 30 | via link << 31); its layout never changes a result, only its capacity can
// overflow. Links: the link block (gpuSparseAnyWords) follows the volume words; the LinkHeuristic weights live in
// scratch after the table.
// Volume buffer (uint): SparseNavVolume::gpuWords(), then (with links) the link block at extra.y:
//   [0] K endpoints, K x (key low, key high, endpoint) sorted by key, K x (key low, key high) by endpoint,
//   then GridLinks::gpuSection() over endpoint indices.
inline constexpr uint32_t kGpuSparseViaLink = 0x80000000u;
inline constexpr uint32_t kGpuSparseReached = 1, kGpuSparseHeapOverflow = 2, kGpuSparsePathOverflow = 4, kGpuSparseTableFull = 8,
                          kGpuSparsePartial = 16, kGpuSparseInvalid = 32, kGpuSparsePending = 64;

struct alignas(16) GpuSparseAnyParams {
    std::array<uint32_t, 4> info{};    // queries (or segments), mode (0 Theta*, 1 Lazy Theta*), table capacity, heap capacity
    std::array<uint32_t, 4> extra{};   // path capacity (vertices), link block offset, links (0 = none), scratch stride
    std::array<uint32_t, 4> step{};    // search: heap pops per dispatch (0 = run to the end), 1 = first dispatch / 0 = resume
};
// table, link weights, then 16 words of resumable search state
inline uint32_t gpuSparseAnyScratchStride(uint32_t tableCapacity, uint32_t edges) { return 4 * tableCapacity + 2 * edges + 16; }

// Volume words (SparseNavVolume::gpuWords) plus the link block; linkOffset receives the block offset (extra.y).
inline std::vector<uint32_t> gpuSparseAnyWords(const SparseNavVolume& v, const SparseVolumeLinks* links, uint32_t* linkOffset = nullptr) {
    if (!sparseAnyAngleBoundsOk(v)) throw std::invalid_argument("NAV: sparse any-angle volume too large");
    std::vector<uint32_t> w = v.gpuWords();
    if (linkOffset) *linkOffset = uint32_t(w.size());
    if (links && !links->empty()) {
        const uint32_t K = uint32_t(links->endpoints.size());
        w.push_back(K);
        for (const auto& [k, id] : links->byKey) { w.push_back(uint32_t(k)); w.push_back(uint32_t(k >> 32)); w.push_back(id); }
        for (const auto& e : links->endpoints) { const uint64_t k = sparseVoxelKey(v, e); w.push_back(uint32_t(k)); w.push_back(uint32_t(k >> 32)); }
        const auto s = links->links.gpuSection();
        w.insert(w.end(), s.begin(), s.end());
    } else w.push_back(0);
    return w;
}
inline GpuSparseAnyParams gpuSparseAnyParams(uint32_t queries, SparseAnyAngleMode mode, uint32_t tableCapacity, uint32_t heapCapacity, uint32_t pathCapacity,
                                             uint32_t linkOffset, const SparseVolumeLinks* links) {
    const bool L = links && !links->empty();
    GpuSparseAnyParams p;
    p.info = {queries, uint32_t(mode), tableCapacity, heapCapacity};
    p.extra = {pathCapacity, linkOffset, L ? 1u : 0u, gpuSparseAnyScratchStride(tableCapacity, L ? uint32_t(links->links.edgeCount()) : 0u)};
    p.step = {0, 1, 0, 0};
    return p;
}

class GpuSparseVolumeAnyAngle {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Search, Line };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 6); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::sparse_paths::search(), compute::sparse_paths::line()}, "NAV GPU sparse any-angle"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    bool encodeSearch(gfx::Device& d, gfx::BufferHandle vox, gfx::BufferHandle queries, gfx::BufferHandle scratch, gfx::BufferHandle heap,
                      gfx::BufferHandle results, gfx::BufferHandle path, const GpuSparseAnyParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !p.info[2] || p.info[2] > 0x3fffffffu || p.extra[3] < 4 * p.info[2] + 16 ||
            !gpuBuffersDistinct({vox, queries, scratch, heap, results, path}))
            return false;
        return set_.encode(d, Search, {vox, queries, scratch, heap, results, path}, &p, sizeof p, p.info[0]);
    }
    bool encodeLines(gfx::Device& d, gfx::BufferHandle vox, gfx::BufferHandle segments, gfx::BufferHandle out, const GpuSparseAnyParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({vox, segments, out})) return false;
        return set_.encode(d, Line, {vox, segments, out}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
