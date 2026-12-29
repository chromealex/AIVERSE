// Vision / fog of war (docs/terrain.md § Vision, docs/planets.md §3). Every 5 ticks: cells lit last pass fall back
// to "explored", then every unit lights the cells it sees for its owner and the allies sharing vision.
//
// The result is defined by the brute-force reference (visionFlatRef / visionSphereRef below: every unit marches a
// line of sight to every cell of its disk, every pass). The fast path computes exactly the same cells, in the same
// order (visibleCells is saved), with derived caches that never enter the hashed / saved state:
// - per unit: the list of cells it sees, kept while its inputs stay the same (flat: cell, sight, type; planets: exact
//   position, sight, type) and no cell it read changed (16 x 16 cell tiles marked dirty when a ground / occluder /
//   cliff level / dig cell changes). Replaying a list = the reference's see() calls in the reference's order. On planets
//   the reference skips cells the owner already sees this pass before testing them; replay applies the same skip,
//   so the outcome is identical (non-visible cells never call see()). Planet units build their list on the second
//   pass at the same position (a moving unit takes the reference path: the skip makes one-off passes cheaper).
// - flat ground / occluder heights (GameState::visionBase / visionOcc) are updated incrementally from the cells whose
//   corners, levels, dig state or blockers changed instead of being rebuilt over the whole map every pass.
// Flat heights, their changes and the cells of a viewer: engine/fledge/fog_sight.fdg.
// - planets: cell centres cached per cell, distance tests on squared lengths (exact equivalent of the sqrt compare).
// The cache is tied to a GameState by a token: a snapshot restore, a loaded save or another simulation starts it
// over (full rebuild), so rollback / load can never see stale entries.
#include "Internal.h"
#include "engine/fledge/FogSight.h"
#include "engine/fledge/PlanetSight.h"
#include "engine/core/WorkerPool.h"
#include "engine/core/FixedMath.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace nemi::game {
using namespace detail;

struct VisionCache {
    static constexpr int kTile = 16;
    uint64_t token = 0;
    int W = 0, H = 0, TW = 0, TH = 0;
    bool sphere = false;
    std::vector<uint8_t> dirty;          // per tile, this pass
    std::vector<int32_t> dirtyList;
    // inputs of the last pass (flat)
    std::vector<int16_t> corner;
    std::vector<int8_t> level;
    std::vector<uint8_t> dig;
    std::vector<int64_t> raises, raisesNew;   // flat blockers, pairs: cell, height in 1/64
    // planets
    std::vector<int32_t> standCells, standCellsNew;     // blockers: cells and heights
    std::vector<Real> standHighs, standHighsNew;
    std::vector<Real> walls, places, squares;           // what stands on cells; found when needed: where cells are, how far their top is
    struct Entry {
        uint8_t state = 0;               // 0 none, 1 key known (planets: seen once), 2 cells valid
        uint16_t type = 0;
        int32_t cx = 0, cy = 0, r = 0;   // flat key
        Vec3 pos{};                      // planet key
        Real sight{};
        int32_t tx0 = 0, ty0 = 0, tx1 = -1, ty1 = -1;   // flat: tiles read
        std::vector<int32_t> cells;      // cells seen, in the reference's order
        std::vector<int32_t> tiles;      // planets: tiles read
    };
    Pool<Entry> entries;                 // detached observer rows, invalidated with the cache token

    void reset(int w, int h, bool sph) {
        W = w; H = h; sphere = sph;
        TW = (w + kTile - 1) / kTile; TH = (h + kTile - 1) / kTile;
        dirty.assign(size_t(TW) * size_t(TH), 0); dirtyList.clear();
        entries.clear(); raises.clear(); standCells.clear(); standHighs.clear();
        corner.clear(); level.clear(); dig.clear(); walls.clear(); places.clear(); squares.clear();
    }
    void clearDirty() { for (int32_t t : dirtyList) dirty[size_t(t)] = 0; dirtyList.clear(); }
    Entry& entry(Entity e) {
        if (entries.hasEntity(e)) return entries.get(e.index);
        entries.remove(e.index); // drop both the old handle and its cell/tile lists
        return entries.emplace(e);
    }
    template<class Invalidate>
    void invalidateDirty(const World& world, Invalidate invalidate) {
        if (dirtyList.empty()) return;
        // Walk backwards so swap removal only moves rows already checked.
        for (size_t i = entries.size(); i-- > 0;) {
            const Entity observer = entries.entityAt(i);
            if (!world.alive(observer)) { entries.remove(observer.index); continue; }
            auto& en = entries.dataAt(i);
            if (en.state == 2) invalidate(en);
        }
    }
};

