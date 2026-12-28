// Navigation mesh of the NAV library (docs/nav.md): walkability source -> rectangles + portals, A* + funnel,
// tile refresh, off-mesh links. The searches and the funnel are written in Fledge (engine/fledge/nav_path.fdg).
//
// A module describes walkability as a raster of columns on the XZ plane; every column holds zero or more walkable
// spans (surfaces at a height) and the module answers whether an agent can cross between spans of orthogonal
// neighbour columns (nav::Source). The mesh merges linked spans into rectangles (never across tile borders, so a
// change rebuilds only its tiles), links rectangles through portals (with wall corners marked), searches A* over
// rectangles and pulls the corridor into an any-angle path (funnel). The map grid feeds it cells, the bots library
// feeds it spans from AABB collision; nothing here knows a game type.
//
// Deterministic: Fixed / integer math only, fixed iteration order, ties broken by ids. Pure function of the source:
// an incrementally refreshed mesh equals a mesh built from scratch (rectangles and portals are tile-local).
#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>
#include "engine/core/Fixed.h"
#include "engine/core/Hash.h"
#include "engine/fledge/NavPath.h"
#include "engine/spatial/IntegerCellRange.h"

namespace nemi::nav {

struct Span {
    Real y;               // surface height
    uint16_t area = 0;     // area class: rectangles merge only equal areas; Query::areaCost scales travel cost
};

// Borrow a concrete column source only for build/refresh. Spans are appended in
// ascending height order. The link test between neighbours must be symmetric.
template<class T>
concept Source = requires(const T& source, int32_t x, int32_t z, uint32_t i, std::vector<Span>& out) {
    { source.spans(x, z, out) } -> std::same_as<void>;
    { source.link(x, z, i, x, z, i) } -> std::same_as<bool>;
};

struct Config {
    int32_t width = 0, depth = 0;      // columns along x and z
    Real originX, originZ;            // world position of the corner of column (0, 0)
    Real cell = Real::fromInt(1);    // column size in world units
    int32_t tile = 32;                 // rectangles never cross tile borders (local rebuilds)
    bool flat = true;                  // merge only spans of equal height (false: any linked spans)
    uint32_t maxSpans = 1u << 24;      // build fails beyond this (explicit, never truncated)
    // Tile classification (0: off): a tile whose merge gives more than maxRectRatio rectangles per span is "coarse" -
    // a maze where rectangles shrink to cells and buy nothing. It keeps no rectangles; callers route through it with
    // their own solver (the map grid's composite pathing: grid A*). Pure function of the tile, so classes refresh with the tile.
    Real maxRectRatio;
};

struct TileInfo { int32_t x0 = 0, z0 = 0, w = 0, d = 0; uint32_t spans = 0, merged = 0; bool coarse = false; };

struct Rect {
    int32_t x0 = 0, z0 = 0, x1 = 0, z1 = 0;   // inclusive column bounds
    Real y;                                  // height of its first span
    uint16_t area = 0;
};

struct Portal {
    uint32_t tile = 0, rect = 0;   // the rectangle on the other side (tile, index in tile)
    uint8_t side = 0;              // 0: -x, 1: +x, 2: -z, 3: +z side of the owning rectangle
    uint8_t solid = 0;             // bit 0: wall corner at lo, bit 1: wall corner at hi
    int8_t pushLo = 0, pushHi = 0; // wall beyond that end on one side only: keep off it across the portal too
                                   // (+1: toward the far side, -1: toward the near side)
    Real fixed, lo, hi;           // the portal line: x (sides 0/1) or z (sides 2/3) = fixed, the other axis lo..hi
    Real y;                       // surface height on the far side
};

struct Query {
    Real margin = Real::fromRatio(1, 2);   // distance kept from wall corners (portals shrink, at most to their middle)
    Real yTolerance = Real::fromInt(1);    // locating points among stacked spans
    size_t maxVisits = 8192;                 // rectangles expanded by A* before giving up
    const std::vector<Real>* areaCost = nullptr;   // per area id cost multiplier (missing: 1)
    // Corridor search. false (default): A* over rectangles, entering each at the point where the straight line to the
    // goal meets the portal - fast (open areas: ~3x the grid), but now and then a longer corridor (a few % on open
    // maps). true: A* over portal points (both shrunk ends + middle) - the best corridor of those points, paths a few
    // % shorter than string-pulled grid paths at about grid speed in open areas; slow in mazes (many tiny portals).
    bool bestCorridor = false;
    // Area filter: rectangles of area a < 64 are entered only when bit a is set (agent types: e.g. no water for
    // walkers). Areas >= 64 always pass. The start and goal rectangles are not filtered.
    uint64_t areaMask = ~0ull;
};

// Off-mesh link between two points on the mesh (NAV stage 2): jump, drop, ladder, door, teleport. Ends are located
// on the mesh at query time (so links survive refreshes); a link whose end is off the mesh is unused.
struct MeshLink {
    Vec3 from, to;
    Real cost;                 // added on top of walking to `from`; 0 = straight distance from -> to
    bool bidirectional = false;
    bool enabled = true;
    uint16_t area = 0;          // filtered by Query::areaMask like rectangles
    uint32_t user = 0;          // owner id (e.g. nav-links id)
};
// A route: walk legs (funnelled points, first = where the leg starts) and link legs ({takeoff, landing}).
struct RouteLeg {
    std::vector<Vec3> points;
    uint32_t link = 0xFFFFFFFFu;   // link index for link legs
    bool reverse = false;          // two-way link crossed to -> from
    bool isLink() const { return link != 0xFFFFFFFFu; }
};
inline constexpr uint32_t kRouteViaLink = 0x80000000u;   // Route::via: link step (| link index, | 1 << 30 reversed)
struct Route {
    std::vector<RouteLeg> legs;
    std::vector<uint32_t> corridor;   // rectangles in order (a link jumps between two of them)
    std::vector<uint32_t> via;        // per corridor entry: portal index in the previous rectangle's portals, or
                                      // kRouteViaLink | link (| 1 << 30 when reversed); via[0] = kNone
    Real cost;                       // search cost (walk distances x area cost + link costs)
};

struct RefreshTelemetry {
    uint64_t revision=0,elapsedNs=0;
    size_t rebuiltTiles=0,portalTiles=0,rectangles=0;
    std::vector<uint32_t> tileIds; // bounded sample, not stable polygon identities
};
// Simple stupid funnel (string pulling through a chain of gates): gates[0] is
// the start (l == r), the last gate the goal; every gate's l / r are its left
// and right ends as seen walking through it. corners receives each funnel
// corner in order as (gate index, side 0 = left end, 1 = right end). Pure
// fixed point; the GPU twin (GpuNavFunnel.h) reproduces it bit for bit.
using FunnelGate = fledge::NavGate<Real>;
inline void funnelCorners(const std::vector<FunnelGate>& gates, std::vector<std::pair<uint32_t, uint8_t>>& corners) {
    corners.clear();
    for (uint32_t bend : fledge::navStringBends<Real>(gates)) corners.push_back({bend >> 1, uint8_t(bend & 1u)});
}

class Mesh {
public:
    static constexpr uint32_t kNone = 0xFFFFFFFFu;

