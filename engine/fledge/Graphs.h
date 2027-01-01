#pragma once
// Walks and ways through graphs. The code is Fledge, package `graphs`. Vertices are numbered from 0 and `graph[u]` lists
// where the edges of u lead. Of equal ways the one through the smallest vertex wins. No result for an edge, a vertex or a
// cost that is not valid.
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace nemi::fledge {

using Graph = std::vector<std::vector<size_t>>;
inline constexpr size_t kUnreachable = std::numeric_limits<size_t>::max();

inline bool validGraph(const Graph& graph) {
    for (const auto& row : graph)
        for (size_t v : row)
            if (v >= graph.size()) return false;
    return true;
}

struct BfsResult {
    std::vector<size_t> distance, parent; // kUnreachable where there is none
};
// The ways with the fewest edges.
std::optional<BfsResult> bfs(const Graph& graph, size_t start);
// Every vertex before those its edges lead to, the smallest first; no result for a cycle.
std::optional<std::vector<size_t>> topological(const Graph& graph);
// The smallest vertex of the part that each belongs to, when edges count both ways.
std::optional<std::vector<size_t>> weakComponents(const Graph& graph);

inline constexpr uint64_t kInfiniteCost = uint64_t(std::numeric_limits<int64_t>::max());
struct WeightedEdge {
    size_t to;
    uint64_t cost; // below kInfiniteCost
};
using WeightedGraph = std::vector<std::vector<WeightedEdge>>;
struct WeightedSeed {
    size_t vertex;
    uint64_t cost, sourceId;
};
struct MultiSourcePaths {
    std::vector<uint64_t> distance, sourceId; // kInfiniteCost and 0 where there is no way
};
// The cheapest seed for each vertex, at equal cost the one with the smallest id. Ways above maxCost do not count.
std::optional<MultiSourcePaths> multiSourceDijkstra(const WeightedGraph& graph, const std::vector<WeightedSeed>& seeds,
                                                    uint64_t maxCost = kInfiniteCost - 1);

} // namespace nemi::fledge