namespace {
std::atomic<uint64_t> gVisionToken{0};
int visionDebugMode() {   // NEMI_VISION=ref: reference only, NEMI_VISION=check: both, abort on a difference
    static const int m = [] { const char* v = std::getenv("NEMI_VISION"); return !v ? 0 : std::strcmp(v, "ref") == 0 ? 1 : std::strcmp(v, "check") == 0 ? 2 : 0; }();
    return m;
}
} // namespace

void GameCore::setVisionReference(bool on) { visionRef_ = on; }

// Keep the cached and reference implementations local. Both use the same
// effective sight query (tech, effects, scripts and progression).
namespace {
void visionFlatFast(Simulation& sim, const Rules& rules, const GameCore& queries);
void visionSphereFast(Simulation& sim, const Rules& rules, const GameCore& queries);
void visionFlatRef(Simulation& sim, const Rules& rules, const GameCore& queries);
void visionSphereRef(Simulation& sim, const Rules& rules, const GameCore& queries);

void visionPass(Simulation& sim, const Rules& rules, const GameCore& queries) {
    GameState& gs = *sim.world().resource<GameState>();
    if (gs.fogMode == uint8_t(FogMode::None)) return;   // everything stays visible
    const size_t np = game::sideCount<game::SideVision>(sim.world());
    // visible -> explored: only the cells lit last time (a whole-map sweep is too slow on 1024x1024 maps)
    if (sideCount<SideVisibleCells>(sim.world()) != np) {
        if (np) assignSides<SideVisibleCells>(sim.world(), SideVisibleCells{}); else clearSides<SideVisibleCells>(sim.world());
    }
    for (size_t p = 1; p < np; ++p) {
        for (int32_t i : game::sideOf<game::SideVisibleCells>(sim.world(), p).cells) game::sideOf<game::SideVision>(sim.world(), p).cells[size_t(i)] = 1;
        game::sideOf<game::SideVisibleCells>(sim.world(), p).cells.clear();
    }
    const int dbg = queries.visionReference() ? 1 : visionDebugMode();
    if (dbg == 1) { if (gs.grid.surf) visionSphereRef(sim, rules, queries); else visionFlatRef(sim, rules, queries); return; }
    if (dbg == 2) {   // check: fast, then the reference from the same start; any difference aborts
        World& vw = sim.world();
        const auto vis0 = gatherSides(vw, &SideVision::cells); const auto cells0 = gatherSides(vw, &SideVisibleCells::cells);
        const auto base0 = gs.visionBase, occ0 = gs.visionOcc;
        if (gs.grid.surf) visionSphereFast(sim, rules, queries); else visionFlatFast(sim, rules, queries);
        const auto vis1 = gatherSides(vw, &SideVision::cells); const auto cells1 = gatherSides(vw, &SideVisibleCells::cells);
        const auto base1 = gs.visionBase, occ1 = gs.visionOcc;
        const uint64_t tok = gs.visionToken;
        { auto v = vis0; auto c = cells0; scatterSides(vw, std::move(v), &SideVision::cells); scatterSides(vw, std::move(c), &SideVisibleCells::cells); }
        gs.visionBase = base0; gs.visionOcc = occ0;
        if (gs.grid.surf) visionSphereRef(sim, rules, queries); else visionFlatRef(sim, rules, queries);
        gs.visionToken = tok;
        const auto visRef = gatherSides(vw, &SideVision::cells); const auto cellsRef = gatherSides(vw, &SideVisibleCells::cells);
        if (visRef != vis1 || cellsRef != cells1 || gs.visionBase != base1 || gs.visionOcc != occ1) {
            std::fprintf(stderr, "vision check: fast != reference at tick %u (vision %d, cells %d, base %d, occ %d)\n", sim.tick(),
                         int(visRef != vis1), int(cellsRef != cells1), int(gs.visionBase != base1), int(gs.visionOcc != occ1));
            std::abort();
        }
        return;
    }
    if (gs.grid.surf) visionSphereFast(sim, rules, queries); else visionFlatFast(sim, rules, queries);
}

// ----------------------------------------------------------------- flat maps

// Heights in corner-sum units (4 corners of 1/16 = 1/64 units) so the ray test stays integer.
int64_t sumUnits(Real v) { return (q16(v) * 64) >> kQ16FracBits; }

// Dynamic blockers of this pass (types with vision.blocks, smoke areas, grid fields), pairs: cell, height.
void flatBlockers(Simulation& sim, const Rules& rules, const MapGrid& g, std::vector<int64_t>& out) {
    World& w = sim.world();
    auto raise = [&](int x, int y, int64_t h) { if (x >= 0 && y >= 0 && x < g.w && y < g.h) out.insert(out.end(), {int64_t(y) * g.w + x, h}); };
    w.each<Unit, Transform>([&](Entity, Unit& u, Transform& tr) {
        const UnitType& t = rules.types[u.type];
        if (t.visionBlock <= Real{} || u.hp <= Real{}) return;
        const int64_t h = sumUnits(t.visionBlock);
        if (t.structure) {
            const Real half = Real::fromRatio(1, 2);
            const int x0 = int((tr.pos.x - Real::fromInt(t.footprintW) / 2 + half).floorInt()), y0 = int((tr.pos.z - Real::fromInt(t.footprintH) / 2 + half).floorInt());
            for (int y = 0; y < t.footprintH; ++y) for (int x = 0; x < t.footprintW; ++x) raise(x0 + x, y0 + y, h);
        } else {
            raise(int(tr.pos.x.floorInt()), int(tr.pos.z.floorInt()), h);
        }
    });
    if (rules.advancedEffects)
        w.each<Area, Transform>([&](Entity, Area& a, Transform& tr) {
            if (a.effList < 0 || sim.tick() < a.fireAt) return;
            const EffectDef& ef = rules.payloads[size_t(a.effList)][size_t(a.effIndex)];
            if (ef.delivery.blocksVision <= Real{}) return;
            const int64_t h = sumUnits(ef.delivery.blocksVision);
            const int rr = int(a.radius.floorInt()), cx = int(tr.pos.x.floorInt()), cy = int(tr.pos.z.floorInt());
            for (int y = cy - rr; y <= cy + rr; ++y)
                for (int x = cx - rr; x <= cx + rr; ++x)
                    if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= rr * rr) raise(x, y, h);
        });
    if (const GridFieldsData* gfd = gridFieldsData(sim.world()); gfd && gfd->blocksVision) gridFieldVisionBlockers(sim, raise);   // grid fields (smoke, walls of fire)
}