    bool build(const Source auto& src, const Config& cfg, std::string* err = nullptr) {
        if (cfg.width <= 0 || cfg.depth <= 0 || cfg.tile <= 0 || cfg.tile > 1024 || cfg.cell <= Real{}) {
            if (err) *err = "navmesh: invalid size, tile or cell";
            return false;
        }
        lastRefresh_.reset();
        cfg_ = cfg;
        tw_ = (cfg.width + cfg.tile - 1) / cfg.tile;
        td_ = (cfg.depth + cfg.tile - 1) / cfg.tile;
        tiles_.assign(size_t(tw_) * size_t(td_), Tile{});
        for (int32_t tz = 0; tz < td_; ++tz)
            for (int32_t tx = 0; tx < tw_; ++tx) {
                Tile& t = tiles_[size_t(tz * tw_ + tx)];
                t.x0 = tx * cfg.tile; t.z0 = tz * cfg.tile;
                t.w = std::min(cfg.tile, cfg.width - t.x0); t.d = std::min(cfg.tile, cfg.depth - t.z0);
            }
        built_ = true;
        markAllDirty();
        return refresh(src, err);
    }
    bool built() const { return built_; }
    const Config& config() const { return cfg_; }

    // Columns whose spans or links may have changed (inclusive, clamped). Applied by the next refresh().
    void markDirty(int32_t x0, int32_t z0, int32_t x1, int32_t z1) {
        if (!built_) return;
        x0 = std::max(0, x0); z0 = std::max(0, z0); x1 = std::min(cfg_.width - 1, x1); z1 = std::min(cfg_.depth - 1, z1);
        if (x0 > x1 || z0 > z1) return;
        std::array<int64_t,2> lo{},hi{};
        if(!nemi::spatial::boundedCellRange(std::array<int64_t,2>{x0,z0},
                std::array<int64_t,2>{x1,z1},cfg_.tile,tiles_.size(),lo,hi))return;
        nemi::spatial::visitCellRange(lo,hi,[&](const auto& cell){
            tiles_[size_t(cell[1])*size_t(tw_)+size_t(cell[0])].dirty=true;
        });
        anyDirty_ = true;
    }
    void markAllDirty() { for (auto& t : tiles_) t.dirty = true; anyDirty_ = !tiles_.empty(); }
    bool dirty() const { return anyDirty_; }
    void setRefreshTelemetryEnabled(bool enabled){telemetryEnabled_=enabled;if(!enabled)lastRefresh_.reset();}
    const std::optional<RefreshTelemetry>& lastRefreshTelemetry()const noexcept{return lastRefresh_;}

