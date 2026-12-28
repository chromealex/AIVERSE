// Long ways on big maps and big bodies in space: a route from tile to tile through doors (engine/fledge/map_ways.fdg),
// refined with A*. The doors are a pure function of the grid (tiles are looked at again whenever something marked them
// dirty), so lockstep peers agree on every route no matter which queries each of them ran before. On bodies in space every
// face is cut into tiles, the last row / column partial; steps over a seam between faces come from the surface's table of
// neighbours, and bodies never share a border.
#include "engine/nav/MapGrid.h"
#include <algorithm>
#include <cstdlib>

namespace nemi::game {

namespace {
std::shared_ptr<const fledge::MapTiles> tilesOf(const Surface& S) {
    auto T = std::make_shared<fledge::MapTiles>();
    const int k = fledge::kMapTile, W = S.W;
    T->of.assign(size_t(S.W) * size_t(S.H), -1);
    T->first.clear();
    int id = 0;
    for (const BodyDef& b : S.bodies) {
        T->first.push_back(id);
        if (!b.hasSurface()) continue;
        const int N = b.faceSize, tiles = (N + k - 1) / k;
        for (int f = 0; f < 6; ++f)
            for (int ty = 0; ty < tiles; ++ty)
                for (int tx = 0; tx < tiles; ++tx, ++id) {
                    const int x0 = tx * k, y0 = b.rowBase + f * N + ty * k, cw = std::min(k, N - tx * k), ch = std::min(k, N - ty * k);
                    for (int y = y0; y < y0 + ch; ++y)
                        for (int x = x0; x < x0 + cw; ++x) T->of[size_t(y * W + x)] = id;
                    T->parts.insert(T->parts.end(), {x0, y0, cw, ch});
                }
    }
    T->first.push_back(id);
    return T;
}
} // namespace

const fledge::MapTiles& MapGrid::tiles() const {
    if (surf) {
        if (!sphereTiles_) sphereTiles_ = tilesOf(*surf);
        return *sphereTiles_;
    }
    if (flatW_ != w || flatH_ != h) { flatTiles_ = fledge::MapTiles::flat(w, h); flatW_ = w; flatH_ = h; }
    return flatTiles_;
}

TileDoors& MapGrid::tilesFor(uint8_t layer) {
    for (auto& G : hpa_) if (G.layer == layer) return G;
    hpa_.push_back({layer, fledge::MapDoors(tiles().count())});
    return hpa_.back();
}

void MapGrid::markTile(int cell) {
    const int c = flowTileOf(cell);
    if (c < 0) return;
    for (auto& G : hpa_) { G.doors.dirty[size_t(c)] = 1; G.doors.anyDirty = true; }
}

void MapGrid::refreshTiles(TileDoors& G) {
    if (!G.doors.anyDirty) return;
    const auto workStart=pathWorkStart();
    std::vector<uint8_t> active;   // bodies below the threshold wait
    if (surf)
        for (size_t b = 0; b < surf->bodies.size(); ++b)
            active.insert(active.end(), size_t(tiles().first[b + 1] - tiles().first[b]), sphereHpaBody(int(b)));
    std::vector<int> looked = G.doors.refresh(land(G.layer), tiles(), active);
    if (surf) return;
    recordPathWork(pathTelemetry_.flatHpa,looked.size(),workStart);
    if (!pathTelemetryEnabled_) return;
    looked.resize(std::min<size_t>(looked.size(), 128));
    pathTelemetry_.lastHpaLayer = G.layer;
    pathTelemetry_.lastHpaClusterIds = std::move(looked);
}

bool MapGrid::tilePath(PathSearch& s, int from, int to, uint8_t layer, std::vector<int>& cells) const {
    const fledge::MapDoors* doors = nullptr;
    for (const auto& g : hpa_) if (g.layer == layer) doors = &g.doors;
    if (!doors || flowTileOf(from) < 0 || flowTileOf(to) < 0 || (!surf && !s.open[from])) return false;
    const int body = surf ? surf->bodyOfCell(from) : 0;
    if (surf && surf->bodyOfCell(to) != body) return false;
    const fledge::MapLand l = land(s.steps, s.open);
    // start cell, doors..., goal cell (consecutive cells share a tile or a border step)
    const std::vector<int> way = fledge::mapRoute(l, tiles(), *doors, aimAt(to, to % w, to / w), body, from, to);
    if (way.empty()) return false;
    // refine: A* between consecutive waypoints (in or next to one tile, so each search stays small)
    const int k = fledge::kMapTile;
    cells.assign(1, way[0]);
    std::vector<int> seg;
    for (size_t i = 0; i + 1 < way.size(); ++i) {
        const int a = way[i], b = way[i + 1];
        if (!surf) {
            if (std::max(std::abs(a % w - b % w), std::abs(a / w - b / w)) <= 1) { cells.push_back(b); continue; }
        } else {
            bool adjacent = a == b;
            for (int n = 0; n < 8 && !adjacent; ++n) adjacent = surf->neighbor(a, n) == b && canMoveDir(a, n, layer);
            if (adjacent) { if (a != b) cells.push_back(b); continue; }
        }
        seg.clear();
        if (!cellWay(s, a, b, 4 * k * k, seg)) return false;
        cells.insert(cells.end(), seg.begin() + 1, seg.end());
    }
    return true;
}

bool MapGrid::sphereHpaBody(int body) const {
    if (!surf || body < 0 || size_t(body) >= surf->bodies.size()) return false;
    const BodyDef& b = surf->bodies[size_t(body)];
    return b.hasSurface() && int64_t(6) * b.faceSize * b.faceSize >= sphereHpaMinCells;
}

void MapGrid::prepareHpaSphere(uint8_t layer) {
    if (!surf) return;
    bool any = false;
    for (size_t b = 0; b < surf->bodies.size(); ++b) any |= sphereHpaBody(int(b));
    if (any) refreshTiles(tilesFor(layer));
}

uint64_t MapGrid::hpaSphereDigest(uint8_t layer) {
    TileDoors& G = tilesFor(layer);
    refreshTiles(G);
    return G.doors.digest();
}

bool MapGrid::sphereCellPath(int s, int g, uint8_t layer, bool hpa, std::vector<int>& cells, int maxNodes) {
    cells.clear();
    if (!surf || s < 0 || g < 0) return false;
    PathSearch& search = plainSearch(layer);
    if (hpa) refreshTiles(tilesFor(layer));
    if (hpa && tilePath(search, s, g, layer, cells)) return true;
    if (hpa && flowTileOf(s) != flowTileOf(g)) return false;
    cells.clear();
    return cellWay(search, s, g, maxNodes, cells);
}

} // namespace nemi::game