fledge::SightMap sightMap(const MapGrid& g, const Rules& rules, bool useDig, const std::vector<int64_t>& stands) {
    fledge::SightMap m{.w = g.w, .h = g.h, .level = g.level, .step = sumUnits(rules.levelHeight), .rock = sumUnits(rules.fog.rockHeight), .stands = stands};
    if (g.hf) m.corner = g.corner;
    if (useDig) m.dig = g.dig;
    return m;
}

void visionFlatFast(Simulation& sim, const Rules& rules, const GameCore& queries) {
    World& w = sim.world();
    GameState& gs = *sim.world().resource<GameState>();
    const MapGrid& g = gs.grid;
    const int W = g.w, H = g.h;
    const size_t n = size_t(W) * size_t(H);
    const size_t np = game::sideCount<game::SideVision>(w);
    std::vector<std::vector<uint8_t>> sharers(np);
    for (size_t p = 1; p < np; ++p) for (size_t q = 1; q < np; ++q) if (q == p || (rules.fog.shareAllies && sim.allied(uint8_t(p), uint8_t(q)))) sharers[p].push_back(uint8_t(q));
    const bool cliffs = rules.heights.blockVision;
    const bool los = g.hf && cliffs;
    const int64_t eyeUp = sumUnits(rules.terrain.eyeHeight), targetUp = sumUnits(rules.terrain.targetHeight);
    auto see = [&](uint8_t owner, size_t i) {
        for (uint8_t q : sharers[owner]) {
            uint8_t& v = game::sideOf<game::SideVision>(w, q).cells[i];
            if (v != 2) { v = 2; game::sideOf<game::SideVisibleCells>(w, q).cells.push_back(int32_t(i)); }
        }
    };
    const bool losAll = los || rules.fog.lineOfSight || (gridFieldsData(sim.world()) && gridFieldsData(sim.world())->blocksVision);   // grid fields can block sight
    VisionScratch* scratch = sim.world().resource<VisionScratch>();
    if (!scratch) scratch = &sim.world().setResource<VisionScratch>();
    if (!scratch->cache) scratch->cache = std::make_shared<VisionCache>();
    VisionCache& vc = *scratch->cache;
    const int e2 = rules.fog.ellipse * rules.fog.ellipse;
    std::vector<int64_t>& base = gs.visionBase;
    std::vector<int64_t>& occ = gs.visionOcc;
    const bool useDig = losAll && sumUnits(rules.fog.rockHeight) > 0 && g.dig.size() == n;
    const bool fresh = gs.visionToken == 0 || gs.visionToken != vc.token || vc.sphere || vc.W != W || vc.H != H ||
                       vc.level.size() != g.level.size() || (losAll && (base.size() != n || occ.size() != n || vc.dig.size() != (useDig ? n : 0) ||
                                                                         vc.corner.size() != (g.hf ? g.corner.size() : 0)));
    vc.raisesNew.clear();
    if (losAll) flatBlockers(sim, rules, g, vc.raisesNew);
    const fledge::SightMap map = sightMap(g, rules, useDig, vc.raisesNew);
    if (fresh) {
        vc.reset(W, H, false);
        vc.level = g.level;
        if (losAll) {
            if (g.hf) vc.corner = g.corner;
            if (useDig) vc.dig = g.dig;
            base.resize(n);
            occ.resize(n);
            fledge::sightBuild(map, {base, occ});
        }
    } else {
        vc.clearDirty();
        vc.dirtyList = fledge::sightRenew(map, losAll, {vc.corner, vc.level, vc.dig, vc.raises}, {base, occ}, vc.dirty);
        vc.invalidateDirty(w, [&](VisionCache::Entry& en) {
            bool hit = false;
            for (int ty = en.ty0; ty <= en.ty1 && !hit; ++ty)
                for (int tx = en.tx0; tx <= en.tx1 && !hit; ++tx) hit = vc.dirty[size_t(ty * vc.TW + tx)] != 0;
            if (hit) en.state = 1;
        });
    }
    std::swap(vc.raises, vc.raisesNew);
    vc.token = gs.visionToken = ++gVisionToken;

    struct Row { Entity unit; VisionCache::Entry* entry; uint8_t owner; };
    std::vector<Row> rows;
    std::vector<size_t> staleRows;
    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& tr) {
        if (o.player == 0 || o.player >= np || (u.flags & kUnitOffMap)) return;
        const int r = int(queries.stat(sim, e, Stat::Sight).toInt());
        int cx, cy; g.cellXY(tr.pos, cx, cy);
        VisionCache::Entry& en = vc.entry(e);
        const bool stale = !(en.state == 2 && en.cx == cx && en.cy == cy && en.r == r && en.type == u.type);
        if (stale) {
            en.cx = cx; en.cy = cy; en.r = r; en.type = u.type; en.state = 2;
            staleRows.push_back(rows.size());
        }
        rows.push_back({e, nullptr, o.player});
    });
    // The lists of the units that moved: one row each, from terrain nobody writes here.
    for (Row& row : rows) row.entry = &vc.entries.get(row.unit.index);
    WorkerPool* const pool = sim.workers();
    forRanges(staleRows.size() >= 16 ? pool : nullptr, staleRows.size(), 8, [&](size_t from, size_t to) {
        for (size_t si = from; si < to; ++si) {
            VisionCache::Entry& en = *rows[staleRows[si]].entry;
            const UnitType& t = rules.types[en.type];
            const int cx = en.cx, cy = en.cy, r = en.r;
            const int rr = std::max(r, 0) + 1;   // tiles of every cell read (eye, targets, samples)
            en.tx0 = std::clamp(cx - rr, 0, W - 1) / VisionCache::kTile; en.tx1 = std::clamp(cx + rr, 0, W - 1) / VisionCache::kTile;
            en.ty0 = std::clamp(cy - rr, 0, H - 1) / VisionCache::kTile; en.ty1 = std::clamp(cy + rr, 0, H - 1) / VisionCache::kTile;
            const bool air = (t.layer & kLayerAir) != 0;
            if (losAll && !air && !t.seesOver && g.inside(cx, cy)) {
                const int64_t eye = base[size_t(cy * W + cx)] + eyeUp + sumUnits(t.eyeHeight);
                en.cells = fledge::sightSeen(occ, base, W, H, {cx, cy, r, eye}, e2, targetUp);
            } else {
                // eyes on a ramp count as the lower level; air units see over cliffs
                const int eye = air || !cliffs ? 127 : g.levelAt(cx, cy);
                en.cells = fledge::sightBelow(g.level, W, H, {cx, cy, r, eye}, e2);
            }
        }
    });
    // Every side marks its own map, in unit order as one thread would.
    std::vector<std::pair<SideVision*, SideVisibleCells*>> sides(np);
    for (size_t q = 1; q < np; ++q) sides[q] = {&game::sideOf<game::SideVision>(w, q), &game::sideOf<game::SideVisibleCells>(w, q)};
    forRanges(rows.size() >= 64 ? pool : nullptr, np, 1, [&](size_t from, size_t to) {
        for (size_t q = std::max<size_t>(from, 1); q < to; ++q) {
            uint8_t* const cells = sides[q].first->cells.data();
            std::vector<int32_t>& lit = sides[q].second->cells;
            for (const Row& row : rows) {
                const auto& seenBy = sharers[row.owner];
                if (std::find(seenBy.begin(), seenBy.end(), uint8_t(q)) == seenBy.end()) continue;
                for (int32_t i : row.entry->cells) if (cells[i] != 2) { cells[i] = 2; lit.push_back(i); }
            }
        }
    });
    if (rules.advancedEffects)  // reveal areas (spy, scouting flares)
        w.each<Area, Owner, Transform>([&](Entity, Area& a, Owner& o, Transform& tr) {
            if (o.player == 0 || o.player >= np || a.effList < 0) return;
            const EffectDef& e = rules.payloads[size_t(a.effList)][size_t(a.effIndex)];
            Real sight = e.delivery.sight > Real{} ? e.delivery.sight : e.kind == EffectKind::Reveal ? a.radius : Real{};
            if (sight <= Real{} || sim.tick() < a.fireAt) return;
            int r = int(sight.floorInt());
            int cx, cy; g.cellXY(tr.pos, cx, cy);
            for (int y = std::max(0, cy - r); y <= std::min(H - 1, cy + r); ++y)
                for (int x = std::max(0, cx - r); x <= std::min(W - 1, cx + r); ++x)
                    if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r)
                        see(o.player, size_t(y * W + x));
        });
    if (gridFieldsData(sim.world()))   // grid fields with a reveal effect (creep sight, burning cells light up)
        gridFieldReveal(sim, [&](uint8_t p, size_t i) { if (p < np) see(p, i); });
}