    // Rebuilds dirty tiles (spans, rectangles) and the portals of every tile that can see them.
    bool refresh(const Source auto& src, std::string* err = nullptr) {
        if (!anyDirty_) return true;
        const auto started=telemetryEnabled_?std::chrono::steady_clock::now():std::chrono::steady_clock::time_point{};
        RefreshTelemetry measured;
        std::vector<uint8_t> edges(tiles_.size(), 0);
        std::vector<Span> tmp;
        for (size_t i = 0; i < tiles_.size(); ++i) {
            if (!tiles_[i].dirty) continue;
            rebuildTile(src, tiles_[i], tmp);
            if(telemetryEnabled_){++measured.rebuiltTiles;if(measured.tileIds.size()<128)measured.tileIds.push_back(uint32_t(i));}
            const int32_t tx = int32_t(i) % tw_, tz = int32_t(i) / tw_;
            // a tile's portals look one column into its 8 neighbours (corner checks): refresh all of them
            for (int32_t dz = -1; dz <= 1; ++dz)
                for (int32_t dx = -1; dx <= 1; ++dx)
                    if (tx + dx >= 0 && tz + dz >= 0 && tx + dx < tw_ && tz + dz < td_) edges[size_t((tz + dz) * tw_ + tx + dx)] = 1;
        }
        size_t spans = 0;
        for (auto& t : tiles_) spans += t.spans.size();
        if (spans > cfg_.maxSpans) {
            if (err) *err = "navmesh: span budget exceeded; use a smaller region or larger cells";
            for (auto& t : tiles_) t.dirty = true;
            return false;
        }
        for (size_t i = 0; i < tiles_.size(); ++i) {
            tiles_[i].dirty = false;
            if (edges[i]) {rebuildPortals(src, uint32_t(i));if(telemetryEnabled_)++measured.portalTiles;}
        }
        base_.assign(tiles_.size() + 1, 0);
        for (size_t i = 0; i < tiles_.size(); ++i) base_[i + 1] = base_[i] + uint32_t(tiles_[i].rects.size());
        // what the searches read: rectangles and portals one after the other
        rooms_.clear(); doors_.clear();
        for (const Tile& t : tiles_)
            for (size_t i = 0; i < t.rects.size(); ++i) {
                const Rect& r = t.rects[i];
                const int32_t id = int32_t(rooms_.size());
                rooms_.push_back({r.x0, r.z0, r.x1, r.z1, int32_t(r.area), int32_t(doors_.size())});
                for (const Portal& p : t.portals[i])
                    doors_.push_back({p.fixed, p.lo, p.hi, p.y, id, int32_t(idOf(p.tile, p.rect)), int32_t(p.side | p.solid << 2), p.pushLo, p.pushHi});
            }
        rooms_.push_back({0, 0, 0, 0, 0, int32_t(doors_.size())});
        anyDirty_ = false;
        ++revision_;
        if(telemetryEnabled_){
            measured.revision=revision_;measured.rectangles=rectCount();
            measured.elapsedNs=uint64_t(std::max<int64_t>(0,std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-started).count()));
            lastRefresh_=std::move(measured);
        }
        return true;
    }
    uint64_t revision() const { return revision_; }
    // Only after rebuilding the exact source at a deterministic snapshot
    // barrier; retain the saved revision used by persisted path cursors.
    bool restoreRebuiltRevision(uint64_t revision){
        if(!built_||anyDirty_||!revision)return false;
        revision_=revision;lastRefresh_.reset();return true;
    }
    size_t lastVisits() const { return lastVisits_; }   // rectangles the last rectangle search expanded (diagnostics)

    // Tiles (classification, statistics). merged: rectangles the merge produced (also for coarse tiles).
    size_t tileCount() const { return tiles_.size(); }
    int32_t tileSize() const { return cfg_.tile; }
    TileInfo tileInfo(size_t i) const {
        const Tile& t = tiles_[i];
        return {t.x0, t.z0, t.w, t.d, uint32_t(t.spans.size()), t.merged, t.coarse};
    }
    // Column (x, z) lies in a coarse tile (or outside the mesh).
    bool coarseAt(int32_t x, int32_t z) const { return !inside(x, z) || tiles_[tileIndex(x, z)].coarse; }

    // Rectangles: dense ids in tile order, stable until a refresh rebuilds tiles.
    size_t rectCount() const { return base_.empty() ? 0 : base_.back(); }
    uint32_t idOf(uint32_t tile, uint32_t local) const { return base_[tile] + local; }
    const Rect& rect(uint32_t id) const { auto [t, l] = split(id); return tiles_[t].rects[l]; }
    const std::vector<Portal>& portals(uint32_t id) const { auto [t, l] = split(id); return tiles_[t].portals[l]; }
    std::vector<uint32_t> neighbors(uint32_t id) const {
        std::vector<uint32_t> out;
        for (const auto& p : portals(id)) out.push_back(idOf(p.tile, p.rect));
        std::sort(out.begin(), out.end());
        out.erase(std::unique(out.begin(), out.end()), out.end());
        return out;
    }
    // World corners of a rectangle (x0, z0) - (x1, z1).
    Real worldX(int32_t col) const { return cfg_.originX + cfg_.cell * int64_t(col); }
    Real worldZ(int32_t row) const { return cfg_.originZ + cfg_.cell * int64_t(row); }

