// Calls of cave_hole.fdg, cave_rim.fdg and cave_chart.fdg for engine/world/TerraWeaveCaverns*.h: holes in the ground above caves and what closes them.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsPlanetCut.h"
#include "engine/world/TerraWeaveCavernsRimTransition.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::terraweave::caverns {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::items;
using fledge::detail::value;
#define CALL(name) fledge::detail::pick<Real>(nemi_fdg_cave_##name, nemi_fdg_cave_##name##_float)

namespace {
using Triangles = std::span<const world::Triangle>;
static_assert(sizeof(world::Triangle) == 9 * sizeof(Real) && sizeof(CutTriangleCm) == 9 * sizeof(double) && sizeof(SurfaceVertexKey) == 24);
constexpr size_t kMaxWork = 4000000;

// Numbers of cave_hole.fdg, cave_rim.fdg and cave_chart.fdg as exceptions.
void good(int64_t state, const char* what) { if (state) throw std::invalid_argument(what); }
void require(bool good, const char* what) { if (!good) throw std::invalid_argument(what); }

std::span<const Real> numbers(Triangles list) { return {reinterpret_cast<const Real*>(list.data()), list.size() * 9}; }
template <class List> std::vector<world::Triangle> trianglesOf(const List& list) {
    const auto* first = reinterpret_cast<const world::Triangle*>(list.ptr);
    return {first, first + list.len / 9};
}
std::vector<world::Triangle> fromSteps(const int64_t* at, size_t count) {
    std::vector<world::Triangle> out(count);
    auto* to = reinterpret_cast<Real*>(out.data());
    for (size_t i = 0; i < count * 9; ++i) to[i] = fromQ16(at[i]);
    return out;
}
CaveShaft shaftOf(const Entrance& e) { return {.id = e.id, .x = e.xCm, .z = e.zCm, .top = e.surfaceYcm, .floor = e.caveYcm, .radius = e.radiusCm}; }
std::vector<CaveShaft> shaftsOf(const std::vector<const Entrance*>& list) {
    std::vector<CaveShaft> out;
    for (const auto* e : list) {
        require(e && e->radiusCm > 0, "Caverns cut candidate");
        out.push_back(shaftOf(*e));
    }
    return out;
}
template <class T> fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }

std::vector<CutTriangleCm> carve(std::span<const CutTriangleCm> tris, const std::vector<const Entrance*>& holes, unsigned sides, size_t most) {
    require(sides >= 6 && sides <= 32 && most && most <= 1000000, "Caverns triangle cut limits");
    const auto shafts = shaftsOf(holes);
    const ThreadMemory memory;
    const auto r = nemi_fdg_cave_carve(items(std::span(reinterpret_cast<const double*>(tris.data()), tris.size() * 9)), listOf(shafts), int32_t(sides),
                                       int32_t(most));
    if (r.ptr[0] == 1) throw std::length_error("Caverns cut triangle budget");
    good(int64_t(r.ptr[0]), "Caverns entrance polygon triangulation");
    const auto* first = reinterpret_cast<const CutTriangleCm*>(r.ptr + 1);
    return {first, first + (r.len - 1) / 9};
}

// Which entrances come out in tiles of ground (0 not here, 1 yes, 2 no).
std::vector<int32_t> mouths(Triangles tris, std::span<const int64_t> cells, std::span<const int32_t> first, int64_t span, const CaveVolumeSnapshot& w,
                            bool whole, size_t most) {
    const ThreadMemory memory;
    const auto r = CALL(mouths)(items(numbers(tris)), items(cells), items(first), span, listOf(w.entrances), listOf(w.stamps), whole, int32_t(most));
    if (r.ptr[0]) throw std::length_error("Caverns surface certification budget");
    return {r.ptr + 1, r.ptr + r.len};
}
} // namespace

void appendCutTerrainTriangle(std::vector<CutTriangleCm>& out, const CutTriangleCm& source, const std::vector<const Entrance*>& candidates, unsigned sides,
                              size_t maxTriangles) {
    const auto cut = carve({&source, 1}, candidates, sides, maxTriangles);
    if (out.size() > maxTriangles || cut.size() > maxTriangles - out.size()) throw std::length_error("Caverns cut triangle budget");
    out.insert(out.end(), cut.begin(), cut.end());
}
bool entranceIntersectsTriangleAtHeight(const CutTriangleCm& t, const Entrance& e, unsigned sides) {
    const SmallMemory memory;
    return nemi_fdg_cave_reaches(items(std::span(&t.a.x, 9)), shaftOf(e), int32_t(sides));
}

