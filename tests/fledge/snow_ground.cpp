// Snow on flat ground, its tracks and the tiles of the ground (snow_grid.fdg, snow_ground.fdg, terrain_patch.fdg) give what the C++ gave
// before. With an argument it also measures.
#include "engine/world/TerraWeaveSnowTerrainBinding.h"
#include "engine/world/TerraWeaveTerrainPatch.h"
#include <chrono>
#include <cstdio>
#include <random>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
struct Digest {
    uint64_t v = 1469598103934665603ull;
    void add(int64_t x) { v = (v ^ uint64_t(x)) * 1099511628211ull; }
};
struct Row { int64_t x, z; int depth; };
struct Dice {
    std::mt19937_64 g{20261229};
    int64_t in(int64_t a, int64_t b) { return a + int64_t(g() % uint64_t(b - a + 1)); }
};
std::vector<SnowTrackValue> values(const std::vector<Row>& rows) {
    std::vector<SnowTrackValue> out;
    for (const auto& r : rows) if (std::none_of(out.begin(), out.end(), [&](const auto& o) { return o.x == r.x && o.z == r.z; })) out.push_back({r.x, r.z, r.depth});
    orderSnowTracks(out);
    return out;
}
void add(Digest& d, const SnowRefinementPlan& p) { for (const auto& t : p.marked) d.add(t.x), d.add(t.z), d.add(t.fineEdges); }
void add(Digest& d, const std::vector<RectCm>& rects) {
    d.add(int64_t(rects.size()));
    for (const auto& r : rects) d.add(r.minX), d.add(r.minZ), d.add(r.maxX), d.add(r.maxZ);
}
void add(Digest& d, const TerrainPatch& p) {
    for (int h : p.heightsCm) d.add(h);
    for (int s : p.snowDepthCm) d.add(s);
    for (const auto& t : p.collision) for (const Vec3& v : {t.a, t.b, t.c}) d.add(int64_t(v.x.bits())), d.add(int64_t(v.y.bits())), d.add(int64_t(v.z.bits()));
}

SnowHeightField field(Dice& r, int side, int parts, int tracks) {
    SnowHeightField f;
    f.originX = int32_t(r.in(-side, 2));
    f.originZ = int32_t(r.in(-side, 2));
    f.width = side;
    f.height = side + 1;
    f.cellMetres = int32_t(r.in(1, 20));
    f.depthsCm.resize(size_t(f.width) * f.height);
    for (auto& d : f.depthsCm) d = uint16_t(r.in(0, 3) ? r.in(0, 300) : 0);
    f.tracks.subdivisions = uint32_t(parts);
    std::vector<Row> rows, means;
    for (int i = 0; i < tracks; ++i) {
        const int64_t x = (f.originX + side / 2) * int64_t(parts) + r.in(-40, 40), z = (f.originZ + side / 2) * int64_t(parts) + r.in(-40, 40);
        rows.push_back({x, z, int(r.in(0, 60))});
    }
    for (int i = 0; i < 4; ++i) means.push_back({f.originX + r.in(0, side), f.originZ + r.in(0, side), int(r.in(1, 9))});
    f.tracks.depressions = values(rows);
    f.tracks.meanCorrections = values(means);
    return f;
}

uint64_t grids() {
    Digest d;
    for (uint32_t base : {2u, 3u, 5u, 9u, 17u, 33u, 65u}) for (uint32_t ratio = 1; ratio < 10; ++ratio) for (int edges = 0; edges < 17; ++edges) {
        const uint32_t fine = (base - 1) * ratio + 1 + (edges == 7 && ratio == 3);
        d.add(snowNestedTriangleCount(base, fine, uint8_t(edges)));
        d.add(visitSnowNestedTriangles(base, fine, uint8_t(edges), [&](SnowGridTriangle t) { d.add(t.a), d.add(t.b), d.add(t.c); }));
    }
    for (int edges = 0; edges < 16; ++edges)
        d.add(visitSnowNestedTrianglesLimited(2, 129, uint8_t(edges), 128, [&](SnowGridTriangle t) { d.add(t.a), d.add(t.b), d.add(t.c); }));
    return d.v;
}