    // Rectangle under a point: its column, the span nearest in height within the tolerance.
    std::optional<uint32_t> locate(Vec3 p, Real yTolerance = Real::fromInt(1)) const {
        if (!built_ || anyDirty_ || base_.empty()) return {};
        int32_t cx=0,cz=0;
        if(!nemi::spatial::boundedOriginCell(q16(p.x),q16(cfg_.originX),q16(cfg_.cell),cfg_.width,cx)||
           !nemi::spatial::boundedOriginCell(q16(p.z),q16(cfg_.originZ),q16(cfg_.cell),cfg_.depth,cz))return {};
        const uint32_t ti = tileIndex(cx,cz);
        const Tile& t = tiles_[ti];
        const uint32_t col = uint32_t((int32_t(cz) - t.z0) * t.w + (int32_t(cx) - t.x0));
        uint32_t best = kNone;
        Real bestD = yTolerance;
        for (uint32_t s = t.colFirst[col]; s < t.colFirst[col + 1]; ++s) {
            const Real d = fxAbs(t.spans[s].y - p.y);
            if (d <= bestD && (best == kNone || d < bestD)) { best = s; bestD = d; }
        }
        if (best == kNone || t.spanRect[best] == kNone) return {};
        return idOf(ti, t.spanRect[best]);
    }

    // Any-angle path from -> to: out = from, corners..., to. corridor (optional): the rectangles crossed.
    // False: a point off the mesh, no connection, or the visit budget ran out.
    // via (optional): per corridor entry the portal index in the previous rectangle's portals (via[0] = kNone).
    bool findPath(Vec3 from, Vec3 to, const Query& q, std::vector<Vec3>& out, std::vector<uint32_t>* corridor = nullptr,
                  std::vector<uint32_t>* via = nullptr) const {
        out.clear();
        if (corridor) corridor->clear();
        if (via) via->clear();
        auto s = locate(from, q.yTolerance), g = locate(to, q.yTolerance);
        if (!s || !g) return false;
        if (*s == *g) {
            out = {from, to};
            if (corridor) corridor->push_back(*s);
            if (via) via->push_back(kNone);
            return true;
        }
        const auto answer = search(from, to, *s, *g, q, {});
        if (!q.bestCorridor) lastVisits_ = size_t(answer.visits);
        if (!answer.rooms) return false;
        takeCorridor(size_t(answer.rooms), corridor, via);
        for (const auto& stop : search_.stops) out.push_back(stop.at);
        return true;
    }

    // ---- Off-mesh links (NAV stage 2) ----
    void setLinks(std::vector<MeshLink> links) { links_ = std::move(links); }
    const std::vector<MeshLink>& links() const { return links_; }
    void setLinkEnabled(uint32_t i, bool on) { if (i < links_.size()) links_[i].enabled = on; }
    static Real linkCost(const MeshLink& l) { return l.cost > Real{} ? l.cost : (l.to - l.from).length(); }

    // Route from -> to over rectangles and off-mesh links: A* over rectangles (entry points as findPath) where a
    // rectangle holding a link's takeoff also reaches the landing rectangle (cost: walk to the takeoff x area cost +
    // link cost). The bound is the straight distance relaxed through the links (admissible with teleports). Walk legs
    // are funnelled like findPath. Without usable links it returns findPath's path as one walk leg.
    bool findRoute(Vec3 from, Vec3 to, const Query& q, Route& out) const {
        out = Route{};
        auto s = locate(from, q.yTolerance), g = locate(to, q.yTolerance);
        if (!s || !g) return false;
        std::vector<fledge::NavHop<Real>> hops;
        std::vector<uint32_t> names;   // per hop: the link, | 1 << 30 when crossed backwards
        for (uint32_t i = 0; i < links_.size(); ++i) {
            const MeshLink& l = links_[i];
            if (!l.enabled || !areaAllowed(q, l.area)) continue;
            auto a = locate(l.from, q.yTolerance), b = locate(l.to, q.yTolerance);
            if (!a || !b) continue;
            hops.push_back({l.from, l.to, linkCost(l), int32_t(*a), int32_t(*b)});
            names.push_back(i);
            if (l.bidirectional) { hops.push_back({l.to, l.from, linkCost(l), int32_t(*b), int32_t(*a)}); names.push_back(i | 1u << 30); }
        }
        if (hops.empty()) {
            std::vector<Vec3> pts;
            if (!findPath(from, to, q, pts, &out.corridor, &out.via)) return false;
            for (size_t i = 1; i < pts.size(); ++i) out.cost += (pts[i] - pts[i - 1]).xz().length();
            out.legs.push_back({std::move(pts)});
            return true;
        }
        Query byRects = q;
        byRects.bestCorridor = false;
        const auto answer = search(from, to, *s, *g, byRects, hops);
        lastVisits_ = size_t(answer.visits);
        if (!answer.rooms) return false;
        out.cost = answer.cost;
        takeCorridor(size_t(answer.rooms), &out.corridor, &out.via);
        std::vector<uint32_t> crossed;
        for (size_t i = 1; i < out.via.size(); ++i) {
            uint32_t& v = out.via[i];
            if (!(v & fledge::kNavHop)) continue;
            v = names[v & ~fledge::kNavHop];
            crossed.push_back(v);
            v |= kRouteViaLink;
        }
        for (const auto& stop : search_.stops) {
            if (size_t(stop.part) == out.legs.size()) {
                out.legs.emplace_back();
                if (stop.part & 1) {
                    const uint32_t name = crossed[size_t(stop.part / 2)];
                    out.legs.back().link = name & 0x3fffffffu;
                    out.legs.back().reverse = name >> 30 & 1u;
                }
            }
            out.legs.back().points.push_back(stop.at);
        }
        return true;
    }

