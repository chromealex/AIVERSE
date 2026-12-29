// Holes in the ground above caves, what closes them, and caves in planets (engine/fledge/cave_hole.fdg, cave_rim.fdg, cave_body.fdg, cave_chart.fdg)
// is compared with digests of the C++ that was here before, to the bit.
#include <cstdio>
#include <cstring>
#include <random>

#include "engine/world/TerraWeaveCavernsOwnedRimGroup.h"
#include "engine/world/TerraWeaveCavernsPlanetCut.h"
#include "engine/world/TerraWeaveCavernsPlanetSurface.h"

using namespace nemi;
using namespace nemi::terraweave;
using namespace nemi::terraweave::caverns;

namespace {
uint64_t sum = 14695981039346656037ull;
int bad = 0;
void add(uint64_t v) {
    sum = (sum ^ v) * 1099511628211ull;
    sum ^= sum >> 29;
}
void check(const char* name, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llxull\n", name, static_cast<unsigned long long>(sum)), ++bad;
    sum = 14695981039346656037ull;
}
void add(const CaveMesh& m) {
    add(m.vertices.size());
    for (const auto& v : m.vertices) {
        uint32_t w[6];
        std::memcpy(w, &v, 24);
        for (auto x : w) add(x);
    }
    for (auto i : m.indices) add(i);
}
struct Dice {
    std::mt19937_64 next;
    int64_t operator()(int64_t a, int64_t b) { return a + int64_t(next() % uint64_t(b - a + 1)); }
};
void add(Vec3 p) {
    add(q16(p.x));
    add(q16(p.y));
    add(q16(p.z));
}
void addDouble(double x) {
    uint64_t v;
    std::memcpy(&v, &x, 8);
    add(v);
}
void add(const std::vector<world::Triangle>& list) {
    add(list.size());
    for (const auto& t : list) add(t.a), add(t.b), add(t.c);
}
void add(const SurfaceVertexKey& k) {
    for (auto x : k) add(uint64_t(x));
}
void add(const CaveCollisionPrepared& p) {
    const auto& b = p.body;
    add(p.cell.x * 100 + p.cell.y * 10 + p.cell.z);
    addDouble(b.position.x);
    addDouble(b.position.y);
    addDouble(b.position.z);
    add(b.vertices.size());
    for (const auto& v : b.vertices) addDouble(v.x), addDouble(v.y), addDouble(v.z);
    for (auto i : b.indices) add(i);
    add(p.triangles);
}
void add(const CaveSurfaceGroupPlan& p) {
    for (const auto& [cell, q] : p.patches) {
        add(cell.x * 7 + cell.z);
        add(q.clippedSurface);
        add(q.surfaceEpoch);
        add(q.surfaceHoles.size());
        for (const auto& h : q.surfaceHoles) add(h.minX), add(h.maxZ);
        add(q.collision);
    }
    for (auto i : p.acceptedEntrances) add(i);
    add(9);
    for (auto i : p.rejectedEntrances) add(i);
    add(p.certifiedEdges);
    for (const auto& r : p.rims) {
        add(r.entranceId);
        for (const auto& k : r.ring) add(k);
    }
}
void add(const CaveRimTransition& c) {
    add(c.triangles);
    for (const auto* s : {&c.terrainBoundary, &c.volumeBoundary}) {
        add(s->size());
        for (const auto& e : *s) add(e.first), add(e.second);
    }
}
// False if it refuses.
template <class F>
bool attempt(F f) {
    try {
        f();
        add(1);
        return true;
    } catch (const std::exception&) {
        add(2);
        return false;
    }
}
}  // namespace

