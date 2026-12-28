#pragma once
#include "engine/compute/shaders/generated/brick_field.h"
#include "engine/compute/shaders/generated/flat_query.h"
#include "engine/compute/shaders/generated/graph_field.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "GpuGridNavigation.h"
#include "SparseNavVolume.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::nav {

inline constexpr uint32_t kSparseFlowInfinity = 0xffffffffu;
inline constexpr uint32_t kSparseFlowLink = 26, kSparseFlowNone = 0xffffffffu;

struct SparseFlowStep { int8_t dx = 0, dy = 0, dz = 0; uint8_t cost = 0; };
inline constexpr std::array<SparseFlowStep, 26> kSparseFlowSteps = [] {
    std::array<SparseFlowStep, 26> s{};
    int k = 0;
    for (int dz = -1; dz <= 1; ++dz) for (int dy = -1; dy <= 1; ++dy) for (int dx = -1; dx <= 1; ++dx) {
        if (!dx && !dy && !dz) continue;
        const int axes = (dx != 0) + (dy != 0) + (dz != 0);
        s[std::size_t(k++)] = {int8_t(dx), int8_t(dy), int8_t(dz), uint8_t(axes == 1 ? 10 : axes == 2 ? 14 : 17)};
    }
    return s;
}();

// Where a field may go. For spaceField: SpaceArea with `near` = brickRadius, or with the route and the width of the corridor.
struct SparseFlowRegion {
    bool useCorridor = false;
    std::vector<NavVoxel> corridor;   // sorted, unique brick keys (useCorridor)
    int32_t brickRadius = -1;         // >= 0: Chebyshev brick distance from a goal brick
    uint32_t maxBricks = 65536;       // stored-brick cap
    bool bounded() const { return useCorridor || brickRadius >= 0; }
};

namespace sparse_flow_detail {
inline bool brickOverlapsBounds(const SparseNavVolume& vol, NavVoxel key) {
    for (int a = 0; a < 3; ++a) {
        const int64_t b0 = int64_t(key[std::size_t(a)]) * kNavBrick, b1 = b0 + kNavBrick;
        if (b1 <= vol.lo[std::size_t(a)] || b0 >= vol.hi[std::size_t(a)]) return false;
    }
    return true;
}
inline int32_t brickChebyshev(NavVoxel a, NavVoxel b) {
    return std::max({std::abs(a[0] - b[0]), std::abs(a[1] - b[1]), std::abs(a[2] - b[2])});
}
inline bool regionAllows(const SparseNavVolume& vol, const SparseFlowRegion& r, const std::vector<NavVoxel>& goalBricks, NavVoxel key) {
    if (!brickOverlapsBounds(vol, key)) return false;
    if (r.useCorridor && !std::binary_search(r.corridor.begin(), r.corridor.end(), key)) return false;
    if (r.brickRadius >= 0) {
        bool near = false;
        for (const auto& g : goalBricks) if (brickChebyshev(g, key) <= r.brickRadius) { near = true; break; }
        if (!near) return false;
    }
    return true;
}
// Solid mask of one brick (bit set = solid), out-of-bounds voxels included.
inline std::array<uint32_t, kNavBrickMaskWords> brickMask(const SparseNavVolume& vol, NavVoxel key) {
    std::array<uint32_t, kNavBrickMaskWords> m{};
    const int64_t b = vol.findBrick(key);
    const NavBrickState s = b < 0 ? (vol.backgroundSolid ? NavBrickState::Solid : NavBrickState::Free) : vol.states[std::size_t(b)];
    if (s == NavBrickState::Solid) m.fill(0xffffffffu);
    else if (s == NavBrickState::Mixed) for (uint32_t w = 0; w < kNavBrickMaskWords; ++w) m[w] = vol.masks[vol.maskOffset[std::size_t(b)] + w];
    bool fullyInside = true;
    for (int a = 0; a < 3; ++a) {
        const int64_t b0 = int64_t(key[std::size_t(a)]) * kNavBrick;
        if (b0 < vol.lo[std::size_t(a)] || b0 + kNavBrick > vol.hi[std::size_t(a)]) fullyInside = false;
    }
    if (!fullyInside)
        for (uint32_t l = 0; l < kNavBrickVoxels; ++l) if (!vol.inside(navVoxelOf(key, l))) m[l >> 5] |= 1u << (l & 31u);
    return m;
}
inline std::vector<NavVoxel> goalBricksOf(const SparseNavVolume& vol, std::span<const NavVoxel> goals) {
    std::vector<NavVoxel> b;
    for (const auto& g : goals) if (vol.inside(g)) b.push_back(navBrickOf(g));
    std::sort(b.begin(), b.end());
    b.erase(std::unique(b.begin(), b.end()), b.end());
    return b;
}
inline int64_t floorDiv(int64_t a, int64_t b) { const int64_t q = a / b; return (a % b != 0 && ((a < 0) != (b < 0))) ? q - 1 : q; }
} // namespace sparse_flow_detail