    // ---- Corridor helpers (NAV stage 2c, PathCorridor.h) ----
    // Closed world bounds of a rectangle: min x, min z, max x, max z.
    std::array<Real, 4> rectBounds(uint32_t id) const {
        const Rect& r = rect(id);
        return {worldX(r.x0), worldZ(r.z0), worldX(r.x1 + 1), worldZ(r.z1 + 1)};
    }
    // Surface height of rectangle `id` at p (its span in p's column; rectangle height when p is outside it).
    Real surfaceY(uint32_t id, Vec2 p) const {
        auto [ti, local] = split(id);
        const Tile& t = tiles_[ti];
        const Rect& r = t.rects[local];
        int32_t cx = 0, cz = 0;
        if (!nemi::spatial::boundedOriginCell(q16(p.x), q16(cfg_.originX), q16(cfg_.cell), cfg_.width, cx) ||
            !nemi::spatial::boundedOriginCell(q16(p.y), q16(cfg_.originZ), q16(cfg_.cell), cfg_.depth, cz))
            return r.y;
        cx = std::clamp(cx, r.x0, r.x1); cz = std::clamp(cz, r.z0, r.z1);
        const uint32_t col = uint32_t((cz - t.z0) * t.w + (cx - t.x0));
        for (uint32_t sp = t.colFirst[col]; sp < t.colFirst[col + 1]; ++sp)
            if (t.spanRect[sp] == local) return t.spans[sp].y;
        return r.y;
    }
    // Straight walk over the surface from `from` (inside rectangle `start`) toward `to`, crossing portals.
    // reached: no wall on the way; else t = fraction where the walk leaves the last rectangle (wall).
    // visited / via: rectangles entered (start first) and the portal index used to enter each (via[0] = kNone).
    struct RayHit { bool reached = false; Real t; uint32_t rect = kNone; uint8_t side = 0; };
    RayHit raycast(uint32_t start, Vec2 from, Vec2 to, std::vector<uint32_t>* visited = nullptr, std::vector<uint32_t>* via = nullptr,
                   uint32_t maxSteps = 256) const {
        RayHit hit;
        if (visited) visited->assign(1, start);
        if (via) via->assign(1, kNone);
        const Vec2 d = to - from;
        const Real one = Real::fromInt(1);
        uint32_t cur = start;
        for (uint32_t step = 0; step < maxSteps; ++step) {
            const auto b = rectBounds(cur);
            Real tx = one, tz = one;
            uint8_t sx = 0, sz = 2;
            if (d.x > Real{}) { tx = (b[2] - from.x) / d.x; sx = 1; } else if (d.x < Real{}) { tx = (b[0] - from.x) / d.x; sx = 0; }
            if (d.y > Real{}) { tz = (b[3] - from.y) / d.y; sz = 3; } else if (d.y < Real{}) { tz = (b[1] - from.y) / d.y; sz = 2; }
            if (d.x == Real{}) tx = one + one;
            if (d.y == Real{}) tz = one + one;
            const Real te = fxMax(Real{}, fxMin(tx, tz));
            hit.rect = cur;
            if (te >= one) { hit.reached = true; hit.t = one; return hit; }
            const Vec2 e{from.x + d.x * te, from.y + d.y * te};
            uint32_t next = kNone, pi = kNone;
            for (int pass = 0; pass < 2 && next == kNone; ++pass) {
                const bool useX = pass == 0 ? tx <= tz : tx > tz;
                if (pass == 1 && tx != tz) break;   // only a corner exit tries the other side
                const uint8_t side = useX ? sx : sz;
                // the exit point is rounded; the true one lies on this side, so clamp it to the side's extent
                const Real along = side < 2 ? fxMin(b[3], fxMax(b[1], e.y)) : fxMin(b[2], fxMax(b[0], e.x));
                const auto& ps = portals(cur);
                for (uint32_t k = 0; k < ps.size(); ++k)
                    if (ps[k].side == side && ps[k].lo <= along && along <= ps[k].hi) { next = idOf(ps[k].tile, ps[k].rect); pi = k; hit.side = side; break; }
                if (next == kNone) hit.side = side;
            }
            if (next == kNone) { hit.t = te; return hit; }
            cur = next;
            if (visited) visited->push_back(cur);
            if (via) via->push_back(pi);
        }
        hit.t = Real{};
        return hit;
    }
    // Detour-style moveAlongSurface: the reachable point nearest to `to` along the walk (slides along the wall
    // rectangle it stops in). Returns the end rectangle; visited / via as raycast.
    uint32_t moveAlongSurface(uint32_t start, Vec2 from, Vec2 to, Vec2& result, std::vector<uint32_t>* visited = nullptr,
                              std::vector<uint32_t>* via = nullptr) const {
        const RayHit h = raycast(start, from, to, visited, via);
        if (h.reached) { result = to; return h.rect; }
        const auto b = rectBounds(h.rect);
        result = {fxClamp(to.x, b[0], b[2]), fxClamp(to.y, b[1], b[3])};
        return h.rect;
    }
    // Funnel over a corridor stretch: ids[0..n) with via[i] the portal index of ids[i - 1] (findPath's corridor and
    // via, or a PathCorridor leg). Same points as findPath over that corridor.
    void corridorPoints(Vec3 from, Vec3 to, const uint32_t* ids, const uint32_t* via, size_t n, Real margin, std::vector<Vec3>& out) const {
        std::vector<uint32_t> doors;
        for (size_t i = 1; i < n; ++i) doors.push_back(uint32_t(rooms_[ids[i - 1]].first) + via[i]);
        out = fledge::pullNavString<Real>(net(margin), from, to, doors, {ids, n});
    }
    // Portal of rectangle `from` that leads back into `to` across the portal `forward` of `to` (kNone: none).
    uint32_t reversePortal(uint32_t from, uint32_t to, uint32_t forward) const {
        const Portal& f = portals(to)[forward];
        const auto& ps = portals(from);
        for (uint32_t k = 0; k < ps.size(); ++k)
            if (idOf(ps[k].tile, ps[k].rect) == to && (ps[k].side ^ 1u) == f.side && ps[k].lo <= f.hi && f.lo <= ps[k].hi) return k;
        return kNone;
    }