CutSurface cutTerrainEntrances(const TerrainPatch& patch, const std::vector<Entrance>& entrances, unsigned sides, size_t maxTriangles) {
    require(!patch.presentationOnly && patch.resolution >= 2 && patch.resolution <= 129 && patch.cellSizeMetres > 0 && sides >= 6 && sides <= 32 &&
            maxTriangles && maxTriangles <= 1000000 && patch.collision.size() == size_t(patch.resolution - 1) * (patch.resolution - 1) * 2,
            "Caverns surface cut source/settings");
    const int64_t span = int64_t(patch.cellSizeMetres) * 100, x = patch.cell.x * span, z = patch.cell.z * span;
    CutSurface out;
    out.cell = patch.cell;
    out.sourceRevision = patch.sourceRevision;
    std::vector<const Entrance*> candidates;
    for (const auto& e : entrances) {
        require(e.radiusCm > 0 && e.surfaceYcm >= e.caveYcm, "Caverns invalid entrance");
        const auto bounds = entranceBounds(e);
        if (overlaps({x, z, x + span, z + span}, bounds)) candidates.push_back(&e), out.dirtyRegions.push_back(bounds);
    }
    std::sort(candidates.begin(), candidates.end(), [](const auto* a, const auto* b) { return a->id < b->id; });
    for (size_t i = 1; i < candidates.size(); ++i) require(candidates[i - 1]->id != candidates[i]->id, "Caverns duplicate entrance id");
    std::vector<CutTriangleCm> source;
    source.reserve(patch.collision.size());
    for (const auto& t : patch.collision) source.push_back({toCutVertex(t.a), toCutVertex(t.b), toCutVertex(t.c)});
    out.triangles = carve(source, candidates, sides, maxTriangles);
    return out;
}

TerrainPatch cutCaveTerrainPatch(TerrainPatch patch, const CaveVolumeSnapshot& snapshot, uint64_t surfaceEpoch, const std::vector<Entrance>* certified) {
    require(surfaceEpoch && !patch.presentationOnly && !patch.clippedSurface && validTerrainPatchTopology(patch), "Caverns authoritative cut patch");
    patch.surfaceEpoch = surfaceEpoch;
    const int64_t span = int64_t(patch.cellSizeMetres) * 100, x = patch.cell.x * span, z = patch.cell.z * span;
    std::vector<const Entrance*> accepted;
    if (certified) {
        for (const auto& e : *certified) if (overlaps({x, z, x + span, z + span}, entranceBounds(e))) accepted.push_back(&e);
    } else if (!snapshot.entrances.empty()) {
        const int64_t cell[]{patch.cell.x, patch.cell.z};
        const int32_t first[]{0};
        const auto how = mouths(patch.collision, cell, first, span, snapshot, true, 2000000);
        for (size_t i = 0; i < how.size(); ++i) if (how[i] == 1) accepted.push_back(&snapshot.entrances[i]);
    }
    if (accepted.empty()) return patch;
    // Bound worst-case triangle/candidate pair count before clipping.
    if (accepted.size() > 2000000 / patch.collision.size()) throw std::length_error("Caverns tile cut work budget");
    std::sort(accepted.begin(), accepted.end(), [](const auto* a, const auto* b) { return a->id < b->id; });
    for (size_t i = 0; i < accepted.size(); ++i)
        require(accepted[i]->surfaceYcm >= accepted[i]->caveYcm && (!i || accepted[i - 1]->id != accepted[i]->id), "Caverns duplicate or invalid entrance");
    {
        const auto shafts = shaftsOf(accepted);
        const ThreadMemory memory;
        const auto r = CALL(open_ground)(items(numbers(patch.collision)), listOf(shafts), 65534);
        if (r.ptr[0] == 1) throw std::length_error("Caverns cut triangle budget");
        if (r.ptr[0] == 5) throw std::out_of_range("Caverns cut fixed extent");
        good(r.ptr[0], "Caverns terrain fragment invalid");
        patch.collision = fromSteps(r.ptr + 1, size_t(r.len - 1) / 9);
    }
    require(!patch.collision.empty() || certified, "Caverns empty tile requires whole-footprint certification");
    patch.clippedSurface = true;
    const auto hole = [&](const Entrance& e) { const auto b = entranceBounds(e); patch.surfaceHoles.push_back({b.minX, b.minZ, b.maxX, b.maxZ}); };
    // In the order of the source.
    for (const auto& e : certified ? *certified : snapshot.entrances)
        if (std::find(accepted.begin(), accepted.end(), &e) != accepted.end()) hole(e);
    return patch;
}

// ---- several tiles