// ----------------------------------------------------------------- planets

// Dynamic blockers of this pass: structures with vision.blocks over their footprint (or their cell).
void planetBlockers(World& w, const Rules& rules, const MapGrid& g, std::vector<int32_t>& cells, std::vector<Real>& highs) {
    auto raise = [&](int c, Real high) { cells.push_back(c); highs.push_back(high); };
    w.each<Unit, Transform>([&](Entity e, Unit& u, Transform& tr) {
        const UnitType& t = rules.types[u.type];
        if (t.visionBlock <= Real{} || u.hp <= Real{}) return;
        if (auto* f = w.tryGet<Footprint>(e); f && f->x >= 0) {
            for (int y = 0; y < f->h; ++y) for (int x = 0; x < f->w; ++x) raise((f->y + y) * g.w + f->x + x, t.visionBlock);
        } else if (const int c = g.cellOf(tr.pos); c >= 0) raise(c, t.visionBlock);
    });
}

fledge::SightGlobe sightGlobe(const Surface& S, int body, std::span<const Real> walls, std::span<Real> places, std::span<Real> squares) {
    const BodyDef& b = S.bodies[size_t(body)];
    return {.w = S.W, .base = b.rowBase, .side = b.faceSize, .edges = S.cubeOf(body).edges(),
            .corner = std::span(S.corners).subspan(b.cornerBase, size_t(6) * size_t(b.faceSize + 1) * size_t(b.faceSize + 1)),
            .middle = Surface::anchor(body).x, .radius = b.radius, .size = S.cellSize(body), .ways = {&S.tab->dir.data()->x, S.tab->dir.size() * 3},
            .places = places, .squares = squares, .walls = walls};
}

