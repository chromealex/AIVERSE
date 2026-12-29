// Volume navigation (NAV): paths through free 3D space on a bounded occupancy grid built from boxes inflated by the
// agent radius. The cheapest way over 26 neighbours with integer costs (10 face / 14 edge / 17 corner, no corner cutting) comes from
// the Fledge package `navigation` (engine/fledge/SpaceWays.h), with a partial path toward the nearest cell when the budget runs out;
// a quarter-cell line-of-sight walk smooths it. The bots library (VolumeNav.h) keeps its names for this.
// Off-mesh links: GridLinks over cell indices x + nx * (y + ny * z).
// GPU twin: engine/compute/shaders/volume_paths.fdg (searches and line tests, one thread per query).
#pragma once
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/fledge/SpaceWays.h"
#include "GridLinks.h"

namespace nemi::nav {

struct VolumeGrid {
    Vec3 origin{};
    Real cell = Real::fromInt(2);
    int32_t nx = 0, ny = 0, nz = 0;
    std::vector<uint8_t> blocked;   // index = x + nx*(y + ny*z)
    std::size_t index(int32_t x, int32_t y, int32_t z) const { return std::size_t(x) + std::size_t(nx) * (std::size_t(y) + std::size_t(ny) * std::size_t(z)); }
    bool inside(int32_t x, int32_t y, int32_t z) const { return x >= 0 && y >= 0 && z >= 0 && x < nx && y < ny && z < nz; }
    bool solid(int32_t x, int32_t y, int32_t z) const { return !inside(x, y, z) || blocked[index(x, y, z)]; }
};
struct VolumeCell { int32_t x = 0, y = 0, z = 0; auto operator<=>(const VolumeCell&) const = default; };
inline constexpr std::size_t kVolumeMaxCells = 1u << 22;

inline std::optional<VolumeCell> volumeCellOf(const VolumeGrid& g, Vec3 p) {
    auto r = (p - g.origin) / g.cell;
    VolumeCell c{int32_t(r.x.floorInt()), int32_t(r.y.floorInt()), int32_t(r.z.floorInt())};
    if (!g.inside(c.x, c.y, c.z)) return std::nullopt;
    return c;
}
inline Vec3 volumeCenter(const VolumeGrid& g, VolumeCell c) {
    return g.origin + Vec3{g.cell * c.x, g.cell * c.y, g.cell * c.z} + Vec3{g.cell / 2, g.cell / 2, g.cell / 2};
}
inline VolumeCell volumeCellAt(const VolumeGrid& g, std::size_t i) {
    VolumeCell c;
    c.x = int32_t(i % std::size_t(g.nx)); c.y = int32_t((i / std::size_t(g.nx)) % std::size_t(g.ny)); c.z = int32_t(i / (std::size_t(g.nx) * g.ny));
    return c;
}

// Build over the box [areaMin, areaMax] from obstacle boxes (anything with Vec3 min, max) inflated by `radius`.
// Returns nullopt for invalid sizes.
template <class Box>
std::optional<VolumeGrid> buildVolumeGrid(Vec3 areaMin, Vec3 areaMax, Real cell, Real radius, std::span<const Box> obstacles) {
    if (cell <= Real{} || radius < Real{}) return std::nullopt;
    VolumeGrid g;
    g.origin = areaMin; g.cell = cell;
    auto size = areaMax - areaMin;
    g.nx = int32_t((size.x / cell).toInt()); g.ny = int32_t((size.y / cell).toInt()); g.nz = int32_t((size.z / cell).toInt());
    if (g.nx < 1 || g.ny < 1 || g.nz < 1 || std::size_t(g.nx) * std::size_t(g.ny) * std::size_t(g.nz) > kVolumeMaxCells) return std::nullopt;
    g.blocked.assign(std::size_t(g.nx) * g.ny * g.nz, 0);
    for (const auto& b : obstacles) {
        Vec3 lo = b.min - Vec3{radius, radius, radius}, hi = b.max + Vec3{radius, radius, radius};
        auto c0 = (lo - g.origin) / cell, c1 = (hi - g.origin) / cell;
        int32_t x0 = std::max<int32_t>(0, int32_t(c0.x.floorInt())), y0 = std::max<int32_t>(0, int32_t(c0.y.floorInt())), z0 = std::max<int32_t>(0, int32_t(c0.z.floorInt()));
        int32_t x1 = std::min<int32_t>(g.nx - 1, int32_t(c1.x.floorInt())), y1 = std::min<int32_t>(g.ny - 1, int32_t(c1.y.floorInt())), z1 = std::min<int32_t>(g.nz - 1, int32_t(c1.z.floorInt()));
        for (int32_t z = z0; z <= z1; ++z) for (int32_t y = y0; y <= y1; ++y) for (int32_t x = x0; x <= x1; ++x) g.blocked[g.index(x, y, z)] = 1;
    }
    return g;
}

// Straight segment through free cells only (supercover walk sampled at quarter cells).
inline bool volumeLineClear(const VolumeGrid& g, Vec3 a, Vec3 b) {
    auto d = b - a;
    auto len = d.length();
    int64_t steps = std::max<int64_t>(1, (len / (g.cell / 4)).toInt() + 1);
    for (int64_t i = 0; i <= steps; ++i) {
        auto p = a + d * Real::fromRatio(i, steps);
        auto c = volumeCellOf(g, p);
        if (!c || g.solid(c->x, c->y, c->z)) return false;
    }
    return true;
}

struct VolumePath { std::vector<Vec3> points; uint32_t expanded = 0; bool partial = false; std::vector<uint32_t> cells; std::vector<uint32_t> viaLink; };

// The grid for the searches of engine/fledge/SpaceWays.h. Its x is our z and the other way round, so that equal ways are chosen in
// the order of the cells here.
inline fledge::SpaceCells volumeSpace(const VolumeGrid& g, const GridLinks* links = nullptr) {
    fledge::SpaceCells out;
    out.width = g.nz; out.height = g.ny; out.depth = g.nx;
    const int32_t bx = (g.nx + 7) / 8, by = (g.ny + 7) / 8, bz = (g.nz + 7) / 8;
    std::vector<int32_t> number(std::size_t(bx) * std::size_t(by) * std::size_t(bz), -1);
    for (std::size_t i = 0; i < g.blocked.size(); ++i) {
        if (!g.blocked[i]) continue;
        const VolumeCell c = volumeCellAt(g, i);
        int32_t& n = number[std::size_t(c.x / 8 + bx * (c.y / 8 + by * (c.z / 8)))];
        if (n < 0) {
            n = int32_t(out.bricks.size());
            out.bricks.push_back({c.z / 8, c.y / 8, c.x / 8});
            out.blocked.push_back({});
        }
        const uint32_t bit = uint32_t(c.z % 8 + 8 * (c.y % 8) + 64 * (c.x % 8));
        out.blocked[std::size_t(n)][bit / 32] |= 1u << (bit % 32);
    }
    if (links) for (const GridLink& l : links->links()) {
        const VolumeCell a = volumeCellAt(g, l.from), b = volumeCellAt(g, l.to);
        out.joins.push_back({a.z, a.y, a.x, b.z, b.y, b.x, l.cost, l.bidirectional, l.enabled, 0});
    }
    return out;
}

// The cheapest way from start to goal (cell centres, then the exact goal). It looks at no more than maxExpanded cells; if that is not
// enough, or there is no way, the way to the cell nearest to the goal is returned with partial=true. `cells` holds the raw cell path
// (before smoothing), `viaLink` per cell the link (index + 1) used to enter it (empty without links). Each call prepares the grid
// again: use volumeSpace and fledge::spaceWays for many ways at once.
inline std::optional<VolumePath> findVolumePath(const VolumeGrid& g, Vec3 start, Vec3 goal, uint32_t maxExpanded = 200000, bool smooth = true,
                                                const GridLinks* links = nullptr) {
    auto s = volumeCellOf(g, start), t = volumeCellOf(g, goal);
    if (!s || !t || g.solid(s->x, s->y, s->z) || g.solid(t->x, t->y, t->z)) return std::nullopt;
    if (links && links->empty()) links = nullptr;
    const auto way = fledge::spaceWay(volumeSpace(g, links), fledge::SpaceSearch::Cheapest, {s->z, s->y, s->x}, {t->z, t->y, t->x},
                                      int32_t(std::min<uint32_t>(maxExpanded, INT32_MAX)));
    VolumePath out;
    out.expanded = uint32_t(way.looked);
    out.partial = !way.reached;
    std::vector<Vec3> raw;
    for (std::size_t i = 0; i < way.cells.size(); ++i) {
        const VolumeCell c{way.cells[i].z, way.cells[i].y, way.cells[i].x};
        raw.push_back(volumeCenter(g, c));
        out.cells.push_back(uint32_t(g.index(c.x, c.y, c.z)));
        if (links) out.viaLink.push_back(uint32_t(way.joins[i] + 1));
    }
    raw.front() = start;
    if (way.reached) raw.back() = goal;
    if (smooth && raw.size() > 2) {
        // a link step is kept as a corner (both of its ends)
        std::vector<Vec3> sm{raw.front()};
        std::size_t k = 0;
        auto crossesLink = [&](std::size_t a, std::size_t b) {
            for (std::size_t m = a + 1; m <= b && m < out.viaLink.size(); ++m) if (out.viaLink[m]) return true;
            return false;
        };
        while (k + 1 < raw.size()) {
            std::size_t j = raw.size() - 1;
            while (j > k + 1 && (crossesLink(k, j) || !volumeLineClear(g, raw[k], raw[j]))) --j;
            sm.push_back(raw[j]);
            k = j;
        }
        raw = std::move(sm);
    }
    out.points = std::move(raw);
    return out;
}

} // namespace nemi::nav
