// Tiles of a large ground (engine/fledge/ground_stream.fdg, sparse_ground.fdg, authored_ground.fdg, snow_cover.fdg behind engine/world and
// engine/render): which stay loaded, how fine they are, how high they are, how snow on them looks. The digests are those of the C++ before.
// Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/render/TerraWeaveSnowVisualPolicy.h"
#include "engine/world/TerraWeaveSparseTerrainAuthoring.h"
#include "engine/world/TerraWeaveStreaming.h"
#include "engine/world/TerraWeaveWorldHeightSource.h"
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
void add(uint64_t& h, const RectCm& r) { add(h, r.minX), add(h, r.minZ), add(h, r.maxX), add(h, r.maxZ); }
template <class F> void tried(uint64_t& h, F f) {
    try { f(); } catch (const std::exception& e) { add(h, std::string(e.what())); }
}
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
int64_t between(Random& r, int64_t from, int64_t to) { return from + int64_t(r.below(uint32_t(to - from + 1))); }

uint64_t streaming(int rounds) {
    Random r(17);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        TerraStreamingSettings s;
        const bool wrong = r.below(20) == 0;
        s.tileSizeCm = int32_t(between(r, wrong ? 0 : 1600, 20000));
        s.collisionRadiusCm = int32_t(between(r, 0, 60000)), s.hysteresisCm = int32_t(between(r, 0, 8000));
        s.maxPinnedTiles = size_t(between(r, wrong ? 0 : 1, r.below(3) ? 80 : 512));
        s.grassRadiusCm = int32_t(between(r, 100, 9000)), s.grassDeadZoneCm = int32_t(between(r, 0, s.grassRadiusCm + (wrong ? 900 : 0)));
        s.grassSnapCm = int32_t(between(r, 1, s.grassRadiusCm));
        tried(h, [&] {
            TerraWeaveStreamingPlanner p(s);
            std::vector<TerraStreamObserver> eyes(r.below(5));
            const int64_t mid = r.below(4) ? 0 : r.below(2) ? 999960000 : -999960000;
            for (auto& e : eyes) e = {mid + between(r, -90000, 90000), between(r, -90000, 90000), int32_t(r.below(2) ? 0 : between(r, 1, 40000)), r.below(3)};
            for (int step = 0; step < 12; ++step) {
                tried(h, [&] {
                    const auto plan = p.update(eyes);
                    for (const auto& c : plan.pinnedCells) add(h, c.x), add(h, c.z);
                    add(h, plan.grassArea), add(h, uint8_t(plan.grassValid)), add(h, uint8_t(plan.pinnedChanged)), add(h, uint8_t(plan.grassMoved));
                    add(h, plan.entered), add(h, plan.left), add(h, plan.overflowTiles), add(h, plan.primaryXCm), add(h, plan.primaryZCm);
                });
                add(h, p.pinned().size());
                for (auto& e : eyes) e.xCm += between(r, -4000, 4000), e.zCm += between(r, -4000, 4000);
                if (!eyes.empty() && r.below(6) == 0) std::swap(eyes.front(), eyes.back());
                if (r.below(40) == 0) p.reset();
                if (r.below(60) == 0) eyes.push_back({between(r, -2000, 2000), 2000000000, 0, 0});
                if (r.below(60) == 0) eyes.push_back({0, 0, 100000000, 0});
            }
        });
    }
    return h;
}