bool sameEdgesAt(Triangles a, Triangles b, unsigned axis, int64_t planeRaw) {
    const ThreadMemory memory;
    return CALL(meets)(items(numbers(a)), items(numbers(b)), int32_t(axis), planeRaw);
}

static std::vector<SurfaceVertexKey> corners(const int64_t* at, size_t count) {
    std::vector<SurfaceVertexKey> out(count);
    std::copy_n(at, count * 3, reinterpret_cast<int64_t*>(out.data()));
    return out;
}
CaveSurfaceRim extractCaveSurfaceRim(Triangles triangles, const Entrance& e) {
    const ThreadMemory memory;
    const auto r = CALL(ring)(items(numbers(triangles)), shaftOf(e));
    good(r.ptr[0], "Caverns terrain rim is not one closed cycle");
    return {e.id, corners(r.ptr + 1, size_t(r.len) / 3)};
}

static void requireSeams(const CaveSurfaceGroupPlan& plan, size_t* certified) {
    for (const auto& [cell, patch] : plan.patches) for (const unsigned axis : {0u, 2u}) {
        auto neighbor = cell;
        ++(axis == 0 ? neighbor.x : neighbor.z);
        const auto it = plan.patches.find(neighbor);
        if (it == plan.patches.end()) continue;
        const auto plane = q16(Real::fromInt(int64_t(axis == 0 ? neighbor.x : neighbor.z) * plan.tileMetres));
        require(sameEdgesAt(patch.collision, it->second.collision, axis, plane), "Caverns multi-tile seam not certified");
        if (certified) ++*certified;
    }
}

CaveSurfaceGroupPlan planCaveSurfaceGroup(const EarthworksLayer& earth, const CaveVolumeSnapshot& authored, std::span<const world::Cell> pinned,
                                          int32_t tileMetres, uint32_t resolution, uint64_t epoch) {
    require(epoch && !pinned.empty() && pinned.size() <= 64 && tileMetres >= 16 && tileMetres <= 4096 && resolution >= 2 && resolution <= 129 &&
            pinned.size() * size_t(resolution - 1) * (resolution - 1) * 2 <= 1000000, "Caverns surface group budget");
    auto snapshot = authored;
    canonicalizeCaveSnapshot(snapshot);
    CaveSurfaceGroupPlan plan;
    plan.soilRevision = earth.revision();
    plan.authorityRevision = snapshot.sourceRevision;
    plan.surfaceEpoch = epoch;
    plan.tileMetres = tileMetres;
    plan.resolution = resolution;
    for (const auto cell : pinned)
        require(plan.patches.emplace(cell, bakeEarthworksTerrainPatch(earth, cell, tileMetres, resolution)).second, "Caverns duplicate pinned tile");
    std::vector<int64_t> cells;
    std::vector<int32_t> first;
    std::vector<world::Triangle> all;
    for (const auto& [cell, patch] : plan.patches) {
        cells.insert(cells.end(), {cell.x, cell.z});
        first.push_back(int32_t(all.size()));
        all.insert(all.end(), patch.collision.begin(), patch.collision.end());
    }
    std::vector<Entrance> accepted;
    if (!snapshot.entrances.empty()) {
        const auto how = mouths(all, cells, first, int64_t(tileMetres) * 100, snapshot, false, kMaxWork);
        for (size_t i = 0; i < how.size(); ++i) {
            const auto& e = snapshot.entrances[i];
            if (how[i] == 1) accepted.push_back(e), plan.acceptedEntrances.push_back(e.id);
            else if (how[i] == 2) plan.rejectedEntrances.push_back(e.id);
        }
    }
    all.clear();
    for (auto& [cell, patch] : plan.patches) {
        patch = cutCaveTerrainPatch(std::move(patch), snapshot, epoch, &accepted);
        if (all.size() + patch.collision.size() > 1000000) throw std::length_error("Caverns surface group triangle budget");
        all.insert(all.end(), patch.collision.begin(), patch.collision.end());
    }
    requireSeams(plan, &plan.certifiedEdges);
    for (const auto& e : accepted) plan.rims.push_back(extractCaveSurfaceRim(all, e));
    return plan;
}

// ---- collars

std::vector<world::Triangle> trimOwnedSdfShaft(Triangles source, Real plane) {
    require(!source.empty() && source.size() <= 32767, "Caverns shaft trim budget");
    const ThreadMemory memory;
    int32_t state = 0;
    const auto r = CALL(trim)(items(numbers(source)), value(plane), items(std::span(&state, 1)));
    good(state, "Caverns malformed shaft source or coplanar cap");
    return trianglesOf(r);
}