uint64_t snow() {
    Digest d;
    Dice r;
    for (int k = 0; k < 300; ++k) {
        const int parts = k % 7 ? int(r.in(2, 128)) : 0;
        const auto a = field(r, int(r.in(1, 12)), parts, parts ? int(r.in(0, 200)) : 0);
        auto b = a;
        for (int i = 0; i < 5; ++i) b.depthsCm[size_t(r.in(0, int64_t(b.depthsCm.size()) - 1))] = uint16_t(r.in(0, 300));
        if (parts) b.tracks = field(r, 5, parts, int(r.in(0, 200))).tracks;
        const int64_t step = a.cellMetres * 100, x0 = a.originX * step - 2 * step, z0 = a.originZ * step - 2 * step, wide = (a.width + 4) * step;
        for (int i = 0; i < 500; ++i) {
            const int64_t x = x0 + r.in(0, wide), z = z0 + r.in(0, wide);
            d.add(a.offsetCm(x, z));
            d.add(a.SnowHeightLattice::offsetCm(x, z));
            d.add(b.tracks.offsetCm(150, x, z, b.cellMetres));
        }
        const auto dirty = snowLatticeDirty(a, b);
        d.add(bool(dirty));
        std::vector<RectCm> all = dirty ? *dirty : std::vector<RectCm>{};
        d.add(appendSnowTrackDirty(a.tracks, b.tracks, a.cellMetres, all));
        add(d, all);
        const auto plan = freezeSnowRefinementPlan(a, 5, int32_t(r.in(16, 40)), {.factor = uint32_t(r.in(2, 8)), .reservedIdsPerTile = 4096, .maxMarkedTiles = uint32_t(r.in(1, 60))});
        d.add(bool(plan));
        if (plan) add(d, *plan);
        SnowRefinementPlan own;
        initSnowRefinementPlan(9, 16, {.factor = 4, .reservedIdsPerTile = 2048, .maxMarkedTiles = 60}, own);
        for (int i = 0; i < 6; ++i) {
            const int64_t x = r.in(-9000, 9000), z = r.in(-9000, 9000), w = r.in(0, 3300), h = r.in(0, 3300);
            auto next = own;
            const bool good = markSnowRefinementRect(next, x, z, x + w, z + h);
            d.add(good);
            if (good) own = next;
        }
        add(d, own);
        d.add(own.valid());
        for (int i = 0; i < 20; ++i) {
            const auto t = own.tile(int32_t(r.in(-9, 9)), int32_t(r.in(-9, 9)));
            d.add(t.resolution), d.add(t.fineEdges);
        }
    }
    return d.v;
}

EarthworksLayer ground(int spacing) {
    EarthworksLayer e(spacing, [](int64_t x, int64_t z) { return int32_t((x / 7 * 13 + z / 11 * 5) % 4001 - (x ^ z) % 97); });
    for (int i = -9; i < 9; ++i) e.sculpt({.centerXcm = i * 1700, .centerZcm = i * 900, .radiusCm = 900, .depthCm = 150, .mode = i & 1 ? EarthworkMode::Dig : EarthworkMode::Fill});
    return e;
}

