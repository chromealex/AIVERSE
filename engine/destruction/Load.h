// SHATTER D3: area damage and load paths (engine/fledge/bearing.fdg), CPU reference of two GPU twins
// (engine/destruction/GpuDestructionLoad.h).
//
// Both kernels are pure 32-bit integer arithmetic over quantized inputs, so the GPU result is bit-identical to this
// reference in either numeric mode (the twin check is BitExact). Quantization from Real happens once on the CPU.
//
// Area damage. Chunk boxes and request centres are quantized to Q8 (1/256 m) inside +-2^30 (+-4194 km), the radius to
// 1..32768 (128 m). Per (chunk, request): e = distance from the centre to the box per axis, d2 = sum e^2 (< 2^32);
// a chunk is hit when d2 < R^2 with weight w = 65535 * (R^2 - d2) / R^2 (computed on R^2 >> k to stay in 32 bits);
// raw = amount * w / 65536 (split into 16-bit halves), hit = raw - armor (never below 0). Hits of all requests add
// up with saturation at 2^32 - 1.
//
// Load paths. Active chunks and their valid bonds form a graph. Breadth-first layers from the anchors give each
// supported chunk a level and a parent: the lowest-index neighbour one layer closer to an anchor. Load starts as the
// chunk's mass and flows to the parent, deepest layer first (integer sums, order independent). The load of a chunk
// is the weight that its parent bond carries; unsupported chunks keep level/parent 0xffffffff and their own mass.
// Masses are capped at 2^19 and chunks at 4096, so loads stay below 2^31.
//
// Shared load (Settings::sharedLoad, loadPathsReference(g, true)): levels and parents as above, but a chunk's load
// is split over all its supports (its neighbours one layer closer to an anchor): each takes load / k and the lowest
// support also the remainder. A slab on four columns puts a quarter on each, a column carries what stands on it.
// Gravity: when the graph has heights (the quantized bottom of each chunk, biased to unsigned), a neighbour j can
// support i only when height[j] <= height[i]: a slab rests on the column under it and never hangs from the column
// above it (columns carry no tension), a wall panel leans on a column of the same storey.
//
// Bending (Settings::bendingLoad, bendingStress): equal shares only balance when the supports sit around the point
// the load acts at. With boxes in the graph (Q8) every chunk's load acts at its load centre: its own mass at its
// box centre, the share of each chunk resting on it at the middle of their contact patch (plan x, z). While that
// centre lies over the supports (inside the hull of their contact patches) statics finds forces without bending.
// Outside it, the moment M = load * d (d: distance from the centre to that hull) is carried by the support joints as
// bending over the chunk's height h, so each support bond carries share + M / (k * h). A slab that lost the column under one corner while the column of the
// storey above still stands on that corner is held only at the far side: its joints see the moment and tear, the
// bay over the lost column comes down and the bays around it keep standing.
#pragma once
#include "engine/fledge/Rubble.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::destruction {

inline constexpr std::uint32_t kNone = 0xffffffffu;
inline constexpr std::int32_t kMaxQuantized = 1 << 30;
inline constexpr std::uint32_t kMaxAreaRadius = 32768;  // Q8, 128 m
inline constexpr std::uint32_t kMaxAreaAmount = 1u << 30;
inline constexpr std::uint32_t kMaxChunkMass = 1u << 19;
inline constexpr std::uint32_t kMaxLoadChunks = 4096;
inline constexpr std::uint32_t kMaxAreaRequests = 64;
inline constexpr std::uint32_t kLoadRounds = 64;  // sever-and-solve rounds per tick (Destruction.h loadStage)

struct alignas(16) AreaChunk {
    std::array<std::int32_t, 4> lo{};  // x, y, z (Q8), armor (w, as int32 bits of a uint32)
    std::array<std::int32_t, 4> hi{};  // x, y, z (Q8), active flag (1) in w
};
static_assert(sizeof(AreaChunk) == 32);
struct alignas(16) AreaRequest {
    std::array<std::int32_t, 4> centre{};  // x, y, z (Q8), radius (Q8) in w
    std::array<std::uint32_t, 4> amount{}; // amount in x
};
static_assert(sizeof(AreaRequest) == 32);