CaveRimTransition buildCaveRimTransition(const CaveSurfaceRim& terrain, const Entrance& entrance, Triangles retained, Real lowerPlane, uint64_t surfaceEpoch,
                                         uint64_t authorityRevision) {
    require(terrain.entranceId == entrance.id && surfaceEpoch && authorityRevision && entrance.radiusCm > 0 && terrain.ring.size() >= 3 &&
            terrain.ring.size() <= 8192, "Caverns collar identity");
    require(!retained.empty() && retained.size() <= 65534, "Caverns retained shaft budget");
    const ThreadMemory memory;
    const auto r = CALL(collar)(items(std::span(terrain.ring.front().data(), terrain.ring.size() * 3)), shaftOf(entrance), items(numbers(retained)), q16(lowerPlane));
    good(r.ptr[0], "Caverns collar cannot close this shaft");
    const size_t n = size_t(r.ptr[1]);
    CaveRimTransition out;
    out.entranceId = entrance.id;
    out.surfaceEpoch = surfaceEpoch;
    out.authorityRevision = authorityRevision;
    out.triangles = fromSteps(r.ptr + 2 + n * 3, (size_t(r.len) - 2 - n * 3) / 9);
    const auto edges = [](const std::vector<SurfaceVertexKey>& ring, std::set<SurfaceEdgeKey>& to) {
        for (size_t i = 0; i < ring.size(); ++i) to.insert(std::minmax(ring[i], ring[(i + 1) % ring.size()]));
    };
    edges(terrain.ring, out.terrainBoundary);
    edges(corners(r.ptr + 2, n), out.volumeBoundary);
    return out;
}

CaveSurfaceGroupPlan refineSurfaceGroupForRimGrid(CaveSurfaceGroupPlan plan, uint32_t resolution, int32_t spacingCm) {
    require(resolution && resolution <= 64 && spacingCm > 0 && spacingCm <= 10000 && plan.patches.size() <= 64, "Caverns rim grid refinement budget");
    const int64_t spanCm = int64_t(resolution) * spacingCm;
    require((spanCm * kQ16One) % 100 == 0, "Caverns rim grid Q16 span");
    const int64_t grid = q16(Real::fromRatio(spanCm, 100));
    std::vector<int64_t> rings;
    std::vector<int32_t> first{0};
    for (const auto& rim : plan.rims) {
        require(rim.ring.size() >= 3 && rim.ring.size() <= 8192, "Caverns rim grid ring");
        rings.insert(rings.end(), rim.ring.front().data(), rim.ring.front().data() + rim.ring.size() * 3);
        first.push_back(int32_t(rings.size() / 3));
    }
    if (plan.rims.empty()) return plan;
    const ThreadMemory memory;
    const auto r = nemi_fdg_cave_split_rings(listOf(rings), listOf(first), grid);
    good(r.ptr[0], "Caverns rim grid precision, budget or ownership");
    size_t added = 0;
    const int64_t* at = r.ptr + 1;
    for (auto& rim : plan.rims) {
        const size_t n = size_t(*at++);
        added += n - rim.ring.size();
        rim.ring = corners(at, n);
        at += n * 3;
    }
    if (!added) return plan;
    std::vector<world::Triangle> all;
    std::vector<int32_t> tiles{0};
    for (const auto& [cell, patch] : plan.patches) {
        all.insert(all.end(), patch.collision.begin(), patch.collision.end());
        tiles.push_back(int32_t(all.size()));
    }
    int32_t state = 0;
    const auto ground = trianglesOf(CALL(split_ground)(items(numbers(all)), listOf(tiles), listOf(rings), listOf(first), grid, items(std::span(&state, 1))));
    good(state, "Caverns refined terrain rim");
    size_t i = 0;
    for (auto& [cell, patch] : plan.patches) {
        patch.collision.assign(ground.begin() + tiles[i], ground.begin() + tiles[i + 1]);
        ++i;
    }
    requireSeams(plan, nullptr);
    return plan;
}

// ---- planets

static std::array<Real, 13> frameOf(const CavePlanetFrame& f) {
    const Vec3 o = f.originBody(), e = f.east(), u = f.up(), s = f.south();
    return {o.x, o.y, o.z, e.x, e.y, e.z, u.x, u.y, u.z, s.x, s.y, s.z, Real::fromRatio(f.anchor().halfExtentCm, 100)};
}