    // Content digest (tests: incremental refresh == fresh build, determinism).
    uint64_t digest() const {
        Hasher h;
        for (const Tile& t : tiles_) {
            h.u32(uint32_t(t.rects.size())); h.u32(t.coarse);
            for (size_t i = 0; i < t.rects.size(); ++i) {
                const Rect& r = t.rects[i];
                h.i32(r.x0); h.i32(r.z0); h.i32(r.x1); h.i32(r.z1); h.fx(r.y); h.u32(r.area);
                for (const Portal& p : t.portals[i]) { h.u32(p.tile); h.u32(p.rect); h.u32(p.side); h.u32(p.solid); h.i32(p.pushLo); h.i32(p.pushHi); h.fx(p.fixed); h.fx(p.lo); h.fx(p.hi); h.fx(p.y); }
            }
        }
        return h.value();
    }

private:
    struct Tile {
        int32_t x0 = 0, z0 = 0, w = 0, d = 0;
        bool dirty = true, coarse = false;
        uint32_t merged = 0;
        std::vector<uint32_t> colFirst;    // w * d + 1, local columns row-major
        std::vector<Span> spans;
        std::vector<uint32_t> spanRect;    // per span: rectangle index in the tile (kNone: none)
        std::vector<Rect> rects;
        std::vector<std::vector<Portal>> portals;
    };
    struct ColRef { const Tile* t = nullptr; uint32_t first = 0, count = 0, tile = 0; };

    Config cfg_;
    int32_t tw_ = 0, td_ = 0;
    bool built_ = false, anyDirty_ = false;
    uint64_t revision_ = 0;
    bool telemetryEnabled_=false;
    std::optional<RefreshTelemetry> lastRefresh_;
    std::vector<Tile> tiles_;
    std::vector<uint32_t> base_;
    std::vector<fledge::NavRoom> rooms_;
    std::vector<fledge::NavDoor<Real>> doors_;
    std::vector<MeshLink> links_;
    static bool areaAllowed(const Query& q, uint16_t area) { return area >= 64 || ((q.areaMask >> area) & 1u); }
    // search scratch (derived, never part of the result)
    mutable fledge::NavSearch<Real> search_;
    mutable size_t lastVisits_ = 0;

    fledge::NavNet<Real> net(Real margin) const { return {rooms_, doors_, cfg_.originX, cfg_.originZ, cfg_.cell, margin, {}, 0}; }
    fledge::NavAnswer<Real> search(Vec3 from, Vec3 to, uint32_t s, uint32_t g, const Query& q, std::span<const fledge::NavHop<Real>> hops) const {
        auto n = net(q.margin);
        if (q.areaCost) n.prices = *q.areaCost;
        n.areas = q.areaMask;
        return fledge::findNavPath<Real>(n, from, to, s, g, hops, q.maxVisits, q.bestCorridor, search_);
    }
    void takeCorridor(size_t count, std::vector<uint32_t>* corridor, std::vector<uint32_t>* via) const {
        const auto end = std::ptrdiff_t(count);
        if (corridor) corridor->assign(search_.row.begin(), search_.row.begin() + end);
        if (via) via->assign(search_.ways.begin(), search_.ways.begin() + end);
    }

