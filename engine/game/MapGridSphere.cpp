// MapGrid on cube-sphere surfaces (planet maps): pathing, clearance, slopes and the spatial hash over the
// stacked face rows (Surface.h). Flat maps never reach this file.
#include "engine/nav/MapGrid.h"
#include "engine/core/FixedMath.h"
#include <algorithm>
#include <cstdlib>
#include <queue>

namespace nemi::game {

namespace {
int nbIndex(const Surface& s, int c0, int c1) {
    for (int k = 0; k < 8; ++k) if (s.neighbor(c0, k) == c1) return k;
    return -1;
}
} // namespace

bool MapGrid::canMoveCells(int c0, int c1, uint8_t layer) const {
    if (c0 == c1) return true;
    if (c0 < 0 || c1 < 0) return false;
    if (!surf) return stepOk(c0 % w, c0 / w, c1 % w, c1 / w, layer);
    const int k = nbIndex(*surf, c0, c1);
    return k >= 0 && canMoveDir(c0, k, layer);
}

bool MapGrid::canMoveDir(int c0, int k, uint8_t layer) const {
    const int c1 = surf->neighbor(c0, k);
    if (c1 < 0 || !canStep(c0 % w, c0 / w, c1 % w, c1 / w, layer)) return false;
    if (k < 4) return true;
    // diagonal: both orthogonal routes through the 2x2 block must be legal (no corner cutting)
    const int o1 = surf->neighbor(c0, Surface::kDx[k] > 0 ? 0 : 1), o2 = surf->neighbor(c0, Surface::kDy[k] > 0 ? 2 : 3);
    if (o1 < 0 || o2 < 0) return false;
    auto st = [&](int a, int b) { return canStep(a % w, a / w, b % w, b / w, layer); };
    return st(c0, o1) && st(c0, o2) && st(o1, c1) && st(o2, c1);
}

void MapGrid::enableSphereHeights(Real levelHeight) {
    stepMasksReset();
    hf = true;
    slope.assign(size_t(w * h), 0);
    for (int c = 0; c < w * h; ++c) {
        int b, f, x, y;
        if (!surf->cellFace(c, b, f, x, y)) continue;
        const int64_t a = surf->corner(b, f, x, y), bb = surf->corner(b, f, x + 1, y);
        const int64_t cc = surf->corner(b, f, x, y + 1), d = surf->corner(b, f, x + 1, y + 1);
        const int64_t gx = (bb - a) + (d - cc), gz = (cc - a) + (d - bb);
        int64_t s = fxSqrt(Real::fromInt((gx * gx + gz * gz) * 256 * 256 / 4)).floorInt() / 16;
        for (int64_t e : {bb - a, d - cc, cc - a, d - bb}) s = std::max(s, (e < 0 ? -e : e) * 16);
        // rise per cell -> rise per world unit (planet cells are cellSize units wide)
        const Real cs = surf->cellSize(b);
        if (cs > Real{}) s = (s * kQ16One) / q16(cs);
        slope[size_t(c)] = uint16_t(std::min<int64_t>(s, 65535));
        const Real hc = surf->cellHeight(c);
        int lv = levelHeight > Real{} ? int((hc / levelHeight).floorInt()) : 0;
        level[size_t(c)] = int8_t(std::clamp(lv, 0, 9));
    }
    clearanceDirty = true;
}

// Planet part of openJob / solvePath: j.sx, j.gx are surface cells, j.route the cell a hierarchical trip aims at.
bool MapGrid::openSphere(MapPathJob& j) {
    const Vec3 from = j.from, to = j.to;
    const uint8_t layer = j.layer;
    int clear = j.clear;
    std::vector<Vec3>& out = j.out;
    if (layer & 2) { out.push_back(to); j.found = true; return true; } // air / orbit: free movement (great circle)
    int s = surf->cellAt(from), gl = surf->cellAt(to);
    if (s < 0 || gl < 0 || surf->bodyOfCell(s) != surf->bodyOfCell(gl)) return true; // other bodies: transit only
    if (!passable(s % w, s / w, layer)) {   // stuck in a blocked cell: nearest passable within 3 rings
        for (int r = 1, done = 0; r <= 3 && !done; ++r)
            for (int dy = -r; dy <= r && !done; ++dy)
                for (int dx = -r; dx <= r && !done; ++dx) {
                    if (std::abs(dx) != r && std::abs(dy) != r) continue;
                    const int c = surf->offset(s, dx, dy);
                    if (c >= 0 && passable(c % w, c / w, layer)) { s = c; done = 1; }
                }
    }
    if (!(layer & 1)) clear = 0;
    if (clear > 0 && clearanceDirty) updateClearance();
    j.pathClear = clear;
    j.pathSoft = j.soft && soft.size() == flags.size();
    j.endA = j.sx = s;
    j.endB = j.gx = gl;
    { const Steps t = stepsFor(layer); j.steps = t.steps; j.open = t.open; }
    const bool goalOk = j.goalOk = passable(gl % w, gl / w, layer);
    if (s == gl) { out.push_back(to); j.found = true; return true; }
    useRules(search_, j);
    if (goalOk && sees(search_, s, gl)) { out.push_back(to); j.found = true; return true; }
    j.stage = MapPathJob::Stage::Sphere;
    j.route = -1;
    j.routeHpa = false;
    // long trips on big bodies: HPA* route refined with A* (MapHpaSphere.cpp)
    const int body = surf->bodyOfCell(s);
    if (sphereHpaBody(body)) {
        // goal inside a structure / obstacle (walking up to a building): head for the nearest passable cell
        // around it instead of letting A* exhaust its node budget (the result is "not found", as on flat maps)
        int target = gl;
        if (!goalOk) {
            target = -1;
            for (int r = 1; r <= 4 && target < 0; ++r)
                for (int dy = -r; dy <= r && target < 0; ++dy)
                    for (int dx = -r; dx <= r && target < 0; ++dx) {
                        if (std::abs(dx) != r && std::abs(dy) != r) continue;
                        const int c = surf->offset(gl, dx, dy);
                        if (c >= 0 && passable(c % w, c / w, layer)) target = c;
                    }
        }
        const int N = surf->cubeOf(body).faceSize();
        const Real cellsApart = target < 0 ? Real{} : (surf->cellDir(s) - surf->cellDir(target)).length() * Real::fromInt(4 * N) / spatial::kFxTwoPi;
        if (target >= 0 && cellsApart > Real::fromInt(2 * fledge::kMapTile)) {
            refreshTiles(tilesFor(layer));
            j.route = target;
            j.routeHpa = true;
        } else if (target >= 0 && !goalOk) j.route = target;   // short trip to a blocked goal: small A* to the cell next to it
    }
    return false;
}

void MapGrid::solveSphere(MapPathJob& j, PathSearch& search) const {
    const int s = j.sx, gl = j.gx;
    const uint8_t layer = j.layer;
    const bool goalOk = j.goalOk;
    std::vector<Vec3>& out = j.out;
    std::vector<int> cells;
    bool found = false, routed = false;
    if (j.route >= 0 && j.routeHpa) {
        routed = tilePath(search, s, j.route, layer, cells);
        found = routed && goalOk;
        j.hpa = routed ? 1 : 0;
    } else if (j.route >= 0) routed = cellWay(search, s, j.route, j.maxNodes, cells) && !cells.empty() && cells.back() == j.route;
    if (!routed) { cells.clear(); found = cellWay(search, s, gl, j.maxNodes, cells); }
    const std::vector<int> pts = fledge::mapPull(land(search.steps, search.open, surf->bodyOfCell(s)), walker(search), cells, 48);
    for (size_t k = 0; k < pts.size(); ++k) {
        const bool last = k + 1 == pts.size();
        if (last && found && goalOk) out.push_back(j.to);
        else out.push_back(surf->cellCenter(pts[k]));
    }
    if (out.empty()) out.push_back(found && goalOk ? j.to : surf->cellCenter(s));
    j.found = found;
}

} // namespace nemi::game