// Corridor of bricks along a route of voxels (consecutive points joined by a brick-space line), widened by `widen`
// bricks (Chebyshev). Sorted and unique, ready for SparseFlowRegion::corridor.
inline std::vector<NavVoxel> sparseFlowCorridor(std::span<const NavVoxel> route, int32_t widen) {
    std::vector<NavVoxel> line;
    for (std::size_t i = 0; i < route.size(); ++i) {
        const NavVoxel b = navBrickOf(route[i]);
        if (i == 0) { line.push_back(b); continue; }
        const NavVoxel a = navBrickOf(route[i - 1]);
        const int64_t n = sparse_flow_detail::brickChebyshev(a, b);
        for (int64_t s = 1; s <= n; ++s) {
            NavVoxel p{};
            for (int ax = 0; ax < 3; ++ax) {
                const int64_t d = int64_t(b[std::size_t(ax)]) - a[std::size_t(ax)];
                p[std::size_t(ax)] = int32_t(a[std::size_t(ax)] + sparse_flow_detail::floorDiv(2 * d * s + n, 2 * n));
            }
            line.push_back(p);
        }
    }
    std::sort(line.begin(), line.end());
    line.erase(std::unique(line.begin(), line.end()), line.end());
    if (widen <= 0) return line;
    std::vector<NavVoxel> out;
    out.reserve(line.size() * std::size_t(2 * widen + 1) * std::size_t(2 * widen + 1));
    for (const auto& b : line)
        for (int32_t z = -widen; z <= widen; ++z) for (int32_t y = -widen; y <= widen; ++y) for (int32_t x = -widen; x <= widen; ++x)
            out.push_back({b[0] + x, b[1] + y, b[2] + z});
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
    return out;
}

// Every brick a field with this region may touch that is not entirely solid, sorted (the slots of the GPU twin).
// nullopt when the region is unbounded or holds more than region.maxBricks such bricks.
inline std::optional<std::vector<NavVoxel>> sparseFlowCandidateBricks(const SparseNavVolume& vol, std::span<const NavVoxel> goals,
                                                                     const SparseFlowRegion& region) {
    using namespace sparse_flow_detail;
    if (!region.bounded()) return std::nullopt;
    const auto gb = goalBricksOf(vol, goals);
    std::vector<NavVoxel> cand;
    auto consider = [&](NavVoxel k) {
        if (regionAllows(vol, region, gb, k) && vol.brickState(k) != NavBrickState::Solid) cand.push_back(k);
    };
    if (region.useCorridor) {
        for (const auto& k : region.corridor) consider(k);
    } else {
        const NavVoxel blo = navBrickOf(vol.lo), bhi = navBrickOf({vol.hi[0] - 1, vol.hi[1] - 1, vol.hi[2] - 1});
        for (const auto& g : gb) {
            NavVoxel a{}, b{};
            uint64_t n = 1;
            for (int ax = 0; ax < 3; ++ax) {
                a[std::size_t(ax)] = std::max(blo[std::size_t(ax)], g[std::size_t(ax)] - region.brickRadius);
                b[std::size_t(ax)] = std::min(bhi[std::size_t(ax)], g[std::size_t(ax)] + region.brickRadius);
                if (b[std::size_t(ax)] < a[std::size_t(ax)]) n = 0;
                else n *= uint64_t(b[std::size_t(ax)] - a[std::size_t(ax)] + 1);
            }
            if (n > (uint64_t(1) << 24)) return std::nullopt;
            if (!n) continue;
            for (int32_t x = a[0]; x <= b[0]; ++x) for (int32_t y = a[1]; y <= b[1]; ++y) for (int32_t z = a[2]; z <= b[2]; ++z) consider({x, y, z});
        }
        std::sort(cand.begin(), cand.end());
        cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
    }
    if (cand.size() > region.maxBricks) return std::nullopt;
    return cand;
}

// GPU twin of spaceField (engine/fledge/SpaceWays.h) (NAV stage 3b), bit-identical, one shader body for Vulkan / GLES / Metal.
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
inline std::vector<uint32_t> gpuSparseFlowWords(const SparseNavVolume& vol, const std::vector<NavVoxel>& slots, const SparseLinks& links = {}) {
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