uint64_t sparse(int rounds) {
    Random r(23);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const int32_t slope = int32_t(r.below(3) ? 0 : between(r, 1, 9));
        const int32_t metres = int32_t(16 << r.below(4)), step = int32_t(between(r, 1, 6)) * 100;
        EarthworksLayer ground(step, [=](int64_t x, int64_t z) { return int32_t(slope * (x / 400) - (z / 700) * (slope / 3)); });
        SparseTerrainAuthoring made(ground, metres);
        const int64_t mid = r.below(5) ? 0 : 99990000;
        for (int k = 0; k < 8; ++k) tried(h, [&] {
            EarthworkBrush b;
            b.centerXcm = mid + between(r, -9000, 9000), b.centerZcm = between(r, -9000, 9000), b.radiusCm = int32_t(between(r, r.below(9) ? 1 : 0, 3000));
            b.depthCm = int32_t(between(r, 0, 200)), b.mode = r.below(2) ? EarthworkMode::Dig : EarthworkMode::Fill;
            const auto change = made.paint(b);
            add(h, change.revision), add(h, change.vertices.size()), add(h, change.dirty);
        });
        for (int k = 0; k < 12; ++k) tried(h, [&] { add(h, uint8_t(made.ensure(mid + between(r, -30000, 30000), between(r, -30000, 30000)))); });
        auto cells = made.chunks();
        for (const auto& c : cells) add(h, c.x), add(h, c.z), add(h, uint8_t(made.contains({c.x + 1, 0, c.z})));
        SparseTerrainLod lod;
        lod.distancesCm = {between(r, 1000, 9000), between(r, 9000, 20000), between(r, 19000, 60000)};
        lod.flatProbeResolution = uint32_t(between(r, 2, 40));
        if (r.below(8) == 0) lod.resolutions[r.below(4)] = uint32_t(between(r, 0, 140));
        tried(h, [&] {
            const auto view = made.view(mid + between(r, -20000, 20000), between(r, -20000, 20000), lod, r.below(2) ? 0 : between(r, 3000, 60000));
            size_t baked = 0;
            for (const auto& v : view) {
                add(h, v.cell.x), add(h, v.cell.z), add(h, v.resolution), add(h, v.tier), add(h, uint8_t(v.flat));
                for (auto n : v.neighborResolution) add(h, n);
                if (++baked > 3) continue;
                auto wanted = v;
                if (r.below(9) == 0) wanted.neighborResolution[r.below(4)] = uint32_t(between(r, 1, 12));
                tried(h, [&] {
                    const auto patch = bakeSparseTerrainVisual(ground, wanted, metres);
                    for (auto y : patch.heightsCm) add(h, y);
                    for (const auto& t : patch.collision) add(h, t);
                    add(h, uint8_t(patch.presentationOnly));
                });
            }
        });
        if (r.below(4) == 0 && !cells.empty()) {
            if (r.below(2)) cells.push_back(cells[r.below(uint32_t(cells.size()))]);
            else std::reverse(cells.begin(), cells.end());
            if (r.below(5) == 0) cells[0].y = 1;
        }
        tried(h, [&] { made.restore(cells), add(h, made.chunkCount()); });
    }
    return h;
}

uint64_t authored(int rounds) {
    Random r(29);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const int32_t metres = int32_t(between(r, 1, 40));
        const int64_t side = metres * 100;
        AuthoredWorldHeightSnapshot ground(metres);
        const bool even = r.below(2);
        for (int32_t z = -2; z < 2; ++z) for (int32_t x = -2; x < 2; ++x) {
            if (r.below(8) == 0) continue;
            AuthoredHeightTileCm t;
            t.resolution = even ? 5 : uint32_t(between(r, 2, 9));
            for (uint32_t j = 0; j < t.resolution; ++j) for (uint32_t k = 0; k < t.resolution; ++k)
                t.heightsCm.push_back(even ? int32_t((x * 4 + int32_t(k)) * 7 - (z * 4 + int32_t(j)) * 5) : int32_t(between(r, -3000, 3000)));
            ground.setTile({x, 0, z}, t);
        }
        for (int k = 0; k < 60; ++k) {
            const int64_t x = between(r, -3 * side, 3 * side), z = between(r, -3 * side, 3 * side), u = between(r, 0, 65535), v = between(r, 0, 65535);
            add(h, ground.sample(x, z).value_or(-77777));
            add(h, ground.sampleQ16(x * 65536 + u, z * 65536 + (r.below(3) ? v : 0)).value_or(-77777));
            if (const auto s = ground.continuousSlopeQ16(x * 65536 + u, z * 65536 + v, between(r, 0, 500), int32_t(between(r, 0, 101)))) add(h, s->first), add(h, s->second);
            const RectCm area{x, z, x + between(r, -5, 4 * side), z + between(r, 0, 4 * side)};
            add(h, uint8_t(ground.coversRect(area.minX, area.minZ, area.maxX, area.maxZ)));
            std::vector<RectCm> parts;
            add(h, uint8_t(ground.coveredRectsIn(area, parts, r.below(4) ? 1024 : r.below(9))));
            for (const auto& p : parts) add(h, p);
        }
        tried(h, [&] { ground.sample(1000000001, 0); });
        tried(h, [&] { ground.sampleQ16(0, 1000000001ll * 65536); });
    }
    return h;
}

