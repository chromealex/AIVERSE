// Navigation-mesh generation from triangle geometry (NAV stage 2b, docs/nav.md "Generation").
//
// Recast-style pipeline on an exact integer lattice, so the CPU result and its GPU twin
// (GpuNavGeneration.h) agree bit for bit:
//   1. snap      - triangles to an integer lattice (sub steps per column horizontally, cellHeight units
//                  vertically); triangles steeper than the agent slope keep only their solid (area 0).
//   2. raster    - per column the exact y range of every triangle clipped to the column square
//                  (vertices, edge/side crossings, covered corners), merged in triangle order into solid
//                  spans (Recast rcAddSpan rules, area merge within agentClimb).
//   3. filters   - low hanging obstacles, ledges, low height (Recast rules, one column at a time).
//   4. open      - walkable open spans (floor y, clearance h) and area boxes (GenBox: area 0 blocks, e.g.
//                  dynamic obstacles; other values retag the area).
//   5. connect   - first neighbour span reachable with agentHeight headroom and agentClimb step.
//   6. erosion   - agent radius: chamfer distance (2 orthogonal, 3 diagonal) to the nearest unwalkable or
//                  disconnected span; spans closer than 2 * radius become unwalkable. Defined as the unique
//                  fixpoint (CPU Gauss-Seidel, GPU Jacobi give the same values).
//   7. regions   - connected walkable spans of one tile and one area (both ways connected); region id = 1 +
//                  smallest span slot of the region.
//   8. contours  - boundary edges of every region walked like Recast walkContour; each loop is led by its
//                  smallest edge key and simplified (region changes are kept, wall runs Douglas-Peucker with
//                  contourError quarter columns).
//   9. mesh      - nav::Mesh over the walkable spans (rectangles, portals, A*, funnel; off-mesh links via
//                  Mesh::setLinks). Tiles of nav::Mesh equal generation tiles.
// NavMeshBuilder keeps every stage and rebuilds only the windows a change can reach (dynamic obstacles,
// geometry edits); the incremental result equals a fresh build (digest()).
//
// Every stage writes one uint32 array with a fixed layout (GenLayout) shared with the GPU twin.
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/core/Hash.h"
#include "engine/fledge/NavField.h"
#include "engine/nav/NavMesh.h"

