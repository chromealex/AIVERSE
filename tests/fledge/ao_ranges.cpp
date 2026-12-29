// Free pieces of a buffer, joined trees, boxes where something moved, and the cheapest way to draw ground under shadows
// (engine/fledge/ao_ranges.fdg, sun_costs.fdg): a digest of what the C++ code gave.
#include "engine/render/HybridAoReactiveHistory.h"
#include "engine/render/LumaWeaveHybridAoInstanceAbi.h"
#include "engine/render/LumaWeaveHybridAoRegionalArena.h"
#include "engine/render/SunVsmResidentCostPolicy.h"
#include "engine/render/SunVsmResidentRasterPolicy.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
#include <random>
#include <set>
#include <span>
#include <string>
#include <vector>

using namespace nemi::render;
using namespace nemi::render::hybrid;

namespace nemi::render::hybrid {
bool hybridAoInstanceRowsGood(std::span<const HybridAoGpuInstanceBuildRow> rows, uint32_t nodes, uint32_t records);
}

static uint64_t g = 1469598103934665603ull;
static void add(uint64_t v) { g = (g ^ v) * 1099511628211ull, g ^= g >> 29; }
static void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v))); }
static void add(double v) { add(std::bit_cast<uint64_t>(v)); }

static std::mt19937 r(5);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static float real(float a, float b) { return a + (b - a) * (float(r() >> 8) / 16777216.f); }

template <class A> static void pieces(A& a, uint32_t room, int steps) {
    a.reset(room);
    std::vector<HybridAoArenaRange> used;
    for (int k = 0; k < steps; ++k) {
        if (below(5) < 3) {
            const uint32_t n = below(20) ? below(room / 12 + 2) : uint32_t(r());
            const auto p = a.allocate(n);
            add(uint64_t(p ? p->first + 1 : 0));
            if (p) used.push_back(*p);
        } else if (!used.empty()) {
            const size_t i = below(uint32_t(used.size()));
            HybridAoArenaRange x = used[i];
            const uint32_t spoil = below(10);
            if (spoil == 0) x.count += below(9);
            if (spoil == 1) x.first += below(9);
            if (spoil == 2) x.first = uint32_t(r()), x.count = uint32_t(r());
            const bool ok = a.release(x);
            add(uint64_t(ok));
            if (ok) used.erase(used.begin() + long(i));
        }
        add(a.available()), add(uint64_t(a.freeRanges()));
    }
}

static void trees() {
    const uint32_t n = below(12) ? below(40) : below(1100), room = 3000 + below(500);
    std::vector<uint32_t> roots;
    const uint32_t from = below(200);
    for (uint32_t i = 0; i < n; ++i) roots.push_back(from + i * (1 + (n < 600)));
    if (n && !below(5)) roots[below(n)] = below(room + 5);
    HybridAoArenaRange out{from + 2 * n + below(20), n ? n - 1 : 0};
    if (!below(8)) out.count += below(2);
    if (!below(8)) out.first = below(room);
    const auto p = hybridAoGpuTopPlan(roots, out, below(30) ? room : 0);
    add(uint64_t(p ? p->root + 1 : 0));
    if (!p) return;
    for (const auto& l : p->links) add(uint64_t(l.dst)), add(uint64_t(l.left)), add(uint64_t(l.right)), add(uint64_t(l.reserved));
    for (const auto& l : p->levels) add(uint64_t(l.first)), add(uint64_t(l.count));
}

static std::array<float, 16> placed() {
    std::array<float, 16> m{};
    for (int i = 0; i < 16; ++i) m[size_t(i)] = i % 4 == 3 ? (i == 15 ? 1.f : 0.f) : i < 12 ? real(-3, 3) : real(-900, 900);
    if (!below(12)) m[below(16)] = below(2) ? std::numeric_limits<float>::quiet_NaN() : real(-3e6f, 3e6f);
    return m;
}