    std::pair<uint32_t, uint32_t> split(uint32_t id) const {
        const uint32_t t = uint32_t(std::upper_bound(base_.begin(), base_.end(), id) - base_.begin()) - 1;
        return {t, id - base_[t]};
    }
    uint32_t tileIndex(int32_t x, int32_t z) const { return uint32_t((z / cfg_.tile) * tw_ + x / cfg_.tile); }
    bool inside(int32_t x, int32_t z) const { return x >= 0 && z >= 0 && x < cfg_.width && z < cfg_.depth; }
    ColRef column(int32_t x, int32_t z) const {
        ColRef c;
        if (!inside(x, z)) return c;
        c.tile = tileIndex(x, z);
        c.t = &tiles_[c.tile];
        const uint32_t col = uint32_t((z - c.t->z0) * c.t->w + (x - c.t->x0));
        c.first = c.t->colFirst[col];
        c.count = c.t->colFirst[col + 1] - c.first;
        return c;
    }
    bool mergeable(const Span& a, const Span& b) const { return a.area == b.area && (!cfg_.flat || a.y == b.y); }

    void rebuildTile(const Source auto& src, Tile& t, std::vector<Span>& tmp) {
        t.colFirst.assign(size_t(t.w) * size_t(t.d) + 1, 0);
        t.spans.clear();
        for (int32_t lz = 0; lz < t.d; ++lz)
            for (int32_t lx = 0; lx < t.w; ++lx) {
                tmp.clear();
                src.spans(t.x0 + lx, t.z0 + lz, tmp);
                t.colFirst[size_t(lz * t.w + lx)] = uint32_t(t.spans.size());
                t.spans.insert(t.spans.end(), tmp.begin(), tmp.end());
            }
        t.colFirst.back() = uint32_t(t.spans.size());
        t.spanRect.assign(t.spans.size(), kNone);
        t.rects.clear();
        auto col = [&](int32_t lx, int32_t lz) { return uint32_t(lz * t.w + lx); };
        auto local = [&](uint32_t span, uint32_t c) { return span - t.colFirst[c]; };
        std::vector<uint32_t> row, next;
        for (int32_t lz = 0; lz < t.d; ++lz)
            for (int32_t lx = 0; lx < t.w; ++lx) {
                const uint32_t c0 = col(lx, lz);
                for (uint32_t s = t.colFirst[c0]; s < t.colFirst[c0 + 1]; ++s) {
                    if (t.spanRect[s] != kNone) continue;
                    // grow along +x
                    row.assign(1, s);
                    for (int32_t cx = lx + 1; cx < t.w; ++cx) {
                        const uint32_t pc = col(cx - 1, lz), cc = col(cx, lz);
                        uint32_t pick = kNone;
                        for (uint32_t u = t.colFirst[cc]; u < t.colFirst[cc + 1] && pick == kNone; ++u)
                            if (t.spanRect[u] == kNone && mergeable(t.spans[s], t.spans[u]) &&
                                src.link(t.x0 + cx - 1, t.z0 + lz, local(row.back(), pc), t.x0 + cx, t.z0 + lz, local(u, cc))) pick = u;
                        if (pick == kNone) break;
                        row.push_back(pick);
                    }
                    const uint32_t id = uint32_t(t.rects.size());
                    for (uint32_t u : row) t.spanRect[u] = id;
                    int32_t lz1 = lz;
                    // grow along +z while a whole linked row exists
                    for (int32_t nz = lz + 1; nz < t.d; ++nz) {
                        next.clear();
                        bool ok = true;
                        for (size_t k = 0; k < row.size() && ok; ++k) {
                            const int32_t cx = lx + int32_t(k);
                            const uint32_t above = col(cx, nz - 1), cc = col(cx, nz);
                            uint32_t pick = kNone;
                            for (uint32_t u = t.colFirst[cc]; u < t.colFirst[cc + 1] && pick == kNone; ++u) {
                                if (t.spanRect[u] != kNone || !mergeable(t.spans[s], t.spans[u])) continue;
                                if (!src.link(t.x0 + cx, t.z0 + nz - 1, local(row[k], above), t.x0 + cx, t.z0 + nz, local(u, cc))) continue;
                                if (k > 0 && !src.link(t.x0 + cx - 1, t.z0 + nz, local(next.back(), col(cx - 1, nz)), t.x0 + cx, t.z0 + nz, local(u, cc))) continue;
                                pick = u;
                            }
                            if (pick == kNone) ok = false;
                            else next.push_back(pick);
                        }
                        if (!ok) break;
                        for (uint32_t u : next) t.spanRect[u] = id;
                        row.swap(next);
                        lz1 = nz;
                    }
                    t.rects.push_back({t.x0 + lx, t.z0 + lz, t.x0 + lx + int32_t(row.size()) - 1, t.z0 + lz1, t.spans[s].y, t.spans[s].area});
                }
            }
        t.merged = uint32_t(t.rects.size());
        t.coarse = cfg_.maxRectRatio > Real{} && !t.spans.empty() &&
                   int64_t(t.rects.size()) * kQ16One > q16(cfg_.maxRectRatio) * int64_t(t.spans.size());
        if (t.coarse) { t.rects.clear(); std::fill(t.spanRect.begin(), t.spanRect.end(), kNone); }
        t.portals.assign(t.rects.size(), {});
    }

