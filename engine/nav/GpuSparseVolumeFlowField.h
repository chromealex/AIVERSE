#pragma once
#include "engine/compute/shaders/generated/brick_field.h"
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/graph_field.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "GpuGridNavigation.h"
#include "SparseVolumeFlowField.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// GPU twin of SparseVolumeFlowField.h (NAV stage 3b), bit-identical, one shader body for Vulkan / GLES / Metal.
//  - Slots: the candidate bricks of the region (sparseFlowCandidateBricks: every allowed brick that is not entirely
//    solid, sorted). Voxel thread i = slot * 512 + local; the global voxel index has the same form on the CPU side
//    of the comparison (gpuSparseFlowIndex). Voxels of other bricks are solid, as on the CPU (region = wall).
//  - Integration field: in-place parallel Bellman-Ford. A sweep pulls value(v) = min(value(v), value(n) + step cost)
//    over the legal forward steps v -> n (26 neighbours, 10 / 14 / 17, no corner cutting) and, one thread per link
//    edge, value(from) = min(value(from), value(to) + cost). Values only decrease and are always costs of real walks,
//    so the fixed point is the shortest-distance field: equal to the CPU Dijkstra. The host encodes sweeps in short
//    batches and stops when a batch improved nothing (counter[0]). Reads within a dispatch may see older values (still
//    costs of real walks); a batch that improved nothing started after a barrier, so it proves the fixed point. Plain
//    loads like GpuGridNavigation (the earlier atomicAdd(v, 0) loads and private array lost the device on Adreno).
//  - Directions: the CPU codes (k in 0..25 in kSparseFlowSteps order, kSparseFlowLink + edge, kSparseFlowNone), the
//    same order and strict-less tie break; links from a binary search over the out-list sorted by (voxel, edge).
//  Limits: slots * 512 + link edges <= kMaxGpuQueryEntries (about 8191 bricks); values must stay below 2^31.
//
// Words buffer (gpuSparseFlowWords):
//   [0] S slots, [1] E link edges, [2] neighbour table base, [3] edge base, [4] out-list base, [5] out-list count,
//   [6..7] 0, [8 + 16 s] the slot's 16-word solid mask (bounds included),
//   [nbr + 27 s + (bx+1) + 3 (by+1) + 9 (bz+1)] slot of the neighbour brick or 0xffffffff,
//   [edge + 4 e] (from voxel, to voxel, cost, edge | disabled << 31) in GridLinks edge order (voxel 0xffffffff:
//   the end is not a free voxel of a slot), [out + 4 j] the same entries with both ends resolved, sorted by
//   (from voxel, edge).
struct alignas(16) GpuSparseFlowParams {
    std::array<uint32_t, 4> info{};   // voxel threads (S * 512), link edges, goals, 0
};

