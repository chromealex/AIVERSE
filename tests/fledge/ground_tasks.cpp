// What a large ground has to do when it changes or the eye moves (engine/fledge/ground_tasks.fdg behind engine/world/TerraWeaveTerrainTasks.h). The
// digests are those of the C++ before, whose lines lay in TerraWeaveTerrainRuntime.h. Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/TerraWeaveTerrainTasks.h"
#include <chrono>
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
int failed = 0;
constexpr uint64_t kStart = 1469598103934665603ull;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
void add(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
int64_t between(Random& r, int64_t from, int64_t to) { return from + int64_t(r.below(uint32_t(to - from + 1))); }
world::Cell tile(Random& r, int reach) {
    const int x = int(between(r, -reach, reach));
    return {x, 0, int(between(r, -reach, reach))};
}
std::set<world::Cell> tiles(Random& r, uint32_t most, int reach) {
    std::set<world::Cell> out;
    for (uint32_t n = r.below(most); n > 0; --n) out.insert(tile(r, reach));
    return out;
}
RectCm rect(Random& r, int64_t reach, int64_t wide) {
    const int64_t x = between(r, -reach, reach), z = between(r, -reach, reach), w = between(r, 0, wide);
    return {x, z, x + w, z + between(r, 0, wide)};
}

uint64_t touches(int rounds) {
    Random r(2);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const auto all = tiles(r, 60, 6);
        const std::vector<world::Cell> list(all.begin(), all.end());
        const int metres = 16 + int(r.below(300)), step = r.below(3) ? 0 : 25 + int(r.below(900));
        std::vector<RectCm> rects(r.below(4));
        for (auto& a : rects) {
            a = rect(r, 6 * metres * 100, 90 * metres);
            if (r.below(3) == 0) a.minX = a.maxX = metres * 100 * between(r, -3, 3);
        }
        for (const auto& c : touchedTerrainTiles(list, metres, step, rects, step || r.below(2))) add(h, c.x), add(h, c.z);
        add(h, uint8_t(1));
    }
    return h;
}
uint64_t grass(int rounds) {
    Random r(3);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        std::vector<GrassPatch> all(r.below(120));
        for (size_t k = 0; k < all.size(); ++k) {
            all[k].key = k * 7919 % 128 + 1, all[k].bounds = rect(r, 4000, 900);
            if (k && r.below(4) == 0) all[k].bounds = all[k - 1].bounds;
        }
        auto area = rect(r, 3000, 5000);
        ++area.maxX, ++area.maxZ;
        for (const auto& p : nearestGrassPatches(all, area, r.below(60))) add(h, p.key), add(h, p.bounds.minX);
        add(h, uint8_t(1));
    }
    return h;
}
uint64_t queues(int rounds) {
    Random r(4);
    uint64_t h = kStart;
    TerrainTileRevisions pending, deferred;
    std::set<world::Cell> here;
    for (int i = 0; i < rounds; ++i) {
        if (r.below(50) == 0) pending.clear(), deferred.clear(), here.clear();
        const uint64_t now = 100 + uint64_t(i);
        for (const auto& c : here)
            if (r.below(3) == 0) pending[c] = now - r.below(9);
        if (r.below(9) == 0) deferred[tile(r, 4)] = now - r.below(9);
        const auto needed = tiles(r, 40, 4);
        replanTerrainQueue(needed, std::vector<world::Cell>(here.begin(), here.end()), now, pending, deferred);
        for (const auto* m : {&pending, &deferred}) {
            for (const auto& [c, v] : *m) add(h, c.x), add(h, c.z), add(h, v);
            add(h, uint8_t(2));
        }
        for (auto at = pending.begin(); at != pending.end();)
            if (r.below(2)) here.insert(at->first), at = pending.erase(at);
            else ++at;
        if (r.below(2)) std::erase_if(here, [&](const world::Cell& c) { return !needed.contains(c); });
    }
    return h;
}
uint64_t names(int rounds) {
    Random r(5);
    uint64_t h = kStart;
    int fine = 0;
    world::SpatialWorld spatial;
    std::set<uint32_t> taken;
    for (int k = 0; k < 12; ++k) taken.insert(1 + r.below(60000));
    taken.insert(UINT32_MAX);
    for (uint32_t id : taken) spatial.add({id, {Vec3{}, Vec3{1_fx, 1_fx, 1_fx}}});
    for (int i = 0; i < rounds; ++i) {
        const uint32_t each = 100 + r.below(400);
        std::vector<SnowTileReservation> all(r.below(12));
        const uint32_t base = r.below(8) ? 1 + r.below(50000) : UINT32_MAX - 3000;
        for (size_t k = 0; k < all.size(); ++k) {
            auto& t = all[k];
            t.needed = k < all.size() * 3 / 4, t.cell = {int(k), 0, 0}, t.firstId = base + uint32_t(k) * (each + r.below(3)) - (r.below(80) == 0);
            t.triangles = r.below(150) ? 1 + r.below(each) : r.below(2) * 600;
            t.legal = r.below(150) != 0;
            if (!t.needed || r.below(2)) t.current.emplace(t.firstId + (r.below(150) == 0), r.below(150) ? 1 + r.below(each) : each + 1);
        }
        if (r.below(20) == 0)
            for (auto& t : all) t.triangles *= 3000;
        try {
            checkSnowReservations(all, r.below(30) ? each : 1u << 30, spatial);
            ++fine, add(h, uint8_t(1));
        } catch (const std::exception& e) { add(h, std::string(e.what())); }
    }
    std::printf("%d of %d fine\n", fine, rounds);
    return h;
}
uint64_t boxes(int rounds) {
    Random r(6);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const auto c = tile(r, 3000);
        const int metres = 16 + int(r.below(100)), step = 50 + int(r.below(900));
        size_t left = r.below(9) ? 100000 : 200;
        const uint64_t seed = r.next();
        const auto high = [&](int64_t x, int64_t z) { return int32_t((uint64_t(x) * 73856093 ^ uint64_t(z) * 19349663 ^ seed) % 9000) - 4000; };
        const auto got = terrainTileHeights(c, metres, step, left, high);
        add(h, uint64_t(left)), add(h, uint8_t(got.has_value()));
        if (!got) continue;
        TerrainPatchRenderOriginCm o;
        o.x = between(r, -90000000, 90000000), o.y = between(r, -9000, 9000), o.z = between(r, -90000000, 90000000);
        const auto b = terrainTileBounds(c, metres, *got, o);
        add(h, got->first), add(h, got->second), add(h, b.lo.x), add(h, b.lo.y), add(h, b.lo.z), add(h, b.hi.x), add(h, b.hi.y), add(h, b.hi.z);
    }
    return h;
}
uint64_t changes(int rounds) {
    Random r(7);
    uint64_t h = kStart;
    std::vector<TerrainPatchDirtyRegion> kept;
    for (int i = 0; i < rounds; ++i) {
        std::vector<TerrainPatchDirtyRegion> more(r.below(5));
        for (auto& d : more) {
            d.cell = tile(r, 1), d.bounds = {int64_t(r.below(2)), 0, 5, 5 + int64_t(r.below(2))};
            d.sourceRevision = r.below(9), d.surfaceEpoch = r.below(3);
        }
        if (r.below(20) == 0) kept.clear();
        keepTerrainChanges(kept, more);
        for (const auto& d : kept) add(h, d.cell.x), add(h, d.cell.z), add(h, d.bounds.minX), add(h, d.bounds.maxZ), add(h, d.sourceRevision), add(h, d.surfaceEpoch);
    }
    return h;
}