void visionSphereFast(Simulation& sim, const Rules& rules, const GameCore& queries) {
    World& w = sim.world();
    GameState& gs = *sim.world().resource<GameState>();
    const MapGrid& g = gs.grid;
    const Surface& S = *gs.grid.surf;
    const size_t np = game::sideCount<game::SideVision>(w);
    const size_t n = g.flags.size();
    std::vector<std::vector<uint8_t>> sharers(np);
    for (size_t p = 1; p < np; ++p) for (size_t q = 1; q < np; ++q) if (q == p || (rules.fog.shareAllies && sim.allied(uint8_t(p), uint8_t(q)))) sharers[p].push_back(uint8_t(q));
    auto see = [&](uint8_t owner, std::span<const int32_t> cells) {
        for (uint8_t q : sharers[owner]) {
            uint8_t* const seen = game::sideOf<game::SideVision>(w, q).cells.data();
            std::vector<int32_t>& lit = game::sideOf<game::SideVisibleCells>(w, q).cells;
            for (const int32_t c : cells) if (seen[c] != 2) { seen[c] = 2; lit.push_back(c); }
        }
    };
    const bool los = (g.hf && rules.heights.blockVision) || rules.fog.lineOfSight;
    VisionScratch* scratch = sim.world().resource<VisionScratch>();
    if (!scratch) scratch = &sim.world().setResource<VisionScratch>();
    if (!scratch->cache) scratch->cache = std::make_shared<VisionCache>();
    VisionCache& vc = *scratch->cache;
    const Real rock = rules.fog.rockHeight;
    const bool useDig = los && rock > Real{};
    const bool fresh = gs.visionToken == 0 || gs.visionToken != vc.token || !vc.sphere || vc.W != g.w || vc.H != g.h ||
                       vc.places.size() != n * 3 || (los && (vc.walls.size() != n || vc.dig.size() != (useDig ? g.dig.size() : 0)));
    vc.standCellsNew.clear();
    vc.standHighsNew.clear();
    if (los) planetBlockers(w, rules, g, vc.standCellsNew, vc.standHighsNew);
    if (fresh) {
        vc.reset(g.w, g.h, true);
        vc.places.assign(n * 3, Real{});
        if (los) {
            vc.walls.assign(n, Real{}); vc.squares.assign(n, Real{});
            vc.dig.assign(useDig ? g.dig.size() : 0, 0);
        }
    }
    if (los) {
        vc.clearDirty();
        vc.dirtyList = fledge::planetSightRenew(g.w, std::span(g.dig).first(vc.dig.size()), vc.dig, rock, {vc.standCellsNew, vc.standHighsNew},
                                                {vc.standCells, vc.standHighs}, vc.walls, vc.squares, vc.dirty);
        vc.invalidateDirty(w, [&](VisionCache::Entry& en) {
            for (int32_t t : en.tiles) if (vc.dirty[size_t(t)]) { en.state = 1; break; }
        });
    }
    std::swap(vc.standCells, vc.standCellsNew);
    std::swap(vc.standHighs, vc.standHighsNew);
    vc.token = gs.visionToken = ++gVisionToken;

    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& tr) {
        if (o.player == 0 || o.player >= np || (u.flags & kUnitInHand)) return;
        const UnitType& t = rules.types[u.type];
        const Real sight = queries.stat(sim, e, Stat::Sight);
        const int body = S.bodyAt(tr.pos);
        if (!S.bodies[size_t(body)].hasSurface()) return;
        VisionCache::Entry& en = vc.entry(e);
        const bool same = en.state != 0 && en.type == u.type && en.sight == sight && en.pos.x == tr.pos.x && en.pos.y == tr.pos.y && en.pos.z == tr.pos.z;
        if (same && en.state == 2) return see(o.player, en.cells);
        // The list of every visible cell is kept from the second pass at the same position on; before, cells that are lit already are left out.
        en.type = u.type; en.sight = sight; en.pos = tr.pos; en.state = same ? 2 : 1;
        const bool over = (t.layer & kLayerAir) != 0 || t.seesOver;
        const Vec3 eye = over ? tr.pos : S.project(tr.pos, rules.terrain.eyeHeight + t.eyeHeight);
        std::span<const uint8_t> lit;
        if (!same) lit = game::sideOf<game::SideVision>(w, o.player).cells;
        const std::vector<int32_t> seen = fledge::planetSeen(sightGlobe(S, body, vc.walls, vc.places, vc.squares), tr.pos, eye, sight, rules.terrain.targetHeight,
                                                             los && !over, lit, same);
        const std::span<const int32_t> cells = seen.empty() ? std::span<const int32_t>{} : std::span(seen).subspan(1, size_t(seen[0]));
        see(o.player, cells);
        en.cells.clear(); en.tiles.clear();
        if (!same) return;
        en.cells.assign(cells.begin(), cells.end());
        en.tiles.assign(seen.begin() + 1 + std::ptrdiff_t(cells.size()), seen.end());
    });
}