uint64_t snow(int rounds) {
    Random r(31);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        const uint32_t n = uint32_t(between(r, 1, 20));
        std::vector<uint16_t> depth(n * n + (r.below(20) == 0));
        for (auto& d : depth) d = uint16_t(r.below(3) ? r.below(9) : r.below(2000) ? 0 : 20001);
        std::vector<uint8_t> out{7};
        add(h, uint8_t(snowTerrainBuckets(depth, n, out)));
        for (auto b : out) add(h, b);
        const float high = r.below(9) ? float(r.below(2000)) * .001f : r.below(2) ? std::numeric_limits<float>::infinity() : std::numeric_limits<float>::quiet_NaN();
        add(h, uint8_t(snowBuriesGrass(high, int32_t(between(r, -5, 200)), r.below(2))));
    }
    return h;
}

template <class F> void time(const char* what, int many, F f) {
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < many; ++i) f(i);
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / many);
}
void times() {
    TerraWeaveStreamingPlanner p;
    size_t all = 0;
    time("a plan for one eye", 20000, [&](int i) { const TerraStreamObserver e{i * 40, 0}; all += p.update({&e, 1}).pinnedCells.size(); });
    std::vector<TerraStreamObserver> eyes(32);
    for (size_t i = 0; i < 32; ++i) eyes[i] = {int64_t(i) * 9000, int64_t(i % 5) * 7000, 0, uint32_t(i % 3)};
    time("a plan for 32 eyes", 2000, [&](int) { for (auto& e : eyes) e.xCm += 50; all += p.update(eyes).pinnedCells.size(); });
    EarthworksLayer ground(100, [](int64_t x, int64_t) { return x > 0 ? int32_t(x / 100) : 0; });
    SparseTerrainAuthoring made(ground, 64);
    for (int z = -20; z < 20; ++z) for (int x = -20; x < 20; ++x) made.ensure(x * 6400, z * 6400);
    time("1600 tiles seen, flat or not is known", 500, [&](int i) { all += made.view(i * 10, 0).size(); });
    time("which of 1600 tiles are flat", 5, [&](int) { made.invalidateFlatness(), all += made.view(0, 0).size(); });
    time("a tile for the eye, 33 corners", 2000, [&](int) { all += bakeSparseTerrainVisual(ground, {{1, 0, 1}, 33, 0, false, {17, 9, 0, 5}}, 64).heightsCm[5]; });
    AuthoredWorldHeightSnapshot made2(64);
    for (int z = -8; z < 8; ++z) for (int x = -8; x < 8; ++x) made2.setTile({x, 0, z}, {33, std::vector<int32_t>(33 * 33, 5)});
    time("a height", 1000000, [&](int i) { all += *made2.sample(i % 40000, -i % 40000); });
    time("a height between centimetres", 1000000, [&](int i) { all += *made2.sampleQ16(i * 777ll, -i * 777ll); });
    time("a slope", 100000, [&](int i) { all += made2.continuousSlopeQ16(i * 777ll, -i * 777ll)->first; });
    std::vector<RectCm> parts;
    time("tiles in a rectangle", 20000, [&](int) { made2.coveredRectsIn({-9000, -9000, 9000, 9000}, parts), all += parts.size(); });
    std::vector<uint16_t> depth(33 * 33, 3);
    std::vector<uint8_t> out;
    time("snow of a tile", 20000, [&](int) { snowTerrainBuckets(depth, 33, out), all += out[7]; });
    std::printf("(%zu)\n", all);
}
} // namespace

int main(int argc, char**) {
    same("streaming", streaming(3000), 0xb328417b14b68448ull);
    same("sparse", sparse(600), kDeterministicSimulation ? 0x54bd47ecdc720c5full : 0x40a65eb668befa3cull);
    same("authored", authored(400), 0xa0439e5fe16bf4f4ull);
    same("snow", snow(4000), 0x203faed3fac6ce7eull);
    if (argc > 1) times();
    std::printf(failed ? "FAILED\n" : "PASS\n");
    return failed ? 1 : 0;
}
