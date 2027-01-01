// Graphs (engine/fledge/Graphs.h). The recorded results are those of the C++ that the package took the place of: they must
// not change with the platform.
#include "engine/fledge/Graphs.h"
#include <cstdio>
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}

static uint32_t hash = 2166136261u;
static void add(uint64_t v) {
    hash = (hash ^ uint32_t(v)) * 16777619u;
    hash = (hash ^ uint32_t(v >> 32u)) * 16777619u;
    hash ^= hash >> 15u;
}
static void add(const std::optional<std::vector<size_t>>& list) {
    add(list ? list->size() : 77777u);
    if (list)
        for (size_t v : *list) add(v == kUnreachable ? 99999u : v);
}

int main() {
    int orders = 0, invalid = 0;
    for (int round = 0; round < 1500; ++round) {
        const size_t n = 1 + next() % (round % 10 ? 12 : 150);
        const uint64_t edges = next() % (3 * n);
        const bool down = next() % 2; // no cycles
        const bool wrong = next() % 32 == 0;
        Graph g(n);
        WeightedGraph costs(n);
        for (uint64_t i = 0; i < edges; ++i) {
            size_t a = next() % n;
            size_t b = next() % n;
            if (down && a >= b) continue;
            if (wrong && i == edges / 2) b = n + next() % 2;
            const uint64_t cost = next() % 16 ? next() % 5 : (next() % 4 ? next() % 1000 : kInfiniteCost - next() % 3);
            g[a].push_back(b);
            costs[a].push_back({b, cost});
        }
        const auto ways = bfs(g, next() % 32 ? next() % n : n);
        add(ways ? std::optional(ways->distance) : std::nullopt);
        add(ways ? std::optional(ways->parent) : std::nullopt);
        const auto order = topological(g);
        add(order);
        add(weakComponents(g));
        orders += order.has_value();
        std::vector<WeightedSeed> seeds;
        for (uint64_t i = next() % 5; i > 0; --i) {
            const size_t at = next() % 64 ? next() % n : n;
            const uint64_t cost = next() % 6;
            // Ids of all 64 bits, some of them equal.
            const uint64_t id = next() % 2 ? next() % 3 : ~(next() % 3);
            seeds.push_back({at, cost, id});
        }
        const uint64_t most = next() % 2 ? kInfiniteCost - 1 - next() % 2 : 5 + next() % 40;
        const auto found = multiSourceDijkstra(costs, seeds, most);
        invalid += !found;
        if (!found) continue;
        for (size_t i = 0; i < n; ++i) {
            add(found->distance[i] == kInfiniteCost ? 99999u : found->distance[i]);
            add(found->sourceId[i]);
        }
    }
    const bool empty = !topological({})->empty() || !weakComponents({})->empty() || bfs({}, 0);
    if (hash != 0x44ec9586 || empty) {
        std::printf("graphs: 0x%08x, not as recorded\n", hash);
        return 1;
    }
    std::printf("graphs: as recorded, %d of 1500 without cycles, %d not valid\n", orders, invalid);
    return 0;
}