std::vector<world::Triangle> projectPlanetSurface(const CavePlanetFrame& frame, Triangles bodyLocal) {
    const auto f = frameOf(frame);
    const ThreadMemory memory;
    int32_t state = 0;
    const auto r = CALL(into_chart)(items(std::span(f)), items(numbers(bodyLocal)), items(std::span(&state, 1)));
    if (state == 2) throw std::out_of_range("Caverns outside planetary chart");
    good(state, "Caverns planetary surface is not an upward chart heightfield");
    return trianglesOf(r);
}

std::optional<Real> cavePlanetChartHeight(const CavePlanetSurfacePatch& patch, Real x, Real z) {
    const SmallMemory memory;
    Real y{};
    if (!CALL(height)(items(numbers(patch.chartTriangles)), value(x), value(z), items(std::span(&y, 1)))) return {};
    return y;
}

std::set<SurfaceEdgeKey> planetaryOpenEdges(Triangles triangles) {
    const ThreadMemory memory;
    const auto r = CALL(open_edges)(items(numbers(triangles)));
    require(r.len % 6 == 0, "Caverns planetary nonmanifold or invalid surface");
    std::set<SurfaceEdgeKey> out;
    for (int64_t i = 0; i < r.len; i += 6) {
        const int64_t* p = r.ptr + i;
        out.insert({{p[0], p[1], p[2]}, {p[3], p[4], p[5]}});
    }
    return out;
}

CavePlanetCutPlan planCavePlanetCut(const CavePlanetFrame& frame, const CaveVolumeSnapshot& authored, std::span<const CavePlanetSurfaceSlot> slots,
                                    uint64_t surfaceRevision, uint64_t epoch) {
    require(!slots.empty() && slots.size() <= 64 && surfaceRevision && epoch, "Caverns planetary surface group budget");
    auto snapshot = authored;
    canonicalizeCaveSnapshot(snapshot);
    validateCavePlanetVolume(frame, snapshot);
    CavePlanetCutPlan out;
    out.anchor = frame.anchor();
    out.surfaceRevision = surfaceRevision;
    out.authorityRevision = snapshot.sourceRevision;
    out.surfaceEpoch = epoch;
    size_t count = 0;
    for (const auto& slot : slots) {
        const auto& k = slot.key;
        require(k.face >= 0 && k.face < 6 && k.x >= 0 && k.z >= 0 && k.size > 0 && k.level >= 0 && !slot.bodyTriangles.empty() &&
                slot.bodyTriangles.size() <= 65534 && slot.bodyTriangles.size() <= 131072 - count, "Caverns planetary source slot");
        count += slot.bodyTriangles.size();
        CavePlanetCutSlot item;
        item.key = k;
        item.originalBody = slot.bodyTriangles;
        require(out.slots.emplace(k, std::move(item)).second, "Caverns duplicate planetary slot");
    }
    std::vector<world::Triangle> all;
    std::vector<int32_t> first{0};
    for (const auto& [key, slot] : out.slots) {
        all.insert(all.end(), slot.originalBody.begin(), slot.originalBody.end());
        first.push_back(int32_t(all.size()));
    }
    const auto f = frameOf(frame);
    const ThreadMemory memory;
    const auto r = CALL(open_planet)(items(std::span(f)), items(numbers(all)), listOf(first), listOf(snapshot.entrances), listOf(snapshot.stamps), int32_t(kMaxWork));
    const Real* at = reinterpret_cast<const Real*>(r.ptr);
    const auto next = [&] { return (at++)->toInt(); };
    switch (next()) {
        case 0: break;
        case 2: throw std::out_of_range("Caverns outside planetary chart");
        case 4: throw std::length_error("Caverns planetary work budget");
        default: throw std::invalid_argument("Caverns planetary cut cannot be closed");
    }
    for (const auto& e : snapshot.entrances) {
        const auto how = next();
        if (how == 1) out.accepted.push_back(e.id);
        else if (how == 2) out.rejected.push_back(e.id);
    }
    std::vector<size_t> sizes;
    for (size_t i = 0; i < out.slots.size(); ++i) sizes.push_back(size_t(next()));
    for (const auto list : {&CavePlanetCutSlot::chartTriangles, &CavePlanetCutSlot::bodyTriangles}) {
        size_t i = 0;
        for (auto& [key, slot] : out.slots) {
            const auto* from = reinterpret_cast<const world::Triangle*>(at);
            (slot.*list).assign(from, from + sizes[i]);
            at += sizes[i++] * 9;
        }
    }
    for (const uint64_t id : out.accepted) {
        CaveSurfaceRim rim{id, std::vector<SurfaceVertexKey>(size_t(next()))};
        for (auto& p : rim.ring) for (auto& x : p) x = q16(*at++);
        out.rims.push_back(std::move(rim));
    }
    return out;
}

} // namespace nemi::terraweave::caverns