namespace nemi::nav {

inline constexpr uint8_t kGenNullArea = 0;          // not walkable
inline constexpr uint32_t kGenNone = 0xffffffffu;
inline constexpr uint32_t kGenNoCon = 0xffu;
inline constexpr int32_t kGenLattice = 8192;        // |snapped coordinate| limit (exact 32-bit math)
inline constexpr int32_t kGenSky = 0xffff;          // top of the last span of a column
inline constexpr uint32_t kGenMaxSlots = 32;        // solid spans per column (GenConfig::maxSpans)

struct GenTriangle { Vec3 a, b, c; uint8_t area = 1; };   // area 0: solid only (never walkable)
struct GenBox { Vec3 min, max; uint8_t area = kGenNullArea; };

struct GenConfig {
    Real originX, originY, originZ;               // corner of column (0, 0), height 0
    int32_t width = 0, depth = 0;                  // columns
    Real cell = Real::fromRatio(1, 2);           // column size
    Real cellHeight = Real::fromRatio(1, 4);     // voxel height
    int32_t sub = 4;                               // lattice steps per column (even, 2..16)
    int32_t height = 4096;                         // voxels above originY (<= 8191)
    int32_t agentHeight = 8, agentClimb = 2;       // voxels
    int32_t agentRadius = 1;                       // columns (0: no erosion)
    int32_t slopeRise = 1, slopeRun = 1;           // steepest walkable slope rise/run (1/1 = 45 degrees)
    int32_t tile = 32;                             // regions, contours and mesh rectangles stay in a tile
    uint32_t maxSpans = 16;                        // solid spans per column; more fails the build
    int32_t contourError = 5;                      // contour simplification, quarter columns
    bool filterLowHanging = true, filterLedges = true, filterLowHeight = true;
};

struct AgentClass { int32_t height = 8, climb = 2, radius = 1; };   // generation voxels / columns
inline GenConfig withAgent(GenConfig c, const AgentClass& a) { c.agentHeight = a.height; c.agentClimb = a.climb; c.agentRadius = a.radius; return c; }

// Snapped input shared by CPU and GPU: vertices, triangles (a, b, c, walkable area), boxes (lattice).
struct GenInput {
    std::vector<fledge::NavPlace> verts;
    std::vector<fledge::NavFace> tris;
    std::vector<fledge::NavBox> boxes;   // both ends included
};

// Word layout of every stage (CPU vector == GPU buffer). N columns, S = N * K slots, E = 4 * S edges.
struct GenLayout {
    uint64_t width = 0, depth = 0, K = 0;
    uint64_t N() const { return width * depth; }
    uint64_t S() const { return N() * K; }
    uint64_t E() const { return 4 * S(); }
    uint64_t scnt() const { return 0; }                     // solid span count per column
    uint64_t solid() const { return N(); }                  // 2 words per slot: smin | smax << 16, raw area | filtered << 8
    uint64_t ocnt() const { return N() + 2 * S(); }         // open span count per column
    uint64_t open() const { return 2 * N() + 2 * S(); }     // y | h << 16
    uint64_t oarea() const { return 2 * N() + 3 * S(); }
    uint64_t con() const { return 2 * N() + 4 * S(); }      // 4 x 8 bits (0xff none), direction d at bits 8d
    uint64_t farea() const { return 2 * N() + 5 * S(); }    // area after erosion (what regions and the mesh use)
    uint64_t dist(int k) const { return 2 * N() + uint64_t(6 + k) * S(); }
    uint64_t reg(int k) const { return 2 * N() + uint64_t(8 + k) * S(); }
    uint64_t edges() const { return 2 * N() + 10 * S(); }
    uint64_t enext() const { return edges(); }               // next boundary edge of the loop (kGenNone: no edge)
    uint64_t jmp(int k) const { return edges() + uint64_t(1 + 2 * k) * E(); }
    uint64_t lead(int k) const { return edges() + uint64_t(2 + 2 * k) * E(); }   // loop leader (smallest key)
    uint64_t evtx() const { return edges() + 5 * E(); }      // vertex x | z << 16
    uint64_t ey() const { return edges() + 6 * E(); }
    uint64_t enr() const { return edges() + 7 * E(); }       // region across the edge
    uint64_t ekept() const { return edges() + 8 * E(); }     // 1: simplified contour vertex
    uint64_t total() const { return edges() + 9 * E(); }
};

// Rectangle of columns, inclusive.
struct GenWindow {
    int32_t x0 = 0, z0 = 0, x1 = -1, z1 = -1;
    bool empty() const { return x0 > x1 || z0 > z1; }
    GenWindow grow(int32_t r, int32_t w, int32_t d) const {
        if (empty()) return *this;
        return {std::max(0, x0 - r), std::max(0, z0 - r), std::min(w - 1, x1 + r), std::min(d - 1, z1 + r)};
    }
    GenWindow tiles(int32_t t, int32_t w, int32_t d) const {
        if (empty()) return *this;
        return {x0 / t * t, z0 / t * t, std::min(w - 1, (x1 / t + 1) * t - 1), std::min(d - 1, (z1 / t + 1) * t - 1)};
    }
    GenWindow unite(const GenWindow& o) const {
        if (empty()) return o;
        if (o.empty()) return *this;
        return {std::min(x0, o.x0), std::min(z0, o.z0), std::max(x1, o.x1), std::max(z1, o.z1)};
    }
};
// Windows of every stage for a change in `r` (raster: geometry changed; else only areas/boxes).
struct GenWindows { GenWindow raster, filter, open, connect, erode, tiles; };
inline GenWindows genWindows(const GenConfig& c, GenWindow r, bool raster) {
    GenWindows w;
    const int32_t W = c.width, D = c.depth;
    w.raster = raster ? r : GenWindow{};
    w.filter = raster ? r.grow(1, W, D) : GenWindow{};
    w.open = raster ? r.grow(1, W, D) : r;
    w.connect = raster ? r.grow(2, W, D) : GenWindow{};
    // erosion: init looks one column out, values reach radius columns (cost >= 2 per step, capped at 2r).
    const GenWindow changed = raster ? w.connect : w.open;
    w.erode = changed.grow(1 + (c.agentRadius > 0 ? c.agentRadius + 1 : 0), W, D);
    w.tiles = w.erode.grow(1, W, D).tiles(c.tile, W, D);
    return w;
}

namespace gen_detail {
inline int64_t floorDiv(int64_t a, int64_t b) { return a >= 0 ? a / b : -((-a + b - 1) / b); }   // b > 0
inline int64_t ceilDiv(int64_t a, int64_t b) { return -floorDiv(-a, b); }
inline int64_t roundDiv(int64_t a, int64_t b) { return floorDiv(2 * a + b, 2 * b); }

// Unsigned 64 x 64 -> 128 compare helper (portable, no __int128).
struct U128 { uint64_t hi = 0, lo = 0; };
inline U128 mul128(uint64_t a, uint64_t b) {
    const uint64_t aL = a & 0xffffffffu, aH = a >> 32, bL = b & 0xffffffffu, bH = b >> 32;
    const uint64_t ll = aL * bL, lh = aL * bH, hl = aH * bL, hh = aH * bH;
    const uint64_t mid = (ll >> 32) + (lh & 0xffffffffu) + (hl & 0xffffffffu);
    return {hh + (lh >> 32) + (hl >> 32) + (mid >> 32), (ll & 0xffffffffu) | (mid << 32)};
}
inline bool le128(U128 a, U128 b) { return a.hi != b.hi ? a.hi < b.hi : a.lo <= b.lo; }

} // namespace gen_detail

inline bool validGenConfig(const GenConfig& c, std::string* err = nullptr) {
    auto fail = [&](const char* m) { if (err) *err = m; return false; };
    if (c.width <= 0 || c.depth <= 0 || c.sub < 2 || c.sub > 16 || (c.sub & 1) || int64_t(c.width) * c.sub > kGenLattice ||
        int64_t(c.depth) * c.sub > kGenLattice)
        return fail("navgen: grid exceeds the exact lattice (width * sub <= 8192, sub even 2..16)");
    if (c.cell <= Real{} || c.cellHeight <= Real{} || c.height < 1 || c.height > kGenLattice - 1) return fail("navgen: invalid cell or height");
    if (c.agentHeight < 1 || c.agentClimb < 0 || c.agentRadius < 0 || c.agentRadius > 64 || c.slopeRise < 0 || c.slopeRun < 1 ||
        c.slopeRise > 4096 || c.slopeRun > 4096)
        return fail("navgen: invalid agent");
    if (c.tile < 4 || c.tile > 1024 || c.maxSpans < 1 || c.maxSpans > kGenMaxSlots || c.contourError < 0 || c.contourError > 4096)
        return fail("navgen: invalid tile, span limit or contour error");
    GenLayout L{uint64_t(c.width), uint64_t(c.depth), c.maxSpans};
    if (L.total() >= (uint64_t(1) << 31)) return fail("navgen: field too large");
    return true;
}

// Snap triangles and boxes to the lattice. Triangles whose lattice box misses the grid are dropped; a
// triangle that reaches it but leaves the exact lattice fails. Slope test: exact integer normal compare.
inline bool snapGeometry(const GenConfig& c, const std::vector<GenTriangle>& tris, const std::vector<GenBox>& boxes, GenInput& out,
                         std::string* err = nullptr) {
    using namespace gen_detail;
    out = {};
    auto lx = [&](Real v, Real o) { return roundDiv((q16(v) - q16(o)) * c.sub, q16(c.cell)); };
    auto ly = [&](Real v) { return roundDiv(q16(v) - q16(c.originY), q16(c.cellHeight)); };
    // ratio of vertical to horizontal lattice units, reduced: hy / hx = p / q
    int64_t p = q16(c.cellHeight) * c.sub, q = q16(c.cell);
    { int64_t a = p, b = q; while (b) { const int64_t t = a % b; a = b; b = t; } p /= a; q /= a; }
    const uint64_t left = uint64_t(p) * uint64_t(p), right = uint64_t(q) * uint64_t(q);
    if (p > (int64_t(1) << 20) || q > (int64_t(1) << 20)) { if (err) *err = "navgen: cell / cellHeight ratio too fine"; return false; }
    const uint64_t L1 = left * uint64_t(c.slopeRun) * uint64_t(c.slopeRun), R1 = right * uint64_t(c.slopeRise) * uint64_t(c.slopeRise);
    const int64_t gx = int64_t(c.width) * c.sub, gz = int64_t(c.depth) * c.sub;
    for (const auto& t : tris) {
        int64_t v[3][3];
        const Vec3* P[3] = {&t.a, &t.b, &t.c};
        for (int k = 0; k < 3; ++k) { v[k][0] = lx(P[k]->x, c.originX); v[k][1] = ly(P[k]->y); v[k][2] = lx(P[k]->z, c.originZ); }
        const int64_t mnx = std::min({v[0][0], v[1][0], v[2][0]}), mxx = std::max({v[0][0], v[1][0], v[2][0]});
        const int64_t mnz = std::min({v[0][2], v[1][2], v[2][2]}), mxz = std::max({v[0][2], v[1][2], v[2][2]});
        const int64_t mny = std::min({v[0][1], v[1][1], v[2][1]}), mxy = std::max({v[0][1], v[1][1], v[2][1]});
        if (mxx < 0 || mnx > gx || mxz < 0 || mnz > gz || mxy < 0 || mny > c.height) continue;
        for (int k = 0; k < 3; ++k)
            for (int a = 0; a < 3; ++a)
                if (v[k][a] < -kGenLattice || v[k][a] > kGenLattice) { if (err) *err = "navgen: triangle leaves the exact lattice"; return false; }
        // normal: (u x w) with u = b - a, w = c - a (lattice units)
        const int64_t ux = v[1][0] - v[0][0], uy = v[1][1] - v[0][1], uz = v[1][2] - v[0][2];
        const int64_t wx = v[2][0] - v[0][0], wy = v[2][1] - v[0][1], wz = v[2][2] - v[0][2];
        const int64_t ny = uz * wx - ux * wz;               // scaled by hx^2
        const int64_t nx = uy * wz - uz * wy, nz = ux * wy - uy * wx;   // scaled by hx * hy
        uint32_t area = t.area;
        if (area != kGenNullArea) {
            // slope <= rise/run  <=>  (nx^2 + nz^2) hy^2 run^2 <= ny^2 hx^2 rise^2  (world units)
            const uint64_t hor = uint64_t(nx * nx) + uint64_t(nz * nz), ver = uint64_t(ny * ny);
            if (ny == 0 || !le128(mul128(hor, L1), mul128(ver, R1))) area = kGenNullArea;
        }
        const int32_t base = int32_t(out.verts.size());
        for (int k = 0; k < 3; ++k) out.verts.push_back({int32_t(v[k][0]), int32_t(v[k][1]), int32_t(v[k][2])});
        out.tris.push_back({base, base + 1, base + 2, int32_t(std::min<uint32_t>(area, 63))});
    }
    for (const auto& b : boxes) {
        std::array<int64_t, 6> v{lx(b.min.x, c.originX), ly(b.min.y), lx(b.min.z, c.originZ), lx(b.max.x, c.originX), ly(b.max.y), lx(b.max.z, c.originZ)};
        for (auto& x : v) x = std::clamp<int64_t>(x, -kGenLattice, kGenLattice);
        out.boxes.push_back({int32_t(v[0]), int32_t(v[1]), int32_t(v[2]), int32_t(v[3]), int32_t(v[4]), int32_t(v[5]), int32_t(std::min<uint32_t>(b.area, 63)), 0});
    }
    return true;
}

// The CPU pipeline over one word vector (layout GenLayout); its stages are written in Fledge (engine/fledge/nav_field.fdg).
// Each stage is computed anew inside its window from the previous stages; a full build is every window = whole grid.
class GenField {
public:
    GenConfig cfg;
    GenLayout L;
    std::vector<uint32_t> w;

