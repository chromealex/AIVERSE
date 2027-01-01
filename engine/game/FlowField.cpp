// Flow fields (see FlowField in MapGrid.h and docs/nav.md): one integration field per goal area shared by
// every agent heading there. The costs and the way down are Fledge (engine/fledge/map_flow.fdg); this file keeps the
// field cache and steers. Flat maps and planets alike: neighbours, step legality and tiles come from the same sources as
// A* and long ways, so a field descends exactly along legal A* moves, across face seams and cube corners included.
#include "engine/nav/MapGrid.h"
#include <algorithm>

namespace nemi::game {

namespace {
constexpr uint32_t kInf = FlowField::kInf;
} // namespace

size_t MapGrid::flowBytes() const {
    size_t b = 0;
    for (auto& f : flows_) b += f.bytes();
    return b;
}

// ---------------------------------------------------------------- topology helpers

bool MapGrid::flowHierFor(int cell) const { return surf ? sphereHpaBody(surf->bodyOfCell(cell)) : flatHierarchy(); }

int MapGrid::flowLocalIndex(int c, int cell) const {
    const auto [x, y, cw, ch] = tiles().part(w, h, c);
    return (cell / w - y) * cw + (cell % w - x);
}

int MapGrid::flowNeighbor(int x, int k) const {
    if (surf) return surf->neighbor(x, k);
    const int nx = x % w + fledge::kMapRight[k], ny = x / w + fledge::kMapDown[k];
    return inside(nx, ny) ? index(nx, ny) : -1;
}

bool MapGrid::flowStepInto(int v, int u, uint8_t layer, bool& diag) const {
    if (!surf) {
        diag = v % w != u % w && v / w != u / w;
        return stepOk(v % w, v / w, u % w, u / w, layer);
    }
    for (int k = 0; k < 8; ++k)
        if (surf->neighbor(v, k) == u) { diag = k >= 4; return canMoveDir(v, k, layer); }
    return false;
}

void MapGrid::flowTouch(int cell) {
    const int n = flowTileCount();
    if (n <= 0) return;
    if (int(flowClusterStamp_.size()) != n) flowClusterStamp_.assign(size_t(n), 0);
    const int c = flowTileOf(cell);
    if (c >= 0) flowClusterStamp_[size_t(c)] = flowStamp_;
}

// ---------------------------------------------------------------- integration

void MapGrid::flowSeeds(FlowField& f) const {
    f.seeds.clear();
    for (int r = f.radius; r <= f.radius + 6 && f.seeds.empty(); ++r)
        for (int dy = -r; dy <= r; ++dy)
            for (int dx = -r; dx <= r; ++dx) {
                if (dx * dx + dy * dy > r * r) continue;
                int c = -1;
                if (surf) c = surf->offset(f.goal, dx, dy);
                else if (inside(f.goal % w + dx, f.goal / w + dy)) c = f.goal + dy * w + dx;
                if (c >= 0 && passable(c % w, c / w, f.layer)) f.seeds.push_back(c);
            }
    std::sort(f.seeds.begin(), f.seeds.end());
    f.seeds.erase(std::unique(f.seeds.begin(), f.seeds.end()), f.seeds.end());
}

void MapGrid::flowValidate(FlowField& f) {
    if (f.stamp == flowStamp_) return;
    f.stamp = flowStamp_;
    flowSeeds(f);
    if (!f.hier) { f.built = false; return; }
    refreshTiles(tilesFor(f.layer));   // up to date with the grid
    f.started = false;
    for (auto& d : f.blockDir) std::fill(d.begin(), d.end(), int8_t(-2));   // neighbours' values may have changed
}

void MapGrid::flowBuildFull(FlowField& f) {
    const auto workStart=pathWorkStart();
    if (f.clear > 0 && clearanceDirty) updateClearance();
    fledge::MapSeeds seeds;
    for (int32_t s : f.seeds) seeds.push_back(int64_t(s) << 32);
    f.value = fledge::mapCosts(land(f.layer), tiles(), -1, seeds, f.clear, clearance);
    f.dir.assign(f.value.size(), int8_t(-2));
    f.built = true;
    recordPathWork(pathTelemetry_.flowFull,1,workStart);
}

// Values of tile c, found again only when their seeds or the cells of the tile changed. Returns the block index.
int MapGrid::flowBlock(FlowField& f, int c) {
    const fledge::MapTiles& T = tiles();
    TileDoors& G = tilesFor(f.layer);
    if (!f.started) {
        refreshTiles(G);
        f.doors.start(land(f.layer), T, G.doors, f.seeds);
        if (int(f.blockOf.size()) != T.count()) {
            f.blockOf.assign(size_t(T.count()), -1);
            f.blockVal.clear(); f.blockDir.clear(); f.blockSeedHash.clear(); f.blockStamp.clear(); f.blockBuilt.clear();
        }
        f.started = true;
    }
    int b = f.blockOf[size_t(c)];
    if (b >= 0 && f.blockStamp[size_t(b)] == f.stamp) return b;
    const fledge::MapLand l = land(f.layer);
    const fledge::MapSeeds seeds = f.doors.seeds(l, T, G.doors, c);
    uint64_t hash = 1469598103934665603ull;
    for (int64_t s : seeds) hash = (hash ^ uint64_t(s)) * 1099511628211ull;
    if (b < 0) {
        b = int(f.blockVal.size());
        f.blockOf[size_t(c)] = b;
        f.blockVal.emplace_back(); f.blockDir.emplace_back(); f.blockSeedHash.push_back(0); f.blockStamp.push_back(0); f.blockBuilt.push_back(0);
    } else if (f.blockSeedHash[size_t(b)] == hash && (size_t(c) >= flowClusterStamp_.size() || flowClusterStamp_[size_t(c)] <= f.blockBuilt[size_t(b)])) {
        f.blockStamp[size_t(b)] = f.stamp;
        return b;
    }
    const auto workStart = pathWorkStart();
    f.blockVal[size_t(b)] = fledge::mapCosts(l, T, c, seeds);
    f.blockDir[size_t(b)].assign(f.blockVal[size_t(b)].size(), int8_t(-2));
    f.blockSeedHash[size_t(b)] = hash;
    f.blockBuilt[size_t(b)] = flowStamp_;
    f.blockStamp[size_t(b)] = f.stamp;
    recordPathWork(pathTelemetry_.flowCluster, 1, workStart);
    return b;
}

// ---------------------------------------------------------------- public API

int MapGrid::flowFind(int goalCell, int radius, uint8_t layer, int clear) const {
    for (size_t i = 0; i < flows_.size(); ++i) {
        const FlowField& f = flows_[i];
        if (f.goal == goalCell && f.radius == radius && f.layer == layer && f.clear == (f.hier ? 0 : clear)) return int(i);
    }
    return -1;
}

int MapGrid::flowAcquire(Vec3 goalPos, int radius, uint8_t layer, int clear, uint32_t tick) {
    const int g = cellOf(goalPos);
    if (g < 0) return -1;
    radius = std::clamp(radius, 0, 32);
    const bool hier = flowHierFor(g);
    if (hier) clear = 0;   // HPA* routing has no clearance classes; refinement keeps bodies out of walls
    int fi = flowFind(g, radius, layer, clear);
    if (fi < 0) {
        FlowField f;
        f.goal = g; f.radius = uint8_t(radius); f.layer = layer; f.clear = uint8_t(clear); f.hier = hier; f.stamp = flowStamp_ - 1;
        flows_.push_back(std::move(f));
        fi = int(flows_.size()) - 1;
    }
    FlowField& f = flows_[size_t(fi)];
    f.lastUse = tick;
    flowValidate(f);
    return f.seeds.empty() ? -1 : fi;
}

uint32_t MapGrid::flowValue(int fi, int cell) {
    FlowField& f = flows_[size_t(fi)];
    flowValidate(f);
    if (cell < 0) return kInf;
    if (!f.hier) {
        if (!f.built) flowBuildFull(f);
        return f.value[size_t(cell)];
    }
    if (surf && surf->bodyOfCell(cell) != surf->bodyOfCell(f.goal)) return kInf;
    const int c = flowTileOf(cell);
    if (c < 0) return kInf;
    const int b = flowBlock(f, c);
    return f.blockVal[size_t(b)][size_t(flowLocalIndex(c, cell))];
}

int MapGrid::flowDir(int fi, int cell) {
    const uint32_t v = flowValue(fi, cell);
    if (v == kInf || v == 0) return -1;
    auto cache = [&]() -> int8_t& {
        FlowField& f = flows_[size_t(fi)];
        if (!f.hier) return f.dir[size_t(cell)];
        const int c = flowTileOf(cell);
        return f.blockDir[size_t(f.blockOf[size_t(c)])][size_t(flowLocalIndex(c, cell))];
    };
    if (cache() != -2) return cache();
    const uint8_t layer = flows_[size_t(fi)].layer;
    const int clear = flows_[size_t(fi)].clear;
    const fledge::MapLand l = land(layer);
    std::array<uint32_t, 8> around{};
    for (int k = 0; k < 8; ++k) around[size_t(k)] = l.steps[size_t(cell)] >> k & 1 ? flowValue(fi, flowNeighbor(cell, k)) : kInf;
    const int best = fledge::mapDown(l, cell, v, around, clear, clearance);
    flowValue(fi, cell);   // make sure this cell's block exists again (neighbour lookups may have added blocks)
    cache() = int8_t(best);
    return best;
}

bool MapGrid::flowSteer(int fi, Vec3 from, Vec3 goalPos, std::vector<Vec3>& out, bool& arrived) {
    out.clear();
    arrived = false;
    const int s = cellOf(from);
    if (s < 0) return false;
    const uint32_t v = flowValue(fi, s);
    if (v == kInf) return false;
    if (v == 0) { arrived = true; return true; }
    const uint8_t layer = flows_[size_t(fi)].layer;
    const int g = flows_[size_t(fi)].goal;
    const PathSearch& free = plainSearch(layer);
    // straight line to the goal when it is close and clear (the field's own descent bends at cell centres)
    const Real cs = surf ? surf->cellSize(surf->bodyOfCell(s)) : Real::fromInt(1);
    if (passable(g % w, g / w, layer) && (centerOf(s) - centerOf(g)).length() <= cs * 48 && sees(free, s, g)) { out.push_back(goalPos); return true; }
    std::vector<int> cells{s};
    int cur = s;
    for (int i = 0; i < 40; ++i) {
        const int k = flowDir(fi, cur);
        if (k < 0) break;
        cur = flowNeighbor(cur, k);
        cells.push_back(cur);
        if (flowValue(fi, cur) == 0) break;
    }
    if (cells.size() < 2) return false;
    // farthest visible descent cell: doubling then bisection (a few line tests instead of one per cell)
    size_t ok = 1, lo = 1, hi = cells.size() - 1;
    for (size_t step = 4; ; step *= 2) {
        const size_t j = std::min(hi, step);
        if (!sees(free, s, cells[j])) { hi = j; break; }
        ok = lo = j;
        if (j == hi) { hi = j + 1; break; }
    }
    while (hi - lo > 1) { const size_t mid = (lo + hi) / 2; if (sees(free, s, cells[mid])) ok = lo = mid; else hi = mid; }
    out.push_back(centerOf(cells[ok]));
    return true;
}

void MapGrid::flowHousekeeping() {
    while (int(flows_.size()) > flowMaxFields || flowBytes() > flowBudgetBytes) {
        int victim = -1;
        for (size_t i = 0; i < flows_.size(); ++i)
            if (flows_[i].refs == 0 && (victim < 0 || flows_[i].lastUse < flows_[size_t(victim)].lastUse)) victim = int(i);
        if (victim < 0) break;
        flows_.erase(flows_.begin() + victim);
    }
}

int64_t MapGrid::astarCellCost(int s, int g, uint8_t layer, std::vector<int>* cellsOut) {
    std::vector<int> cells;
    const bool found = cellWay(plainSearch(layer), s, g, 1 << 30, cells);
    if (!found || cells.empty() || cells.back() != g) return -1;
    int64_t cost = 0;
    for (size_t i = 1; i < cells.size(); ++i) {
        const int a = cells[i - 1], b = cells[i];
        bool diag = false;
        if (!flowStepInto(a, b, layer, diag)) return -1;
        cost += diag ? 14 : 10;
    }
    if (cellsOut) *cellsOut = cells;
    return cost;
}

} // namespace nemi::game