// ----------------------------------------------------------------- reference (brute force)

// Reference (brute force, the pre-cache algorithm): every unit recomputes its whole disk every pass.
void visionFlatRef(Simulation& sim, const Rules& rules, const GameCore& queries) {
    const int e2 = rules.fog.ellipse * rules.fog.ellipse;   // fogOfWar.ellipse (1: circles)
    World& w = sim.world();
    GameState& gs = *sim.world().resource<GameState>();
    const MapGrid& g = gs.grid;
    const int W = g.w, H = g.h;
    const size_t np = game::sideCount<game::SideVision>(w);
    std::vector<std::vector<uint8_t>> sharers(np);
    for (size_t p = 1; p < np; ++p) for (size_t q = 1; q < np; ++q) if (q == p || (rules.fog.shareAllies && sim.allied(uint8_t(p), uint8_t(q)))) sharers[p].push_back(uint8_t(q));
    const bool cliffs = rules.heights.blockVision;
    const bool los = g.hf && cliffs;   // heightfield: real line of sight over the surface
    const int64_t eyeUp = sumUnits(rules.terrain.eyeHeight), targetUp = sumUnits(rules.terrain.targetHeight);
    auto see = [&](uint8_t owner, size_t i) {
        for (uint8_t q : sharers[owner]) {
            uint8_t& v = game::sideOf<game::SideVision>(w, q).cells[i];
            if (v != 2) { v = 2; game::sideOf<game::SideVisibleCells>(w, q).cells.push_back(int32_t(i)); }
        }
    };
    // 3D line of sight: ground height per cell (heightfield corners or cliff levels) and an occlusion
    // height that adds dynamic blockers (types with vision.blocks, smoke areas, undug rock).
    // Integer units of 1/64 so the ray test is exact and deterministic.
    const bool losAll = los || rules.fog.lineOfSight || (gridFieldsData(sim.world()) && gridFieldsData(sim.world())->blocksVision);   // grid fields can block sight
    std::vector<int64_t>& base = gs.visionBase;
    std::vector<int64_t>& occ = gs.visionOcc;
    if (losAll) {
        // terrain can change (digging, sculpt ops): rebuilt on every vision pass, W*H additions
        std::vector<int64_t> stands;
        flatBlockers(sim, rules, g, stands);
        base.resize(size_t(W) * size_t(H));
        occ.resize(base.size());
        fledge::sightBuild(sightMap(g, rules, sumUnits(rules.fog.rockHeight) > 0 && g.dig.size() == base.size(), stands), {base, occ});
    }
    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& tr) {
        if (o.player == 0 || o.player >= np || (u.flags & kUnitOffMap)) return;
        const UnitType& t = rules.types[u.type];
        int r = int(queries.stat(sim, e, Stat::Sight).toInt());
        int cx, cy; gs.grid.cellXY(tr.pos, cx, cy);
        const bool air = (t.layer & kLayerAir) != 0;
        if (losAll && !air && !t.seesOver && g.inside(cx, cy)) {
            const int64_t eye = base[size_t(cy * W + cx)] + eyeUp + sumUnits(t.eyeHeight);
            for (const int32_t i : fledge::sightSeen(occ, base, W, H, {cx, cy, r, eye}, e2, targetUp)) see(o.player, size_t(i));
            return;
        }
        // eyes on a ramp count as the lower level; air units see over cliffs
        int eye = air || !cliffs ? 127 : g.levelAt(cx, cy);
        for (const int32_t i : fledge::sightBelow(g.level, W, H, {cx, cy, r, eye}, e2)) see(o.player, size_t(i));
    });
    if (rules.advancedEffects)  // reveal areas (spy, scouting flares)
        w.each<Area, Owner, Transform>([&](Entity, Area& a, Owner& o, Transform& tr) {
            if (o.player == 0 || o.player >= np || a.effList < 0) return;
            const EffectDef& e = rules.payloads[size_t(a.effList)][size_t(a.effIndex)];
            Real sight = e.delivery.sight > Real{} ? e.delivery.sight : e.kind == EffectKind::Reveal ? a.radius : Real{};
            if (sight <= Real{} || sim.tick() < a.fireAt) return;
            int r = int(sight.floorInt());
            int cx, cy; gs.grid.cellXY(tr.pos, cx, cy);
            for (int y = std::max(0, cy - r); y <= std::min(H - 1, cy + r); ++y)
                for (int x = std::max(0, cx - r); x <= std::min(W - 1, cx + r); ++x)
                    if ((x - cx) * (x - cx) + (y - cy) * (y - cy) <= r * r)
                        see(o.player, size_t(y * W + x)); // tracked in visibleCells, so it fades back to explored
        });
    if (gridFieldsData(sim.world()))   // grid fields with a reveal effect (creep sight, burning cells light up)
        gridFieldReveal(sim, [&](uint8_t p, size_t i) { if (p < np) see(p, i); });
}