    void reset(const GenConfig& c) {
        cfg = c;
        L = {uint64_t(c.width), uint64_t(c.depth), c.maxSpans};
        w.assign(L.total(), 0);
        for (uint64_t e = 0; e < L.E(); ++e) { w[L.enext() + e] = kGenNone; w[L.lead(0) + e] = kGenNone; }
    }
    uint32_t col(int32_t x, int32_t z) const { return uint32_t(z) * uint32_t(cfg.width) + uint32_t(x); }
    uint32_t slot(uint32_t c, uint32_t k) const { return c * uint32_t(L.K) + k; }
    uint32_t openCount(uint32_t c) const { return w[L.ocnt() + c]; }
    uint32_t oy(uint32_t s) const { return w[L.open() + s] & 0xffffu; }
    uint32_t oh(uint32_t s) const { return w[L.open() + s] >> 16; }
    uint32_t area(uint32_t s) const { return w[L.farea() + s]; }   // final (eroded) area
    uint32_t openArea(uint32_t s) const { return w[L.oarea() + s]; }
    uint32_t region(uint32_t s) const { return w[L.reg(0) + s]; }
    // False if a column has more solid spans than cfg.maxSpans.
    bool update(const GenInput& in, const GenWindows& ws) {
        const auto window = [](const GenWindow& r) { return fledge::NavWindow{r.x0, r.z0, r.x1, r.z1}; };
        const fledge::NavGrid grid{cfg.width, cfg.depth, int32_t(cfg.maxSpans), cfg.sub, cfg.height, cfg.agentHeight, cfg.agentClimb,
                                   cfg.agentRadius, cfg.tile, cfg.contourError,
                                   (cfg.filterLowHanging ? 1 : 0) | (cfg.filterLedges ? 2 : 0) | (cfg.filterLowHeight ? 4 : 0)};
        return fledge::updateNavField(w, grid, in.verts, in.tris, in.boxes,
                                      {window(ws.raster), window(ws.filter), window(ws.open), window(ws.connect), window(ws.erode), window(ws.tiles)});
    }
};

// Simplified contour of one loop (inspection, debug drawing): column-corner coordinates, voxel height.
struct GenContourVertex { int32_t x = 0, y = 0, z = 0; uint32_t neighborRegion = 0; };
struct GenContour { uint32_t region = 0, area = 0, lead = 0; std::vector<GenContourVertex> raw, simplified; };
inline std::vector<GenContour> genContours(const GenField& f) {
    std::vector<GenContour> out;
    const auto& L = f.L;
    for (uint64_t e = 0; e < L.E(); ++e) {
        if (f.w[L.enext() + e] == kGenNone || f.w[L.lead(0) + e] != e) continue;
        GenContour c;
        c.lead = uint32_t(e);
        const uint32_t s = uint32_t(e / 4);
        c.region = f.region(s);
        c.area = f.area(s);
        uint32_t x = uint32_t(e);
        do {
            GenContourVertex v{int32_t(f.w[L.evtx() + x] & 0xffffu), int32_t(f.w[L.ey() + x]), int32_t(f.w[L.evtx() + x] >> 16), f.w[L.enr() + x]};
            c.raw.push_back(v);
            if (f.w[L.ekept() + x]) c.simplified.push_back(v);
            x = f.w[L.enext() + x];
        } while (x != e);
        out.push_back(std::move(c));
    }
    return out;
}

// nav::Source over the walkable open spans of a field (heights in world units, symmetric link test).
class GenSource final {
public:
    explicit GenSource(const GenField& f) : f_(f) {}
    void spans(int32_t x, int32_t z, std::vector<Span>& out) const {
        const uint32_t c = f_.col(x, z);
        for (uint32_t k = 0; k < f_.openCount(c); ++k) {
            const uint32_t s = f_.slot(c, k);
            if (f_.area(s) == kGenNullArea) continue;
            out.push_back({f_.cfg.originY + f_.cfg.cellHeight * int64_t(f_.oy(s)), uint16_t(f_.area(s))});
        }
    }
    bool link(int32_t x0, int32_t z0, uint32_t i, int32_t x1, int32_t z1, uint32_t j) const {
        const uint32_t a = walkable(f_.col(x0, z0), i), b = walkable(f_.col(x1, z1), j);
        if (a == kGenNone || b == kGenNone) return false;
        const int32_t ya = int32_t(f_.oy(a)), yb = int32_t(f_.oy(b));
        const int32_t top = std::min(ya + int32_t(f_.oh(a)), yb + int32_t(f_.oh(b)));
        return top - std::max(ya, yb) >= f_.cfg.agentHeight && std::abs(ya - yb) <= f_.cfg.agentClimb;
    }
private:
    uint32_t walkable(uint32_t c, uint32_t i) const {
        for (uint32_t k = 0; k < f_.openCount(c); ++k) {
            const uint32_t s = f_.slot(c, k);
            if (f_.area(s) == kGenNullArea) continue;
            if (i-- == 0) return s;
        }
        return kGenNone;
    }
    const GenField& f_;
};

inline Config genMeshConfig(const GenConfig& c) {
    Config m;
    m.width = c.width; m.depth = c.depth; m.originX = c.originX; m.originZ = c.originZ; m.cell = c.cell; m.tile = c.tile; m.flat = false;
    return m;
}

struct GenTelemetry { uint32_t rasterColumns = 0, erodedColumns = 0, tiles = 0; };

// Generation + tiled rebuild. Geometry and boxes are owned here; obstacles are boxes with ids.
class NavMeshBuilder {
public:
    bool build(const GenConfig& c, std::vector<GenTriangle> tris, std::vector<GenBox> areas = {}, std::string* err = nullptr) {
        if (!validGenConfig(c, err)) return false;
        cfg_ = c; tris_ = std::move(tris); areas_ = std::move(areas); obstacles_.clear();
        if (!snap(err)) return false;
        field_.reset(c);
        const GenWindow all{0, 0, c.width - 1, c.depth - 1};
        if (!run(genWindows(c, all, true), err)) return false;
        built_ = mesh_.build(GenSource(field_), genMeshConfig(c), err);
        return built_;
    }
    // Dynamic obstacles: area boxes applied after the static ones (area 0 blocks). Rebuild on update().
    uint32_t addObstacle(const GenBox& b) { const uint32_t id = nextId_++; obstacles_.push_back({id, b}); dirtyBox(b); return id; }
    bool moveObstacle(uint32_t id, const GenBox& b) {
        for (auto& o : obstacles_) if (o.first == id) { dirtyBox(o.second); o.second = b; dirtyBox(b); return true; }
        return false;
    }
    bool removeObstacle(uint32_t id) {
        for (size_t i = 0; i < obstacles_.size(); ++i)
            if (obstacles_[i].first == id) { dirtyBox(obstacles_[i].second); obstacles_.erase(obstacles_.begin() + long(i)); return true; }
        return false;
    }
    // Geometry edit: replace the triangle list; `changed` covers the columns any old or new triangle touched.
    void setTriangles(std::vector<GenTriangle> tris, const GenWindow& changed) {
        tris_ = std::move(tris);
        const GenWindow inside = changed.grow(0, cfg_.width, cfg_.depth);
        geometryDirty_ = geometryDirty_.unite(inside);
        boxDirty_ = boxDirty_.unite(inside);
    }
    bool pending() const { return !boxDirty_.empty() || !geometryDirty_.empty(); }
    bool update(std::string* err = nullptr) {
        if (!built_ || !pending()) return true;
        if (!snap(err)) return false;
        GenWindows ws = genWindows(cfg_, geometryDirty_, true);
        const GenWindows wb = genWindows(cfg_, boxDirty_, false);
        if (geometryDirty_.empty()) ws = wb;
        else {
            ws.open = ws.open.unite(wb.open); ws.erode = ws.erode.unite(wb.erode); ws.tiles = ws.tiles.unite(wb.tiles);
        }
        if (!run(ws, err)) return false;
        const GenWindow m = ws.erode.grow(1, cfg_.width, cfg_.depth);
        mesh_.markDirty(m.x0, m.z0, m.x1, m.z1);
        geometryDirty_ = boxDirty_ = {};
        return mesh_.refresh(GenSource(field_), err);
    }
    const Mesh& mesh() const { return mesh_; }
    Mesh& mesh() { return mesh_; }
    const GenField& field() const { return field_; }
    const GenInput& input() const { return input_; }
    const GenConfig& config() const { return cfg_; }
    const GenTelemetry& telemetry() const { return tel_; }
    const GenWindows& lastWindows() const { return last_; }   // windows of the last build / update (GPU twin input)
    std::vector<GenContour> contours() const { return genContours(field_); }
    // Digest of every published stage and the mesh (incremental == fresh build).
    uint64_t digest() const { return genDigest(field_) ^ (mesh_.digest() * 0x9e3779b97f4a7c15ull); }
    static uint64_t genDigest(const GenField& f) {
        Hasher h;
        const auto& L = f.L;
        auto range = [&](uint64_t a, uint64_t n) { for (uint64_t i = 0; i < n; ++i) h.u32(f.w[a + i]); };
        range(0, L.dist(0));   // solid, open, connections, final areas
        range(L.reg(0), L.S());
        range(L.enext(), L.E());
        range(L.lead(0), L.E());
        range(L.evtx(), 4 * L.E());
        return h.value();
    }
private:
    void dirtyBox(const GenBox& b) {
        const auto cx = [&](Real v, Real o) { return int32_t(gen_detail::floorDiv(q16(v) - q16(o), q16(cfg_.cell))); };
        GenWindow r{cx(b.min.x, cfg_.originX) - 1, cx(b.min.z, cfg_.originZ) - 1, cx(b.max.x, cfg_.originX) + 1, cx(b.max.z, cfg_.originZ) + 1};
        r = r.grow(0, cfg_.width, cfg_.depth);
        r.x0 = std::max(r.x0, 0); r.z0 = std::max(r.z0, 0);
        boxDirty_ = boxDirty_.unite(r);
    }
    bool snap(std::string* err) {
        std::vector<GenBox> boxes = areas_;
        for (const auto& o : obstacles_) boxes.push_back(o.second);
        return snapGeometry(cfg_, tris_, boxes, input_, err);
    }
    bool run(const GenWindows& ws, std::string* err) {
        last_ = ws;
        if (!field_.update(input_, ws)) { if (err) *err = "navgen: too many solid spans in a column (GenConfig::maxSpans)"; return false; }
        auto cols = [](const GenWindow& w) { return w.empty() ? 0u : uint32_t((w.x1 - w.x0 + 1) * (w.z1 - w.z0 + 1)); };
        tel_.rasterColumns = cols(ws.raster);
        tel_.erodedColumns = cols(ws.erode);
        tel_.tiles = ws.tiles.empty() ? 0u : uint32_t(((ws.tiles.x1 - ws.tiles.x0) / cfg_.tile + 1) * ((ws.tiles.z1 - ws.tiles.z0) / cfg_.tile + 1));
        return true;
    }
    GenConfig cfg_;
    std::vector<GenTriangle> tris_;
    std::vector<GenBox> areas_;
    std::vector<std::pair<uint32_t, GenBox>> obstacles_;
    uint32_t nextId_ = 1;
    GenInput input_;
    GenField field_;
    Mesh mesh_;
    bool built_ = false;
    GenWindow boxDirty_, geometryDirty_;
    GenTelemetry tel_;
    GenWindows last_;
};

} // namespace nemi::nav