    // Span of rectangle `rect` (tile-local index) in column (x, z) of that tile, as a column-local index.
    uint32_t spanOf(const ColRef& c, uint32_t rect) const {
        for (uint32_t i = 0; i < c.count; ++i) if (c.t->spanRect[c.first + i] == rect) return i;
        return kNone;
    }
    // The corner between (near, far) and their neighbours one step along (dx, dz): open (no wall touches it), or
    // solid with the side(s) that continue: push +1 = only the far side continues, -1 = only the near side.
    bool openCorner(const Source auto& src, int32_t nx, int32_t nz, uint32_t ni, int32_t fx, int32_t fz, uint32_t fi, int32_t dx, int32_t dz, int8_t& push) const {
        push = 0;
        const ColRef a = column(nx + dx, nz + dz), b = column(fx + dx, fz + dz);
        bool nearOpen = false, farOpen = false;
        for (uint32_t i = 0; a.t && i < a.count; ++i) {
            if (!src.link(nx, nz, ni, nx + dx, nz + dz, i)) continue;
            nearOpen = true;
            for (uint32_t j = 0; b.t && j < b.count; ++j)
                if (src.link(fx, fz, fi, fx + dx, fz + dz, j) && src.link(nx + dx, nz + dz, i, fx + dx, fz + dz, j)) return true;
        }
        for (uint32_t j = 0; b.t && j < b.count && !farOpen; ++j) farOpen = src.link(fx, fz, fi, fx + dx, fz + dz, j);
        push = int8_t(nearOpen == farOpen ? 0 : farOpen ? 1 : -1);
        return false;
    }

    void rebuildPortals(const Source auto& src, uint32_t ti) {
        Tile& t = tiles_[ti];
        for (uint32_t ri = 0; ri < t.rects.size(); ++ri) {
            const Rect r = t.rects[ri];
            auto& out = t.portals[ri];
            out.clear();
            for (uint8_t side = 0; side < 4; ++side) {
                const bool alongZ = side < 2;
                const int32_t k0 = alongZ ? r.z0 : r.x0, k1 = alongZ ? r.z1 : r.x1;
                const int32_t ax = alongZ ? 0 : 1, az = alongZ ? 1 : 0;   // step along the side
                auto nearXZ = [&](int32_t k, int32_t& x, int32_t& z) {
                    x = alongZ ? (side == 0 ? r.x0 : r.x1) : k;
                    z = alongZ ? k : (side == 2 ? r.z0 : r.z1);
                };
                const int32_t ox = side == 0 ? -1 : side == 1 ? 1 : 0, oz = side == 2 ? -1 : side == 3 ? 1 : 0;
                struct Hit { uint32_t tile = kNone, rect = kNone, ni = kNone, fi = kNone; Real y; };
                std::vector<Hit> hits(size_t(k1 - k0 + 1));
                for (int32_t k = k0; k <= k1; ++k) {
                    int32_t x, z;
                    nearXZ(k, x, z);
                    const ColRef nc = column(x, z), fc = column(x + ox, z + oz);
                    if (!fc.t) continue;
                    const uint32_t ni = spanOf(nc, ri);
                    if (ni == kNone) continue;
                    const Real ny = nc.t->spans[nc.first + ni].y;
                    Hit best;
                    Real bestD;
                    for (uint32_t j = 0; j < fc.count; ++j) {
                        const uint32_t fr = fc.t->spanRect[fc.first + j];
                        if (fr == kNone || !src.link(x, z, ni, x + ox, z + oz, j)) continue;
                        const Real d = fxAbs(fc.t->spans[fc.first + j].y - ny);
                        if (best.rect == kNone || d < bestD) { best = {fc.tile, fr, ni, j, fc.t->spans[fc.first + j].y}; bestD = d; }
                    }
                    hits[size_t(k - k0)] = best;
                }
                for (int32_t k = k0; k <= k1;) {
                    const Hit h = hits[size_t(k - k0)];
                    if (h.rect == kNone) { ++k; continue; }
                    int32_t e = k;
                    while (e + 1 <= k1 && hits[size_t(e + 1 - k0)].tile == h.tile && hits[size_t(e + 1 - k0)].rect == h.rect) ++e;
                    Portal p;
                    p.tile = h.tile; p.rect = h.rect; p.side = side; p.y = h.y;
                    if (alongZ) { p.fixed = worldX(side == 0 ? r.x0 : r.x1 + 1); p.lo = worldZ(k); p.hi = worldZ(e + 1); }
                    else { p.fixed = worldZ(side == 2 ? r.z0 : r.z1 + 1); p.lo = worldX(k); p.hi = worldX(e + 1); }
                    int32_t x, z;
                    nearXZ(k, x, z);
                    if (!openCorner(src, x, z, h.ni, x + ox, z + oz, h.fi, -ax, -az, p.pushLo)) p.solid |= 1;
                    const Hit he = hits[size_t(e - k0)];
                    nearXZ(e, x, z);
                    if (!openCorner(src, x, z, he.ni, x + ox, z + oz, he.fi, ax, az, p.pushHi)) p.solid |= 2;
                    out.push_back(p);
                    k = e + 1;
                }
            }
        }
    }
};

} // namespace nemi::nav