// Reference on spheres (brute force, the pre-cache algorithm).
void visionSphereRef(Simulation& sim, const Rules& rules, const GameCore& queries) {
    World& w = sim.world();
    GameState& gs = *sim.world().resource<GameState>();
    const MapGrid& g = gs.grid;
    const Surface& S = *gs.grid.surf;
    const size_t np = game::sideCount<game::SideVision>(w);
    std::vector<std::vector<uint8_t>> sharers(np);
    for (size_t p = 1; p < np; ++p) for (size_t q = 1; q < np; ++q) if (q == p || (rules.fog.shareAllies && sim.allied(uint8_t(p), uint8_t(q)))) sharers[p].push_back(uint8_t(q));
    auto see = [&](uint8_t owner, size_t i) {
        for (uint8_t q : sharers[owner]) {
            uint8_t& v = game::sideOf<game::SideVision>(w, q).cells[i];
            if (v != 2) { v = 2; game::sideOf<game::SideVisibleCells>(w, q).cells.push_back(int32_t(i)); }
        }
    };
    const bool los = (g.hf && rules.heights.blockVision) || rules.fog.lineOfSight;
    const size_t n = g.flags.size();
    std::vector<Real> places(n * 3), walls(los ? n : 0), squares(walls.size()), highs;
    if (los) {
        std::vector<int32_t> stands;
        planetBlockers(w, rules, g, stands, highs);
        std::vector<uint8_t> none(rules.fog.rockHeight > Real{} ? g.dig.size() : 0), marks(n);
        fledge::planetSightRenew(g.w, std::span(g.dig).first(none.size()), none, rules.fog.rockHeight, {stands, highs}, {}, walls, squares, marks);
    }
    w.each<Unit, Owner, Transform>([&](Entity e, Unit& u, Owner& o, Transform& tr) {
        if (o.player == 0 || o.player >= np || (u.flags & kUnitInHand)) return;
        const UnitType& t = rules.types[u.type];
        const int body = S.bodyAt(tr.pos);
        if (!S.bodies[size_t(body)].hasSurface()) return;
        const bool over = (t.layer & kLayerAir) != 0 || t.seesOver;
        const Vec3 eye = over ? tr.pos : S.project(tr.pos, rules.terrain.eyeHeight + t.eyeHeight);
        const std::vector<int32_t> seen = fledge::planetSeen(sightGlobe(S, body, walls, places, squares), tr.pos, eye, queries.stat(sim, e, Stat::Sight),
                                                             rules.terrain.targetHeight, los && !over, game::sideOf<game::SideVision>(w, o.player).cells, false);
        for (size_t i = 1; i < seen.size(); ++i) see(o.player, size_t(seen[i]));
    });
}

} // namespace

void sysVision(Simulation& sim) {
    if (sim.tick() % 5 != 0) return;
    const Rules& rules = *gameRules(sim.world());
    const GameCore& queries = hostOf(sim);
    visionPass(sim, rules, queries);
    updateFogMemory(sim, rules, queries);
}

} // namespace nemi::game