template <class F> void timed(const char* what, int n, F f) {
    f();
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) f();
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
}
void times() {
    std::vector<world::Cell> all;
    std::set<world::Cell> needed;
    for (int x = 0; x < 16; ++x)
        for (int z = 0; z < 16; ++z) all.push_back({x, 0, z}), needed.insert({x + 1, 0, z});
    size_t n = 0;
    const RectCm area{1000, 1000, 9000, 9000};
    timed("256 tiles and a change", 5000, [&] { n += touchedTerrainTiles(all, 32, 0, {&area, 1}, false).size(); });
    timed("256 tiles, the eye moves", 2000, [&] {
        TerrainTileRevisions a, b;
        replanTerrainQueue(needed, all, 5, a, b), n += a.size();
    });
    Random r(1);
    std::vector<GrassPatch> grass(400);
    for (auto& g : grass) g.key = r.next(), g.bounds = rect(r, 9000, 900);
    timed("400 pieces of grass", 2000, [&] { n += nearestGrassPatches(grass, {-5000, -5000, 5000, 5000}, 64).size(); });
    timed("heights of a tile", 2000, [&] {
        size_t left = 100000;
        n += size_t(terrainTileHeights({3, 0, 4}, 32, 100, left, [](int64_t x, int64_t z) { return int32_t(x ^ z); })->second);
    });
    std::printf("%zu\n", n);
}
} // namespace

int main(int n, char**) {
    same("touched", touches(20000), 0xe3053e9d2502835bull);
    same("grass", grass(5000), 0x666c94fce8185bf4ull);
    same("queue", queues(20000), 0x970c5dc4808da5c4ull);
    same("names", names(20000), 0x7158018a187d8b02ull);
    same("boxes", boxes(3000), 0xb1498aaf17bc7867ull);
    same("changes", changes(20000), 0xa84293c6afc96abfull);
    if (n > 1) times();
    return failed;
}