int main() {
    Dice R{std::mt19937_64(77)};
    for (int i = 0; i < 240; ++i) {
        int size = int(R(16, 40));
        uint32_t res = uint32_t(R(4, 33));
        int hill = int(R(0, 300));
        EarthworksLayer earth(50, [hill](int64_t x, int64_t z) { return int32_t(1000 + (x * 7 + z * 3) % 977 * hill / 2000 + z / 9); });
        auto p = bakeEarthworksTerrainPatch(earth, {int(R(-2, 2)), 0, int(R(-2, 2))}, size, res);
        std::vector<Entrance> e;
        int n = int(R(1, 6));
        for (int k = 0; k < n; ++k)
            e.push_back({uint64_t(R(1, 40)), p.cell.x * size * 100 + R(-100, size * 100), p.cell.z * size * 100 + R(-100, size * 100), 2000, -900,
                         int32_t(R(20, 700))});
        CutSurface c;
        if (attempt([&] { c = cutTerrainEntrances(p, e, unsigned(R(6, 32))); })) {
            add(c.triangles.size());
            add(c.dirtyRegions.size());
            for (auto& t : c.triangles)
                for (auto q : {t.a, t.b, t.c}) {
                    addDouble(q.x);
                    addDouble(q.y);
                    addDouble(q.z);
                }
        }
        CaveVolumeSnapshot w;
        w.entrances = e;
        for (int k = 0; k < 4; ++k)
            w.stamps.push_back({uint64_t(k + 1),
                                {p.cell.x * size * 100 + R(0, size * 100), R(800, 1500), p.cell.z * size * 100 + R(0, size * 100)},
                                int32_t(R(10, 300)),
                                k % 2 ? CaveStampMode::Carve : CaveStampMode::Fill});
        TerrainPatch q;
        if (attempt([&] { q = cutCaveTerrainPatch(p, w, 5); })) {
            add(q.surfaceHoles.size());
            for (auto& h : q.surfaceHoles) add(h.minX);
            add(q.collision);
        }
        CutTriangleCm one{{0, 0, 0}, {3000, double(R(-200, 200)), 100}, {200, 0, 2500}};
        Entrance o{1, R(0, 1500), R(0, 1500), R(0, 100), R(-900, 0), int32_t(R(50, 500))};
        bool b;
        { b = entranceIntersectsTriangleAtHeight(one, o, unsigned(R(6, 32))); }
        add(b);
    }
    check("carve", 0x65f4ed47be5f3450ull);

    for (int i = 0; i < 60; ++i) {
        int size = int(R(16, 24));
        uint32_t res = uint32_t(R(9, 40));
        int hill = int(R(0, 120));
        EarthworksLayer earth(50, [hill](int64_t x, int64_t z) { return int32_t(100 + (x * 7 + z * 3) % 977 * hill / 2000 + z / 15); });
        std::vector<world::Cell> pins;
        for (int x = -1; x < 2; ++x)
            for (int z = -1; z < 2; ++z) pins.push_back({x, 0, z});
        CaveVolumeSnapshot w;
        w.settings.tunnelChance = 0;
        w.settings.chamberChance = 0;
        w.settings.minYcm = -9000;
        w.settings.maxYcm = 3000;
        w.sourceRevision = 3;
        int n = int(R(1, 5));
        for (int k = 0; k < n; ++k)
            w.entrances.push_back(
                {uint64_t(k + 1), R(-size * 100, size * 200), R(-size * 100, size * 200), R(250, 500), -1200, int32_t(R(120, 260))});
        if (i % 4 == 0) w.stamps.push_back({1, {R(-900, 900), R(0, 200), R(-900, 900)}, 300, CaveStampMode::Fill});
        canonicalizeCaveSnapshot(w);
        CaveSurfaceGroupPlan p;
        if (!attempt([&] { p = planCaveSurfaceGroup(earth, w, pins, size, res, 4); })) continue;
        add(p);
        uint32_t vr = uint32_t(R(12, 24));
        int vs = int(R(1, 2) * 25);
        CaveSurfaceGroupPlan f;
        if (!attempt([&] { f = refineSurfaceGroupForRimGrid(p, vr, vs); })) continue;
        add(f);
        std::map<uint64_t, Real> planes;
        for (auto& q : f.rims) planes[q.entranceId] = Real::fromRatio(R(-450, -250), 100);
        std::vector<CaveOwnedRimRequest> req;
        if (!attempt([&] { req = selectOwnedRimRequests(f, w, planes, vr, vs); })) continue;
        for (auto& q : f.rims) {
            CaveOwnedRimGroupRequest g;
            g.entranceId = q.entranceId;
            g.lowerPlane = planes[q.entranceId];
            std::vector<CaveCertifiedChunk> src;
            for (auto& a : req)
                if (a.entranceId == q.entranceId) {
                    g.keys.push_back(a.key);
                    src.push_back({generateCaveSnapshotMesh(w, a.key, vr, vs), vr, vs, w.sourceRevision, 1});
                }
            std::vector<world::Triangle> all;
            for (auto& c : src) {
                CaveCollisionPrepared pc;
                { pc = prepareCaveVolumeCollision(c.mesh, vr, vs, 3); }
                add(pc);
                auto& x = pc.triangles;
                all.insert(all.end(), x.begin(), x.end());
            }
            std::vector<world::Triangle> kept;
            if (attempt([&] { kept = trimOwnedSdfShaft(all, g.lowerPlane); })) add(kept);
            auto e = std::find_if(w.entrances.begin(), w.entrances.end(), [&](auto& x) { return x.id == q.entranceId; });
            CaveRimTransition c;
            if (attempt([&] { c = buildCaveRimTransition(q, *e, kept, g.lowerPlane, 4, 3); })) add(c);
            CaveOwnedRimGroup o;
            if (attempt([&] { o = prepareOwnedRimGroup(src, g, f, w); })) {
                add(o.collar);
                for (auto& s : o.slots) {
                    add(s.collision);
                    add(s.candidate.mesh);
                }
            }
        }

        {
            int64_t span = 48 * 25;
            for (auto& q : f.rims) {
                auto e = std::find_if(w.entrances.begin(), w.entrances.end(), [&](auto& x) { return x.id == q.entranceId; });
                ChunkKey3 k{floorDiv(e->xCm, span), floorDiv(int64_t(100), span), floorDiv(e->zCm, span)};
                CaveCertifiedChunk c{generateCaveSnapshotMesh(w, k, 48, 25), 48, 25, w.sourceRevision, 1};
                CaveOwnedRimRequest r{k, q.entranceId, Real::fromRatio(R(60, 200), 100)};
                CaveOwnedRimChunk o;
                if (attempt([&] { o = prepareOwnedRimChunk(c, r, f, w); })) {
                    add(o.replacement.collar);
                    add(o.replacement.collision);
                    add(o.candidate.mesh);
                    add(preparedRimMatchesGroup(f, std::span(&o.replacement, 1)));
                }
            }
        }
    }
    check("rims", 0x2afe9cce16a0f5b4ull);
    for (int i = 0; i < 60; ++i) {
        auto s = std::make_shared<game::Surface>();
        game::BodyDef b;
        b.id = "planet";
        b.radius = Real::fromInt(R(80, 300));
        b.faceSize = int(R(2, 8) * 8);
        s->bodies.push_back(b);
        s->build();
        CavePlanetAnchor a{"planet", int(i % 6), Real::fromRatio(R(0, b.faceSize * 8), 8), Real::fromRatio(R(0, b.faceSize * 8), 8),
                           int32_t(R(700, 900))};
        std::unique_ptr<CavePlanetFrame> fr;
        if (!attempt([&] { fr = std::make_unique<CavePlanetFrame>(CavePlanetFrame::make(s, a)); })) continue;
        auto& f = *fr;
        std::vector<CavePlanetSurfaceCell> cells;
        auto cap = Real::fromRatio(a.halfExtentCm, 100);
        int n = b.faceSize;
        for (int k = 0; k < 6; ++k)
            for (int z = 0; z < n; ++z)
                for (int x = 0; x < n; ++x) {
                    bool in = true;
                    for (int j = 0; j < 4; ++j) {
                        auto q = f.vectorFromBody(s->facePoint(0, k, Real::fromInt(x + j % 2), Real::fromInt(z + j / 2)) - f.originBody());
                        if (fxAbs(q.x) > cap || fxAbs(q.y) > cap || fxAbs(q.z) > cap) in = false;
                    }
                    if (in) cells.push_back({k, x, z});
                }
        CavePlanetSurfacePatch p;
        if (!attempt([&] { p = captureCavePlanetSurface(f, cells, 2); })) continue;
        add(p.chartTriangles);
        add(p.bodyTriangles);
        for (int k = 0; k < 200; ++k) {
            std::optional<Real> h;
            {
                const auto x = Real::fromRatio(R(-900, 900), 100), z = Real::fromRatio(R(-900, 900), 100);
                h = cavePlanetChartHeight(p, x, z);
            }
            add(h ? q16(*h) : -1);
        }
        std::set<SurfaceEdgeKey> o;
        if (attempt([&] { o = planetaryOpenEdges(p.bodyTriangles); }))
            for (auto& e : o) {
                add(e.first);
                add(e.second);
            }
        CaveVolumeSnapshot w;
        w.settings.cellCm = 1000;
        w.settings.tunnelRadiusCm = 100;
        w.settings.chamberRadiusCm = 250;
        w.settings.minYcm = -600;
        w.settings.maxYcm = -100;
        for (int k = 0; k < int(R(1, 4)); ++k)
            w.entrances.push_back({uint64_t(k + 1), R(-400, 400), R(-400, 400), R(-60, 60), R(-420, -200), int32_t(R(40, 160))});
        if (i % 3 == 0) w.stamps.push_back({1, {R(-200, 200), 0, R(-200, 200)}, 100, CaveStampMode::Fill});
        canonicalizeCaveSnapshot(w);
        std::map<int, CavePlanetSurfaceSlot> faces;
        for (size_t k = 0; k < cells.size(); ++k) {
            auto& q = faces[cells[k].face * 2 + (cells[k].x & 1)];
            q.key = {cells[k].face, cells[k].x & 1, 0, n, 0};
            q.bodyTriangles.push_back(p.bodyTriangles[k * 2]);
            q.bodyTriangles.push_back(p.bodyTriangles[k * 2 + 1]);
        }
        std::vector<CavePlanetSurfaceSlot> slots;
        for (auto& [k, q] : faces) slots.push_back(q);
        CavePlanetCutPlan c;
        if (!attempt([&] { c = planCavePlanetCut(f, w, slots, 2, 3); })) continue;
        for (auto& [k, q] : c.slots) {
            add(k.face * 9 + k.x);
            add(q.originalBody);
            add(q.chartTriangles);
            add(q.bodyTriangles);
        }
        for (auto x : c.accepted) add(x);
        add(5);
        for (auto x : c.rejected) add(x);
        for (auto& q : c.rims) {
            add(q.entranceId);
            for (auto& k : q.ring) add(k);
        }
    }
    check("planets", 0x6a0c94ac6c02ef44ull);
    if (!bad) std::puts("ok");
    return bad != 0;
}
