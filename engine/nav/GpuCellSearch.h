#pragma once
#include "engine/compute/shaders/generated/cell_search.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "engine/fledge/MapWays.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

// The searches over the cells of a map (engine/fledge/MapWays.h) on the GPU, bit for bit alike. The steps go there as
// tables (fledge::MapTable: per node where each step leads and its cost), which is all the kernels read.
//  - Search, one thread per query: best-first search over a table with keys (f, h, node), a limit of settled nodes, and
//    the node with the least guess if the goal is out of reach. Guess: none, octile 10/14 to the goal on a map of some
//    width, or a table. Seeds carry start costs (several goals of a field). It does
//      mapWay (mapCellTable, octile or a table of guesses), the costs between the doors of a tile (mapTileTable),
//      mapRoute (mapRouteTable), mapCosts (mapBackTable) and the costs of the doors of MapField (mapDoorTable).
//    Sums past UINT32_MAX - 1 are clamped there. Results per query: (found, settled, path length, status: 2 heap
//    overflow, 4 path overflow); g and parent stay in scratch at [i * stride, + nodes) and [+ nodes, + 2 nodes); the path
//    start .. goal (or .. the nearest node) when a goal is given.
//  - Descent, one thread per node: mapDown over mapCellTable and a value array; gives the place of the step in the table.

// ---- GPU side ------------------------------------------------------------------------------------------------
inline constexpr uint32_t kGpuCellNone = 0xffffffffu;
enum class GpuCellHeuristic : uint32_t { None = 0, Octile = 1, Table = 2 };

// One Search query. Graph words are found through `first` (offset of the table's first[] in the data buffer; its
// values are absolute word offsets of (to, cost) pairs). seedCount 0: one seed `start` at cost 0.
struct GpuCellQuery {
    uint32_t first = 0, nodes = 0, start = 0, goal = kGpuCellNone;
    uint32_t maxSettled = 0xffffffffu, seedCount = 0, heuristic = 0, heurArg = 0;   // Octile: grid width; Table: data offset
    uint32_t seeds = 0;   // data offset of (node, cost) pairs when seedCount > 0
};
struct alignas(16) GpuCellParams {
    std::array<uint32_t, 4> info{};   // queries / nodes, scratch stride, heap capacity, path capacity
    std::array<uint32_t, 4> extra{};  // Descent: values offset in the value buffer, 0, 0, 0
};

// Packs step tables and other words into one data buffer.
struct GpuCellData {
    std::vector<uint32_t> words;
    uint32_t add(const fledge::MapTable& t) {
        const uint32_t at = uint32_t(words.size()), steps = at + uint32_t(t.first.size());
        for (uint32_t f : t.first) words.push_back(steps + 2 * f);
        for (const auto& s : t.steps) { words.push_back(s[0]); words.push_back(s[1]); }
        return at;
    }
    uint32_t add(const std::vector<uint32_t>& w) { const uint32_t at = uint32_t(words.size()); words.insert(words.end(), w.begin(), w.end()); return at; }
    uint32_t add(const std::vector<std::array<uint32_t, 2>>& w) {
        const uint32_t at = uint32_t(words.size());
        for (const auto& x : w) { words.push_back(x[0]); words.push_back(x[1]); }
        return at;
    }
};
inline std::vector<std::array<uint32_t, 4>> gpuCellQueryWords(const std::vector<GpuCellQuery>& qs) {
    std::vector<std::array<uint32_t, 4>> w;
    for (const auto& q : qs) {
        w.push_back({q.first, q.nodes, q.start, q.goal});
        w.push_back({q.maxSettled, q.seedCount, q.heuristic, q.heurArg});
        w.push_back({q.seeds, 0, 0, 0});
    }
    return w;
}

class GpuCellSearch {
    GpuKernelSet set_;
public:
    enum Kernel : uint32_t { Search, Descent };
    static bool supported(const gfx::Device& d) { return gpuKernelSupported(d, 6); }
    bool initialize(gfx::Device& d) { return supported(d) && set_.initialize(d, {compute::cell_search::search(), compute::cell_search::descend()}, "NAV GPU cell search"); }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
    // p.info: queries, scratch stride (>= 2 x the largest query's nodes), heap capacity, path capacity.
    bool encodeSearch(gfx::Device& d, gfx::BufferHandle data, gfx::BufferHandle queries, gfx::BufferHandle scratch, gfx::BufferHandle heap,
                      gfx::BufferHandle results, gfx::BufferHandle path, const GpuCellParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({data, queries, scratch, heap, results, path})) return false;
        return set_.encode(d, Search, {data, queries, scratch, heap, results, path}, &p, sizeof p, p.info[0]);
    }
    // descent: a mapCellTable packed at data offset 0. p.info[0]: nodes; p.extra[0]: values offset.
    bool encodeDescent(gfx::Device& d, gfx::BufferHandle descent, gfx::BufferHandle values, gfx::BufferHandle out, const GpuCellParams& p) {
        if (!p.info[0] || p.info[0] > kMaxGpuQueryEntries || !gpuBuffersDistinct({descent, values, out})) return false;
        return set_.encode(d, Descent, {descent, values, out}, &p, sizeof p, p.info[0]);
    }
};

} // namespace nemi::nav