inline std::vector<std::uint32_t> areaDamageReference(const std::vector<AreaChunk>& chunks,
                                                      const std::vector<AreaRequest>& requests) {
    return fledge::blastHits({reinterpret_cast<const std::int32_t*>(chunks.data()), chunks.size() * 8},
                             {reinterpret_cast<const std::int32_t*>(requests.data()), requests.size() * 8});
}
// One request on one chunk. Inputs must be validated (|coordinates| <= 2^30, radius 1..32768, amount <= 2^30).
inline std::uint32_t areaHit(const AreaChunk& c, const AreaRequest& r) { return areaDamageReference({c}, {r})[0]; }

// Compressed adjacency: neighbours of chunk i are adjacency[offsets[i] .. offsets[i+1]), ascending, no duplicates;
// who touches whom is mutual.
struct LoadGraph {
    std::vector<std::uint32_t> mass;     // per chunk, 0..2^19
    std::vector<std::uint32_t> anchor;   // per chunk, 1 = anchored
    std::vector<std::uint32_t> offsets;  // n + 1
    std::vector<std::uint32_t> adjacency;
    std::vector<std::uint32_t> height;   // optional, per chunk: supports only from below (see the header)
    std::vector<std::array<std::int32_t, 6>> box;  // optional, per chunk: lo x y z, hi x y z (Q8), for bending
    std::uint32_t size() const { return static_cast<std::uint32_t>(mass.size()); }
};
struct LoadResult {
    std::vector<std::uint32_t> level, parent, load;
    std::uint32_t depth = 0;  // number of layers below the anchors
};

inline fledge::BearingGraph bearingGraph(const LoadGraph& g) {
    static_assert(sizeof(std::array<std::int32_t, 6>) == 24);
    return {g.mass, g.anchor, g.offsets, g.adjacency, g.height, {reinterpret_cast<const std::int32_t*>(g.box.data()), g.box.size() * 6}};
}
// Boxes of at most 256 m, sorted mutual neighbours within the graph, lists of the right lengths.
inline bool validLoadGraph(const LoadGraph& g) { return fledge::soundBearing(bearingGraph(g)); }
// Levels, parents and loads (see the header).
inline LoadResult loadPathsReference(const LoadGraph& g, bool shared = false) {
    LoadResult r;
    r.level.resize(g.size());
    r.parent.resize(g.size());
    r.load.resize(g.size());
    fledge::bearingLoads(bearingGraph(g), shared, r.level, r.parent, r.load);
    for (const std::uint32_t level : r.level)
        if (level != kNone && level > r.depth) r.depth = level;
    return r;
}
// What each neighbour carries, one entry for each of `adjacency`: `load` of chunk i that adjacency[e] takes when all supports share it
// (the lowest one also takes the remainder), 0 and no `carries` when it is no support of i.
struct LoadShares {
    std::vector<std::uint32_t> load;
    std::vector<std::uint8_t> carries;
};
inline LoadShares loadShares(const LoadGraph& g, const LoadResult& r) {
    LoadShares s;
    s.carries.resize(g.adjacency.size());
    s.load = fledge::bearingShares(bearingGraph(g), {r.level, r.parent, r.load}, s.carries);
    return s;
}
// The place of chunk j among the neighbours of chunk i, or the end of `adjacency`.
inline std::size_t neighbourOf(const LoadGraph& g, std::uint32_t i, std::uint32_t j) {
    const auto end = g.adjacency.begin() + g.offsets[i + 1], at = std::lower_bound(g.adjacency.begin() + g.offsets[i], end, j);
    return at != end && *at == j ? std::size_t(at - g.adjacency.begin()) : g.adjacency.size();
}
inline bool supports(const LoadGraph& g, const LoadShares& s, std::uint32_t j, std::uint32_t i) {
    const std::size_t at = neighbourOf(g, i, j);
    return at < s.carries.size() && s.carries[at];
}
// Share of chunk i's load that support j carries; 0 when j is not one of its supports.
inline std::uint32_t loadShare(const LoadGraph& g, const LoadShares& s, std::uint32_t i, std::uint32_t j) {
    const std::size_t at = neighbourOf(g, i, j);
    return at < s.load.size() ? s.load[at] : 0;
}
// Bending stress per support bond of every chunk (see the header), 0 without boxes, for unsupported or anchored
// chunks and when the load centre lies over the supports. Saturates at 2^31 - 1.
inline std::vector<std::uint32_t> bendingStress(const LoadGraph& g, const LoadResult& r) {
    return fledge::bearingBending(bearingGraph(g), {r.level, r.parent, r.load});
}

}  // namespace nemi::destruction
