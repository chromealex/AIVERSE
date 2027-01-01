#include "Graphs.h"
#include "Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {

struct Flat {
    std::vector<int32_t> starts, to;
};

// False for what Fledge cannot take: vertices are int there.
template <class Rows, class To> bool flatten(const Rows& graph, Flat& out, To&& to) {
    if (graph.size() >= kMost) return false;
    size_t edges = 0;
    for (const auto& row : graph) edges += row.size();
    if (edges > kMost) return false;
    out.starts.reserve(graph.size() + 1);
    out.to.reserve(edges);
    out.starts.push_back(0);
    for (const auto& row : graph) {
        for (const auto& edge : row) {
            if (to(edge) >= graph.size()) return false;
            out.to.push_back(int32_t(to(edge)));
        }
        out.starts.push_back(int32_t(out.to.size()));
    }
    return true;
}

bool flatten(const Graph& graph, Flat& out) {
    return flatten(graph, out, [](size_t v) { return v; });
}

size_t vertex(int32_t v) { return v < 0 ? kUnreachable : size_t(v); }

std::optional<std::vector<size_t>> vertices(const fl_arr_int& list) {
    if (list.len > 0 && list.ptr[0] < 0) return {};
    return std::vector<size_t>(list.ptr, list.ptr + list.len);
}

} // namespace

std::optional<BfsResult> bfs(const Graph& graph, size_t start) {
    Flat g;
    if (start >= graph.size() || !flatten(graph, g)) return {};
    const ThreadMemory memory;
    const auto found = nemi_fdg_graph_bfs(items(std::span(g.starts)), items(std::span(g.to)), int32_t(start));
    const size_t n = graph.size();
    BfsResult out{std::vector<size_t>(n), std::vector<size_t>(n)};
    for (size_t i = 0; i < n; ++i) {
        out.distance[i] = vertex(found.ptr[i]);
        out.parent[i] = vertex(found.ptr[n + i]);
    }
    return out;
}

std::optional<std::vector<size_t>> topological(const Graph& graph) {
    Flat g;
    if (!flatten(graph, g)) return {};
    const ThreadMemory memory;
    return vertices(nemi_fdg_graph_order(items(std::span(g.starts)), items(std::span(g.to))));
}

std::optional<std::vector<size_t>> weakComponents(const Graph& graph) {
    Flat g;
    if (!flatten(graph, g)) return {};
    const ThreadMemory memory;
    return vertices(nemi_fdg_graph_parts(items(std::span(g.starts)), items(std::span(g.to))));
}

std::optional<MultiSourcePaths> multiSourceDijkstra(const WeightedGraph& graph, const std::vector<WeightedSeed>& seeds,
                                                    uint64_t maxCost) {
    Flat g;
    if (maxCost >= kInfiniteCost || seeds.size() > kMost / 3 || !flatten(graph, g, [](const WeightedEdge& e) { return e.to; }))
        return {};
    std::vector<int64_t> costs;
    costs.reserve(g.to.size());
    for (const auto& row : graph)
        for (const auto& e : row) costs.push_back(int64_t(e.cost)); // below 0 when it is above kInfiniteCost
    // The ids are those of the caller and may use all 64 bits; their places in order do as well.
    std::vector<uint64_t> ids;
    for (const auto& s : seeds) ids.push_back(s.sourceId);
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
    std::vector<int64_t> sources;
    for (const auto& s : seeds) {
        if (s.vertex >= graph.size() || s.cost > maxCost) return {};
        const auto place = std::lower_bound(ids.begin(), ids.end(), s.sourceId) - ids.begin();
        sources.insert(sources.end(), {int64_t(s.vertex), int64_t(s.cost), int64_t(place)});
    }
    const ThreadMemory memory;
    const auto found = nemi_fdg_graph_nearest(items(std::span(g.starts)), items(std::span(g.to)), items(std::span(costs)),
                                              items(std::span(sources)), int64_t(maxCost));
    const size_t n = graph.size();
    if (found.len != int64_t(2 * n)) return {};
    MultiSourcePaths out{std::vector<uint64_t>(n), std::vector<uint64_t>(n)};
    for (size_t i = 0; i < n; ++i) {
        out.distance[i] = uint64_t(found.ptr[i]);
        if (found.ptr[n + i] >= 0) out.sourceId[i] = ids[size_t(found.ptr[n + i])];
    }
    return out;
}

} // namespace nemi::fledge