static void moved() {
    const auto m = placed();
    float lo[3], hi[3];
    const float size = below(9) ? 40.f : 2e6f;
    for (int c = 0; c < 3; ++c) lo[c] = real(-size, size), hi[c] = lo[c] + real(-0.02f * size, size);
    if (!below(30)) hi[below(3)] = std::numeric_limits<float>::infinity();
    const auto b = hybridAoReactiveWorldBox(m, lo, hi, below(12) ? real(0.f, 20.f) : real(-1.f, 1500.f));
    add(uint64_t(b.has_value()));
    if (!b) return;
    for (int c = 0; c < 3; ++c) add(b->lo[size_t(c)]), add(b->hi[size_t(c)]);
}

static void costs() {
    SunVsmCostPolicy p;
    uint64_t frame = 1, serial = 1, workload = 7;
    const double base = 3. + below(4);
    double ways[4];
    for (double& w : ways) w = base * double(real(0.6f, 1.2f));
    for (int k = 0; k < 14; ++k) {
        if (!below(25)) workload = 7 + below(2);
        SunVsmCostWindow w(workload, serial);
        const int full = below(6) ? 8 : int(below(9));
        for (int i = 0; i < full; ++i)
            for (int way = 1; way <= 4; ++way) {
                SunVsmCostSample s;
                s.workload = workload, s.frame = frame, s.mode = SunVsmCostMode(way);
                s.cpuMs = base * double(real(0.98f, 1.03f)), s.gpuMs = ways[way - 1] * double(real(0.95f, 1.05f));
                s.cameraTriangles = way > 2 ? 1000 + below(900) : 2000, s.retainedRecords = below(90);
                s.gpuValid = s.matched = s.admitted = s.clean = s.qualityApproved = true;
                switch (below(400)) {
                    case 0: s.gpuValid = false; break;
                    case 1: s.matched = false; break;
                    case 2: s.admitted = false; break;
                    case 3: s.clean = false; break;
                    case 4: s.qualityApproved = false; break;
                    case 5: s.gpuMs = std::numeric_limits<double>::quiet_NaN(); break;
                    case 6: s.cpuMs = -1.; break;
                    case 7: s.mode = SunVsmCostMode(below(7)); break;
                    case 8: s.workload = 1; break;
                    default: break;
                }
                add(uint64_t(w.add(s)));
                if (!below(60)) add(uint64_t(w.add(s)));
                frame += below(2);
            }
        for (int way = 0; way <= 5; ++way) {
            const auto m = w.summary(SunVsmCostMode(way));
            add(m.cpuMs), add(m.gpuMs), add(m.cameraTriangles), add(uint64_t(m.retainedRecords)), add(uint64_t(m.ready));
        }
        add(w.firstFrame()), add(w.lastFrame());
        const bool approved = below(40) != 0;
        add(uint64_t(p.evaluate(w, approved, frame + (below(30) ? 1 : 400))));
        add(uint64_t(p.current()));
        serial += below(8) ? 1 : 0;
    }
}

// Rows of parts, sometimes with one thing wrong. Gives how often the answer is not that of plain sets.
static int parts() {
    const uint32_t n = 1 + below(60), nodes = 400, records = 300;
    std::vector<HybridAoGpuInstanceBuildRow> rows(n);
    const uint32_t a = below(100), b = below(100);
    for (uint32_t i = 0; i < n; ++i) {
        rows[i].addresses[0] = a + 2 * i, rows[i].addresses[1] = 250 + below(150), rows[i].addresses[2] = b + 3 * i;
        rows[i].record.metrics[0] = real(0, 1), rows[i].record.metrics[1] = 1.f;
    }
    if (below(2)) {
        auto& x = rows[below(n)];
        const uint32_t what = below(6);
        if (what < 3) x.addresses[what] = below(450);
        if (what == 3) x.record.metrics[1] = real(0, 2);
        if (what == 4) x.addresses[1] = a + 2 * below(n);
        if (what == 5) x.addresses[2] = b + 3 * below(n);
    }
    std::set<uint32_t> leaves, places;
    bool good = true;
    for (const auto& x : rows) {
        good &= x.addresses[0] < nodes && x.addresses[1] < nodes && x.addresses[2] < records && x.record.metrics[1] == 1.f;
        good &= leaves.insert(x.addresses[0]).second && places.insert(x.addresses[2]).second;
    }
    for (const auto& x : rows) good &= !leaves.contains(x.addresses[1]);
    return good != hybridAoInstanceRowsGood(rows, nodes, records);
}

