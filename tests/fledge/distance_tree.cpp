// Trees of triangles that know how far the nearest one is: built, moved, packed for the card. The recorded results are those of the C++ before.
// Which half a triangle is in is fixed, its place within a leaf is not: leaves are compared as sets.
#include "engine/render/LumaWeaveHybridSdfBvhController.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace nemi::render::hybrid;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static double real(double lo, double hi) { return lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u)); }

static uint32_t hash = 2166136261u;
static void add(double v) {
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}

static SdfVec3 point(double size, bool steps) {
    const double x = real(-size, size), y = real(-size, size), z = real(-size, size);
    return steps ? SdfVec3{std::floor(x), std::floor(y), std::floor(z)} : SdfVec3{x, y, z};
}
static std::vector<SdfTriangle> scene(uint32_t count, double size, bool steps) {
    std::vector<SdfTriangle> out(count);
    for (auto& t : out) {
        const double wide = chance(10) ? size : 1;
        t.a = point(size, steps);
        const auto b = point(wide, steps), c = point(wide, steps);
        t.b = t.a + b, t.c = t.a + c;
        if (chance(5)) t.c = t.b;
        if (chance(2)) t.b = t.c = t.a;
    }
    return out;
}
static void packed(const std::optional<SdfGpuBvhPacket>& p) {
    add(bool(p));
    if (!p) return;
    add(p->coordinateError), add(p->origin.x), add(p->originKnown), add(double(p->nodes.size())), add(double(p->triangles.size()));
    for (const auto& n : p->nodes) {
        for (int i = 0; i < 4; ++i) add(n.lo[i]), add(n.hi[i]);
        const uint32_t count = n.links[1];
        for (uint32_t v : {count ? n.links[0] : 0u, count, n.links[2], n.links[3]}) add(v);
        std::vector<std::array<float, 12>> leaf(count);
        for (uint32_t i = 0; i < count; ++i) std::memcpy(leaf[i].data(), &p->triangles[n.links[0] + i], 48);
        std::sort(leaf.begin(), leaf.end());
        for (const auto& t : leaf)
            for (float v : t) add(v);
    }
}
static void ask(const SdfBvh& tree, double size) {
    for (int i = 0; i < 12; ++i) {
        const bool steps = chance(30);
        const auto p = point(chance(10) ? 2e9 : size * 1.5, steps);
        const auto d = tree.nearest(p, chance(20) ? below(40) : 100000);
        add(d ? *d : -1);
    }
}

static void trees() {
    for (int k = 0; k < 600; ++k) {
        const double size = chance(20) ? 1e5 : chance(10) ? 2e6 : 40;
        const uint32_t count = chance(10) ? below(4) : chance(80) ? below(300) : below(6000);
        auto tris = scene(count, size, chance(40));
        if (count && chance(5)) tris[below(count)].b.y = chance(50) ? NAN : 2e9;
        SdfBvh tree;
        add(tree.build(tris, chance(10) ? below(100000) : 1ull << 40u));
        add(tree.qualityCost());
        ask(tree, size);
        const uint64_t budget = chance(10) ? below(50000) : 1ull << 40u;
        packed(tree.exportGpu(point(10, budget % 2 == 0), budget));
        for (auto& t : tris)
            if (chance(50)) t.a.x += real(-3, 3), t.c.z += 1;
        if (chance(5)) tris.push_back({});
        add(tree.refit(tris));
        add(tree.qualityCost());
        ask(tree, size);
        packed(tree.exportGpu({}, 1ull << 40u));
    }
}

static void moves() {
    for (int k = 0; k < 400; ++k) {
        SdfBvhController c;
        const bool steps = chance(40);
        auto tris = scene(1 + below(200), 40, steps);
        uint64_t topology = 1, geometry = chance(10) ? UINT64_MAX - 5 : 1;
        for (int i = 0; i < 25; ++i) {
            if (chance(70)) ++geometry;
            if (chance(10)) ++topology, tris = scene(1 + below(200), 40, false);
            if (chance(30))
                for (auto& t : tris) t.b.x += real(-2, 6);
            const uint64_t g = chance(5) ? geometry - 1 : chance(3) ? 0 : geometry;
            const bool allowed = chance(70);
            const double ratio = chance(5) ? 1 : chance(5) ? NAN : real(1.01, 1.6);
            const uint64_t shape = chance(3) ? 0 : topology, budget = chance(5) ? below(20000) : 1u << 30u;
            add(double(int(c.update(tris, shape, g, budget, allowed, ratio))));
            add(double(c.revision()));
            ask(c.bvh(), 40);
        }
        packed(c.bvh().exportGpu({1, 2, 3}, 1ull << 40u));
    }
}

static void far() {
    for (int k = 0; k < 20000; ++k) {
        const bool steps = chance(50);
        const auto t = scene(1, chance(50) ? 3 : 1000, steps)[0];
        SdfBvh tree;
        if (k % 5 == 0) add(tree.build({t}, 1000) ? *tree.nearest(point(3, false), 1) : -1);
    }
}

template <class F> static void timed(const char* what, int times, F&& f) {
    double best = 1e30;
    for (int turn = 0; turn < 7; ++turn) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < times; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / times);
    }
    std::printf("%-40s%12.0f ns\n", what, best);
}
static void times() {
    for (uint32_t count : {200u, 20000u}) {
        std::printf("%u triangles\n", count);
        const auto tris = scene(count, 60, false);
        const int n = count > 1000 ? 5 : 500;
        SdfBvh tree;
        volatile double out = 0;
        timed("build", n, [&](int) { out = tree.build(tris, 1ull << 40u); });
        timed("move", n, [&](int) { out = tree.refit(tris); });
        timed("cost", n, [&](int) { out = tree.qualityCost(); });
        timed("pack", n, [&](int) { out = tree.exportGpu({}, 1ull << 40u)->coordinateError; });
        std::vector<SdfVec3> at(1000);
        for (auto& p : at) p = point(60, false);
        timed("nearest", 1000, [&](int i) { out = *tree.nearest(at[size_t(i)], 100000); });
    }
}

int main() {
    trees();
    expect("trees", 0x8c5a33c6);
    moves();
    expect("moves", 0x9ee14d74);
    far();
    expect("one triangle", 0xc67f854a);
    if (std::getenv("NEMI_TIME")) times();
    if (!failed) std::puts("ok");
    return failed;
}
