// Grids of light probes: where they are, their pictures, how they move and share rays. The recorded results are those of the C++ before.
#include "engine/render/LumaWeaveDdgiAdaptiveBudget.h"
#include "engine/render/LumaWeaveDdgiCascades.h"
#include "engine/render/LumaWeaveDdgiScroll.h"
#ifdef PROBES_OLD
#include "engine/render/LumaWeaveDdgiIrradianceDispatch.h"
#endif
#include <chrono>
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
static void add(uint64_t bits) {
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void addReal(double v) {
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    add(v != v ? 1u : bits);
}
static int failed = 0;
static void expect(const char* what, uint32_t want) {
    if (hash != want) std::printf("FAIL %s: %08x, want %08x\n", what, hash, want), failed = 1;
    hash = 2166136261u;
}
static double spoilt(double v) {
    const double wrong[] = {NAN, INFINITY, -1, 0, 1e300, 1e18};
    return chance(2) ? wrong[below(6)] : v;
}
static void add(const DdgiAtlasLayout& a) {
    for (const uint32_t v : {a.probes, a.resolution, a.stride, a.columns, a.rows, a.width, a.height}) add(v);
    add(a.bytes);
}
static void add(const DdgiVolumeDesc& d) {
    add(d.grid), add(d.volume), add(d.cascade), addReal(d.spacing);
    for (int i = 0; i < 3; ++i) addReal(d.origin[i]), add(d.dimensions[i]);
}
static void add(const DdgiVolume& v) {
    add(v.size()), add(v.revision()), add(v.offsetRevision());
    for (uint32_t i = 0; i < v.size(); ++i) {
        const auto& p = *v.probe(i);
        for (const float o : p.offset) addReal(o);
        addReal(p.confidence), add(p.state), add(p.lastUpdate);
    }
}

static void pictures() {
    for (int i = 0; i < 20000; ++i) {
        DdgiAtlasLayout a;
        const uint32_t probes = chance(10) ? below(3) : 1 + below(100000), side = below(70), most = chance(50) ? 4096 : below(20000);
        const uint64_t budget = chance(80) ? 1u << 30u : below(1u << 24u);
        add(uint64_t(planDdgiAtlas(probes, side, most, budget, a)));
        if (chance(10)) {
            uint32_t* const parts[] = {&a.probes, &a.resolution, &a.stride, &a.columns, &a.rows, &a.width, &a.height};
            *parts[below(7)] += 1;
        }
        if (chance(3)) a.bytes += 8;
        add(a), add(uint64_t(validDdgiAtlas(a)));
        uint32_t x = 0, y = 0;
        add(uint64_t(a.tile(below(100000), x, y))), add(x), add(y);
    }
    expect("pictures", 0xace4e992);
}

static void levels() {
    uint32_t good = 0;
    for (int i = 0; i < 20000; ++i) {
        const std::array<double, 3> eye{spoilt(real(-1e4, 1e4)), spoilt(real(-1e4, 1e4)), spoilt(real(-1e4, 1e4))};
        const std::array<uint32_t, 3> dims{chance(3) ? below(3) : 2 + below(30), 2 + below(20), chance(1) ? 4000000000u : 2 + below(30)};
        const double spacing = spoilt(real(.1, 4));
        const uint32_t count = chance(3) ? below(20) : 1 + below(6), light = 4 + below(8), depth = 8 + below(12);
        const uint64_t budget = chance(80) ? 1ull << 34u : uint64_t(below(1u << 28u)), grid = chance(1) ? 0 : 1 + below(9), volume = chance(1) ? UINT64_MAX - below(4) : below(200);
        std::vector<DdgiCascadePlan> out;
        const bool ok = planDdgiCascades(grid, volume, eye, dims, spacing, count, light, depth, 8192, budget, out);
        add(uint64_t(ok)), add(out.size());
        good += ok;
        for (const auto& p : out) {
            add(p.volume), add(p.irradiance), add(p.visibility), add(p.bytes);
            for (int k = 0; k < 4; ++k) {
                const std::array<double, 3> at{spoilt(eye[0] + real(-9, 9) * spacing), eye[1] + real(-9, 9) * spacing, eye[2] + real(-9, 9) * spacing};
                addReal(ddgiCascadeWeight(p.volume, at, spoilt(real(.1, 4))));
            }
        }
    }
    if (good < 8000) std::printf("FAIL: only %u good levels\n", good), failed = 1;
    expect("levels", 0xa5e76bc2);
}

static void moves() {
    uint32_t good = 0;
    for (int i = 0; i < 4000; ++i) {
        DdgiVolumeDesc d;
        d.grid = 1 + below(5), d.volume = 1 + below(5), d.cascade = below(3);
        d.dimensions = {1 + below(9), 1 + below(9), 1 + below(9)};
        d.spacing = chance(50) ? .5 : real(.1, 3);
        for (auto& o : d.origin) o = spoilt(real(-100, 100));
        if (chance(3)) d.dimensions[below(3)] = 0;
        if (chance(3)) d.grid = 0;
        DdgiVolume v;
        const bool ok = v.initialize(d, chance(95) ? 1u << 20u : below(20000));
        add(uint64_t(ok));
        if (!ok) continue;
        add(uint64_t(v.advanceRevision(below(3))));
        for (int k = 0; k < 6; ++k) {
            const std::array<double, 3> off{spoilt(real(-.3, .3) * d.spacing), real(-.3, .3) * d.spacing, chance(20) ? 0 : real(-.3, .3) * d.spacing};
            const uint32_t at = below(uint32_t(v.size()) + 1);
            add(uint64_t(v.setOffset(at, off)));
            if (chance(20)) add(uint64_t(v.setOffset(at, off)));
            std::array<double, 3> p{};
            add(uint64_t(v.position(at, p)));
            for (const double x : p) addReal(x);
        }
        DdgiVolumeDesc next = d;
        for (auto& o : next.origin) o += (int(below(9)) - 4) * d.spacing * (chance(4) ? 1.01 : 1);
        if (chance(3)) next.origin[below(3)] = spoilt(INFINITY);
        if (chance(3)) next.dimensions[below(3)] += 1;
        if (chance(3)) next.spacing *= 2;
        DdgiScrollPlan plan;
        const bool moved = planDdgiScroll(d, next, chance(95) ? 1u << 20u : below(3000), plan);
        add(uint64_t(moved)), add(plan.reused), add(plan.fresh);
        for (const auto x : plan.delta) add(uint64_t(x));
        for (const auto x : plan.previous) add(x);
        good += moved;
        if (moved && chance(5)) plan.previous[below(uint32_t(plan.previous.size()))] = 5000;
        add(uint64_t(v.remap(next, plan.previous)));
        add(v), add(v.desc());
        add(uint64_t(v.advanceRevision(below(4))));
        add(v);
    }
    if (good < 2000) std::printf("FAIL: only %u good moves\n", good), failed = 1;
    expect("moves", 0xb4cac3d9);
}

static void rays() {
    for (int i = 0; i < 3000; ++i) {
        std::vector<DdgiBudgetRequest> asks(below(chance(5) ? 270 : 12));
        uint32_t id = 0;
        for (auto& a : asks) {
            id += chance(99) ? 1 : 0;
            a = {id, below(5), below(3000), chance(99) ? 1 + below(200) : 0, below(1000), chance(50) ? 0 : below(50)};
        }
        const uint32_t budget = below(300000), frame = below(4000000);
        const auto got = distributeDdgiBudget(asks, budget, frame);
        add(got.size());
        for (const auto& g : got) add(g.volume), add(g.probes), add(g.raysPerProbe);
    }
    for (int i = 0; i < 60; ++i) {
        const uint64_t least = below(5000), most = below(200000);
        DdgiBudgetGovernor g(least, most);
        const double wanted = real(1, 8);
        for (int k = 0; k < 400; ++k) {
            const double took = spoilt(real(0, chance(95) ? wanted * .6 : wanted * 9)), aim = spoilt(wanted);
            add(g.observe(took, aim, chance(1)));
        }
        DdgiUpdateCursor c;
        for (int k = 0; k < 50; ++k) {
            const uint32_t count = chance(3) ? 0 : 1 + below(500), one = chance(3) ? 0 : 1 + below(100), many = below(200);
            const auto b = c.next(count, one, below(30000), many);
            add(b.first), add(b.probes), add(b.raysPerProbe);
        }
    }
    expect("rays", 0xc6c80b83);
}

#ifndef PROBES_OLD
static void onTheCard() {
    DdgiVolumeDesc d;
    d.grid = d.volume = 1, d.dimensions = {4, 4, 4};
    DdgiVolume v;
    v.initialize(d, 1u << 20u);
    std::vector<DdgiProbe> shadow(v.metadata(), v.metadata() + v.size());
    const auto same = v.changedSince(shadow);
    v.setOffset(7, {.1, 0, 0}), v.setOffset(20, {0, 0, .1});
    const auto two = v.changedSince(shadow);
    if (same[0] < same[1] || two[0] != 7 || two[1] != 21 || v.uninitialized() != 64) std::puts("FAIL: what goes to the card"), failed = 1;
}
#endif

static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
template <class F> static void timed(const char* what, int n, F&& f) {
    double best = 1e9;
    for (int k = 0; k < 9; ++k) {
        const double a = now();
        for (int i = 0; i < n; ++i) f();
        best = std::min(best, (now() - a) / n);
    }
    std::printf("%s %.3f us\n", what, best * 1e6);
}
static void speed() {
    uint64_t sum = 0;
    DdgiAtlasLayout a;
    timed("a picture", 20000, [&] { sum += planDdgiAtlas(20000, 8, 8192, 1u << 30u, a); });
    std::vector<DdgiCascadePlan> out;
    timed("5 levels", 5000, [&] { sum += planDdgiCascades(1, 1, {1, 2, 3}, {32, 16, 32}, 1, 5, 8, 16, 8192, 1ull << 34u, out); });
    DdgiVolume v;
    const auto d = out[0].volume;
    auto next = d;
    next.origin[0] += 1, next.origin[2] -= 1;
    DdgiScrollPlan plan;
    timed("a move of 16384", 100, [&] { sum += planDdgiScroll(d, next, 1u << 20u, plan); });
    v.initialize(d, 1u << 20u);
    timed("probes moved", 100, [&] { sum += v.remap(next, plan.previous); });
    timed("an offset", 20000, [&] { sum += v.setOffset(uint32_t(sum % 100), {.1, .2, double(sum & 1) * .1}); });
    std::vector<DdgiBudgetRequest> asks;
    for (uint32_t i = 0; i < 16; ++i) asks.push_back({i + 1, i % 4, 16384, 64, 2000, i % 3});
    timed("rays for 16", 20000, [&] { sum += distributeDdgiBudget(asks, 1000000, uint32_t(sum)).size(); });
    DdgiBudgetGovernor g(100, 100000);
    timed("a frame", 100000, [&] { sum += g.observe(3, 4, false); });
    std::printf("(%u)\n", unsigned(sum & 1));
}

int main() {
    pictures();
    levels();
    moves();
    rays();
#ifndef PROBES_OLD
    onTheCard();
#endif
    if (std::getenv("NEMI_TIME")) speed();
    if (!failed) std::puts("ok");
    return failed;
}