uint64_t patches() {
    Digest d;
    Dice r;
    for (int spacing : {25, 100, 333, 1000}) {
        const auto earth = ground(spacing);
        for (int k = 0; k < 12; ++k) {
            const uint32_t base = uint32_t(r.in(1, 8)) * 2 + 1;
            const uint32_t factor = k % 3 ? uint32_t(r.in(2, 5)) : 1;
            const auto bare = bakeEarthworksTerrainPatch(earth, {int(r.in(-3, 3)), 0, int(r.in(-3, 3))}, int32_t(r.in(16, 200)), (base - 1) * factor + 1);
            add(d, bare);
            const bool snow = factor > 1 || k & 1;
            const auto high = composeTerrainHeightOverlay(bare, 3, [&](int64_t x, int64_t z) { return int32_t(std::abs(x * 3 + z) % 500) - (snow ? 0 : 200); }, snow,
                                                          factor > 1 ? base : 0, factor > 1 ? uint8_t(r.in(0, 15)) : 0);
            add(d, high);
        }
        d.add(earth.revision() != 0);
    }
    int thrown = 0;
    const auto refused = [&](auto&& f) { try { f(); } catch (const std::exception&) { ++thrown; } };
    const EarthworksLayer tall(100, [](int64_t x, int64_t) { return int32_t(x > 500 ? 1000001 : 0); });
    const EarthworksLayer broken(100, [](int64_t, int64_t) -> int32_t { throw std::runtime_error("no ground"); });
    const auto flat = bakeEarthworksTerrainPatch(tall, {-1, 0, 0}, 16, 3);
    refused([&] { bakeEarthworksTerrainPatch(tall, {0, 0, 0}, 16, 3); });
    refused([&] { bakeEarthworksTerrainPatch(broken, {0, 0, 0}, 16, 3); });
    refused([&] { bakeEarthworksTerrainPatch(tall, {-62501, 0, 0}, 16, 3); });
    refused([&] { composeTerrainHeightOverlay(flat, 1, [](int64_t, int64_t) { return -1; }, true); });
    refused([&] { composeTerrainHeightOverlay(flat, 1, [](int64_t, int64_t) { return 1000001; }); });
    refused([&] { composeTerrainHeightOverlay(flat, 1, [](int64_t, int64_t) { return 1; }, true, 2, 16); });
    d.add(thrown);
    return d.v;
}

template <class F> double micros(F&& f) {
    double best = 1e9;
    for (int k = 0; k < 15; ++k) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}
} // namespace

int main(int argc, char**) {
    int bad = 0;
    const auto check = [&](const char* name, uint64_t got, uint64_t want) {
        std::printf("%s %016llx\n", name, static_cast<unsigned long long>(got));
        if (got != want) ++bad, std::printf("FAILED %s, expected %016llx\n", name, static_cast<unsigned long long>(want));
    };
    check("grids", grids(), 0xe309dae32ed86f0e);
    check("snow", snow(), 0x6971eee4852074c0);
    check("patches", patches(), 0x4b741aa7aa2fc08e);
    if (argc > 1) {
        Dice r;
        int64_t seen = 0;
        std::printf("fine tile of 65 %.1f us\n", micros([&] { visitSnowNestedTriangles(9, 65, 5, [&](SnowGridTriangle t) { seen += t.b; }); }));
        const auto a = field(r, 64, 32, 2000), b = field(r, 64, 32, 2000);
        auto c = a;
        c.tracks = b.tracks;
        const int64_t mid = (a.originX + 32) * a.cellMetres * 100, up = (a.originZ + 32) * a.cellMetres * 100, one = std::max(1, a.cellMetres * 100 / 32);
        std::printf("height with tracks %.1f ns\n", micros([&] { for (int i = 0; i < 1000; ++i) seen += a.offsetCm(mid + i % 40 * one - 20 * one, up + i / 40 * one); }));
        std::printf("height without %.1f ns\n", micros([&] { for (int i = 0; i < 1000; ++i) seen += a.SnowHeightLattice::offsetCm(mid + i * 7, up + i * 5); }));
        std::printf("what changed %.1f us\n", micros([&] { std::vector<RectCm> out; seen += appendSnowTrackDirty(a.tracks, c.tracks, a.cellMetres, out); }));
        std::printf("tiles for 2000 tracks %.1f us\n", micros([&] { seen += bool(freezeSnowRefinementPlan(a, 9, 16, {.factor = 4, .reservedIdsPerTile = 2048})); }));
        for (int spacing : {25, 100}) {
            const auto earth = ground(spacing);
            TerrainPatch p;
            std::printf("tile of 65 on %d cm %.0f us", spacing, micros([&] { p = bakeEarthworksTerrainPatch(earth, {0, 0, 0}, 64, 65); }));
            std::printf(", snow on it %.0f us\n", micros([&] { seen += int64_t(composeTerrainHeightOverlay(p, 1, [&](int64_t x, int64_t z) { return a.offsetCm(x, z); }, true, 9, 3).collision.size()); }));
        }
        std::printf("%d\n", int(seen & 1));
    }
    std::printf(bad ? "FAILED\n" : "snow on the ground is as it was\n");
    return bad != 0;
}