// Global voxel index of v among the slots (0xffffffff when v is not in a slot or is solid there).
inline uint32_t gpuSparseFlowIndex(const SparseNavVolume& vol, const std::vector<NavVoxel>& slots, NavVoxel v) {
    const NavVoxel k = navBrickOf(v);
    const auto it = std::lower_bound(slots.begin(), slots.end(), k);
    if (it == slots.end() || *it != k || vol.solid(v)) return kSparseFlowInfinity;
    return uint32_t(it - slots.begin()) * kNavBrickVoxels + navLocalIndex(v);
}
inline std::vector<uint32_t> gpuSparseFlowWords(const SparseNavVolume& vol, const std::vector<NavVoxel>& slots, const SparseFlowLinks& links = {}) {
    const uint32_t S = uint32_t(slots.size());
    const bool lk = links.active() && links.links->nodes() == links.voxels.size();
    const uint32_t E = lk ? uint32_t(links.links->edgeCount()) : 0u;
    std::vector<uint32_t> w(8, 0);
    w[0] = S; w[1] = E;
    for (const auto& k : slots) { const auto m = sparse_flow_detail::brickMask(vol, k); w.insert(w.end(), m.begin(), m.end()); }
    w[2] = uint32_t(w.size());
    for (const auto& k : slots)
        for (int z = -1; z <= 1; ++z) for (int y = -1; y <= 1; ++y) for (int x = -1; x <= 1; ++x) {
            const NavVoxel n{k[0] + x, k[1] + y, k[2] + z};
            const auto it = std::lower_bound(slots.begin(), slots.end(), n);
            w.push_back(it != slots.end() && *it == n ? uint32_t(it - slots.begin()) : kSparseFlowInfinity);
        }
    w[3] = uint32_t(w.size());
    std::vector<std::array<uint32_t, 4>> out;
    for (uint32_t e = 0; e < E; ++e) {
        const auto& x = links.links->edge(e);
        const uint32_t f = gpuSparseFlowIndex(vol, slots, links.voxels[x.from]), t = gpuSparseFlowIndex(vol, slots, links.voxels[x.to]);
        const std::array<uint32_t, 4> entry{f, t, x.cost, e | (links.links->enabled(e) ? 0u : 0x80000000u)};
        w.insert(w.end(), entry.begin(), entry.end());
        if (f != kSparseFlowInfinity && t != kSparseFlowInfinity) out.push_back(entry);
    }
    std::sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a[0] != b[0] ? a[0] < b[0] : (a[3] & 0x7fffffffu) < (b[3] & 0x7fffffffu); });
    w[4] = uint32_t(w.size()); w[5] = uint32_t(out.size());
    for (const auto& o : out) w.insert(w.end(), o.begin(), o.end());
    return w;
}
// Goal voxel indices (goals outside the slots or solid are dropped, as the CPU seeds nothing for them).
inline std::vector<uint32_t> gpuSparseFlowGoals(const SparseNavVolume& vol, const std::vector<NavVoxel>& slots, std::span<const NavVoxel> goals) {
    std::vector<uint32_t> g;
    for (const auto& v : goals) { const uint32_t i = gpuSparseFlowIndex(vol, slots, v); if (i != kSparseFlowInfinity) g.push_back(i); }
    return g;
}
inline GpuSparseFlowParams gpuSparseFlowParams(const std::vector<uint32_t>& words, uint32_t goals) {
    GpuSparseFlowParams p;
    p.info = {words[0] * kNavBrickVoxels, words[1], goals, 0};
    return p;
}

class GpuSparseVolumeFlowField {
    GpuKernelSet set_;
    enum K : uint32_t { Clear, Seed, Sweep, Dirs, CounterReset };
    static bool valid(const GpuSparseFlowParams& p) {
        return p.info[0] && uint64_t(p.info[0]) + p.info[1] <= kMaxGpuQueryEntries;
    }
public:
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::graph_field::clear(), compute::graph_field::plant(), compute::brick_field::sweep(), compute::brick_field::directions(), compute::flat_query::reset()}, "NAV GPU sparse flow field"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // values = INF, counter = 0, goals seeded with 0 (p.info[2] goal indices; none is allowed).
    bool encodeInit(gfx::Device& d, gfx::BufferHandle goals, gfx::BufferHandle values, gfx::BufferHandle counter, const GpuSparseFlowParams& p) {
        if (!valid(p) || !gpuBuffersDistinct({goals, values, counter})) return false;
        if (!set_.encode(d, Clear, {values, counter}, &p, sizeof p, p.info[0])) return false;
        return !p.info[2] || set_.encode(d, Seed, {goals, values}, &p, sizeof p, p.info[2]);
    }
    // Resets the counter, then `sweeps` relaxation sweeps (voxels and link edges); counter[0] = improvements.
    bool encodeSweeps(gfx::Device& d, gfx::BufferHandle words, gfx::BufferHandle values, gfx::BufferHandle counter, const GpuSparseFlowParams& p,
                      uint32_t sweeps) {
        if (!valid(p) || !sweeps || !gpuBuffersDistinct({words, values, counter}) || !set_.encodeReset(d, CounterReset, counter, 4)) return false;
        for (uint32_t s = 0; s < sweeps; ++s)
            if (!set_.encode(d, Sweep, {words, values, counter}, &p, sizeof p, p.info[0] + p.info[1])) return false;
        return true;
    }
    bool encodeDirections(gfx::Device& d, gfx::BufferHandle words, gfx::BufferHandle values, gfx::BufferHandle dirs, const GpuSparseFlowParams& p) {
        return valid(p) && gpuBuffersDistinct({words, values, dirs}) && set_.encode(d, Dirs, {words, values, dirs}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