template <class F> static void time(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e9;
    for (int k = 0; k < 15; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f();
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s: %.3f us\n", what, best);
}

int main() {
    auto big = std::make_unique<HybridAoArenaRanges<>>();
    auto small = std::make_unique<HybridAoArenaRanges<8>>();
    for (int i = 0; i < 300; ++i) pieces(*big, 1000 + below(5000), 200), pieces(*small, 1000 + below(5000), 100);
    std::printf("pieces %llx\n", (unsigned long long)g);
    for (int i = 0; i < 6000; ++i) trees();
    std::printf("trees %llx\n", (unsigned long long)g);
    for (int i = 0; i < 60000; ++i) moved();
    std::printf("boxes %llx\n", (unsigned long long)g);
    for (int i = 0; i < 3000; ++i) costs();
    std::printf("costs %llx\n", (unsigned long long)g);
    for (int i = 0; i < 3 * 4 * 8; ++i)
        add(uint64_t(sunVsmResidentRasterAllowed(SunVsmResidentRasterRole(i % 3), i / 3 % 4 - 1, i / 12 & 1, i / 24 & 1, i / 48 & 1)));
    for (int i = 0; i < 4 * 128; ++i)
        add(uint64_t(sunVsmResidentRasterPass(i / 128 - 1, i & 1, i & 2, i & 4, i & 8, i & 16, i & 32, i & 64)));
    for (const char* mode : {"", "exact", "off", "conventional", "directional", "other"})
        for (const char* px : {"", "1", "2", "3", "4", "8", "16", "32", "64", "128", "01", "x"})
            for (int i = 0; i < 16; ++i) {
                const auto p = sunVsmResidentBenchmarkPolicy(i & 1, i & 2, i & 4, i & 8, mode, px);
                add(uint64_t(p.selection)), add(p.errorPixels), add(uint64_t(p.refused));
            }
    std::printf("digest %llx\n", (unsigned long long)g);
    int wrong = g != 0x47e2913de3f6ab75ull;
    for (int i = 0; i < 20000; ++i) wrong += parts();
    std::printf("%d wrong\n", wrong);

    big->reset(1u << 20);
    for (int i = 0; i < 400; ++i) (void)big->allocate(64);
    for (uint32_t i = 0; i < 400; i += 2) (void)big->release({i * 64, 64});
    time("a piece taken and given back among 200", 1000, [&] { const auto p = big->allocate(100); (void)big->release(*p); });
    std::vector<uint32_t> roots(512);
    for (uint32_t i = 0; i < 512; ++i) roots[i] = 7 * i;
    time("512 trees joined", 100, [&] { add(uint64_t(hybridAoGpuTopPlan(roots, {5000, 511}, 9000)->root)); });
    const std::array<float, 16> m{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 3, 4, 5, 1};
    const float lo[3] = {-1, -2, -3}, hi[3] = {1, 2, 3};
    time("a moved box", 10000, [&] { add(hybridAoReactiveWorldBox(m, lo, hi, .5f)->lo[0]); });
    time("may a pass draw it", 10000, [&] { add(uint64_t(sunVsmResidentRasterAllowed(SunVsmResidentRasterRole(g % 3), 1, g & 8, g & 16, false))); });
    time("fourteen windows", 20, [&] { costs(); });
    return wrong ? 1 : 0;
}
