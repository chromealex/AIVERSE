// Searches over cell grids whose step rules belong to the caller (NAV): the engine's map grid (flat maps and
// cube-sphere planets: cliff levels, ramps, clearance, soft cells, face seams) runs its paths through these.
// Moved from engine/game (MapGrid::astarCells / astarSphere / clusterCostsMasked); results are bit-identical
// (golden test nav_path_search_migration_golden).
//  - cellAStar: A* with caller steps and heuristic, ties (f, h, cell), stamped scratch reused across searches; on a
//    budget hit or no path it returns the cell with the lowest heuristic seen (closest reachable).
//  - cellClusterMask / cellMaskDijkstra: Dijkstra inside a rectangle of cells over a per-cell 8-neighbour move mask
//    (HPA* intra-cluster costs), 10 straight / 14 diagonal.
#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>
#include "engine/nav/BestFirstSearch.h"

namespace aiverse::nav {

inline constexpr int kCellDx[8] = {1, -1, 0, 0, 1, 1, -1, -1};
inline constexpr int kCellDy[8] = {0, 0, 1, -1, 1, -1, 1, -1};

// Stamped search state for repeated searches over the same cell count (no clears between searches).
struct CellSearchScratch {
    std::vector<uint32_t> g, stamp;
    std::vector<int32_t> parent;
    uint32_t search = 0;
    void begin(size_t cells) {
        if (g.size() != cells) { g.assign(cells, 0); stamp.assign(cells, 0); parent.assign(cells, -1); }
        ++search;
    }
};

// heur(cell) -> uint32; steps(cell, relax) calls relax(neighbour, step cost) in the caller's fixed order.
// Appends start .. goal (or .. the closest cell) to `cells`; true when the goal was reached.
template <class Heur, class Steps>
bool cellAStar(CellSearchScratch& s, size_t cellCount, int start, int goal, int maxNodes, Heur&& heur, Steps&& steps, std::vector<int>& cells) {
    bool found = false;
    s.begin(cellCount);
    struct Node { uint32_t f, hh; int32_t idx; };
    auto cmp = [](const Node& a, const Node& b) {  // min-heap on (f, h, idx): fully deterministic
        if (a.f != b.f) return a.f > b.f;
        if (a.hh != b.hh) return a.hh > b.hh;
        return a.idx > b.idx;
    };
    SearchFrontier<Node, decltype(cmp)> open(cmp);
    const uint32_t hs = uint32_t(heur(start));
    s.stamp[size_t(start)] = s.search; s.g[size_t(start)] = 0; s.parent[size_t(start)] = -1;
    open.push({hs, hs, start});
    int best = start;
    uint32_t bestH = hs;
    runBestFirstSearch(open, size_t(std::max(maxNodes, 0)), [&](const Node& cur) {
        if (cur.f != s.g[size_t(cur.idx)] + cur.hh) return SearchStep::Skip;   // stale entry
        if (cur.idx == goal) { best = cur.idx; found = true; return SearchStep::Stop; }
        if (cur.hh < bestH) { bestH = cur.hh; best = cur.idx; }
        return SearchStep::Expand;
    }, [&](const Node& cur, auto&) {
        const uint32_t g = s.g[size_t(cur.idx)];
        steps(int(cur.idx), [&](int ni, uint32_t stepCost) {
            const uint32_t ng = g + stepCost;
            if (s.stamp[size_t(ni)] == s.search && s.g[size_t(ni)] <= ng) return;
            s.stamp[size_t(ni)] = s.search; s.g[size_t(ni)] = ng; s.parent[size_t(ni)] = cur.idx;
            const uint32_t hh = uint32_t(heur(ni));
            open.push({ng + hh, hh, ni});
        });
    });
    const size_t first = cells.size();
    for (int c = best; c != -1; c = s.parent[size_t(c)]) cells.push_back(c);
    std::reverse(cells.begin() + std::ptrdiff_t(first), cells.end());
    return found;
}

// Move mask of the cells in [x0, x1) x [y0, y1): bit n = the 8-neighbour step n stays inside and step() allows it;
// cells with !passable(x, y) get 0.
template <class Passable, class Step>
void cellClusterMask(int x0, int y0, int x1, int y1, Passable&& passable, Step&& step, std::vector<uint8_t>& mask) {
    const int cwid = x1 - x0;
    mask.assign(size_t(cwid * (y1 - y0)), 0);
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x) {
            if (!passable(x, y)) continue;
            uint8_t m = 0;
            for (int n = 0; n < 8; ++n) {
                const int nx = x + kCellDx[n], ny = y + kCellDy[n];
                if (nx >= x0 && ny >= y0 && nx < x1 && ny < y1 && step(x, y, nx, ny)) m = uint8_t(m | (1 << n));
            }
            mask[size_t((y - y0) * cwid + (x - x0))] = m;
        }
}

// Dijkstra from local cell `src` over a move mask of width cwid and `rows` rows: d = 10 / 14 step costs
// (UINT32_MAX unreachable).
inline void cellMaskDijkstra(const std::vector<uint8_t>& mask, int cwid, int rows, int src, std::vector<uint32_t>& d) {
    d.assign(size_t(cwid * rows), UINT32_MAX);
    using QE = std::pair<uint32_t, int>;
    SearchFrontier<QE> q;
    d[size_t(src)] = 0;
    q.push({0, src});
    runBestFirstSearch(q, [&](const QE& e) { return e.first != d[size_t(e.second)] ? SearchStep::Skip : SearchStep::Expand; },
                       [&](const QE& e, auto&) {
        const auto [dc, li] = e;
        const uint8_t m = mask[size_t(li)];
        for (int n = 0; n < 8; ++n) {
            if (!(m & (1 << n))) continue;
            const uint32_t nd = dc + (n >= 4 ? 14u : 10u);
            const int ni = li + kCellDy[n] * cwid + kCellDx[n];
            if (nd < d[size_t(ni)]) { d[size_t(ni)] = nd; q.push({nd, ni}); }
        }
    });
}

} // namespace aiverse::nav
