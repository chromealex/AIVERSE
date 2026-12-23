// Heat in matter: energy is kept to the last unit, melting costs what physics says, melt runs down, freezes and holds, the
// SIMD backends give the integers of the scalar reference.
#include "engine/core/Archive.h"
#include "engine/world/heat/HeatField.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::heat;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)

static int count(const HeatField& f, bool liquid) { int n = 0; for (size_t i = 0; i < f.cells(); ++i) n += f.matter()[i] && f.liquid(i) == liquid; return n; }

static void energy() {
    HeatConfig c; c.size = {12, 6, 9}; c.airExchange = 0; c.speed = 2000;
    HeatField f(c);
    f.box({0, 0, 0}, {6, 6, 9}, "iron", 1200);
    f.box({6, 0, 0}, {6, 6, 9}, "aluminium", 300);
    const int64_t before = f.energy();
    for (int i = 0; i < 400; ++i) { f.conduct(); CHECK(f.energy() == before, "step %d", i); if (failed) return; }
    // both come to the temperature between them, weighted by capacity
    const float expected = (3.54f * 1200 + 2.43f * 300) / (3.54f + 2.43f);
    CHECK(std::abs(f.kelvin(0, 3, 4) - expected) < 12 && std::abs(f.kelvin(11, 3, 4) - expected) < 12, "%.0f %.0f of %.0f K", f.kelvin(0, 3, 4), f.kelvin(11, 3, 4), expected);
}
static void slab() {   // a long bar, one end kept hot by the air: the profile follows the error function
    HeatConfig c; c.size = {80, 1, 1}; c.speed = 100; c.airExchange = 0;
    HeatField f(c);
    f.box({0, 0, 0}, {40, 1, 1}, "stone", 400); f.box({40, 0, 0}, {40, 1, 1}, "stone", 300);
    const double diffusivity = 2.5 / 2.1e6, metres = .1;
    int steps = 6000;
    for (int i = 0; i < steps; ++i) f.conduct();
    const double seconds = steps * .05 * 100;
    for (int x : {30, 36, 39, 42, 46, 52}) {
        const double at = (x + .5 - 40) * metres, exact = 350 - 50 * std::erf(at / (2 * std::sqrt(diffusivity * seconds)));
        CHECK(std::abs(f.kelvin(x, 0, 0) - exact) < 2.5, "cell %d: %.1f of %.1f K", x, f.kelvin(x, 0, 0), exact);
    }
}
static void melting() {
    HeatConfig c; c.size = {24, 14, 24}; c.ambient = 303; c.speed = 400;
    HeatField f(c);
    CHECK(f.box({8, 0, 8}, {8, 8, 8}, "ice", 263), "ice");
    CHECK(!f.box({0, 0, 0}, {1, 1, 1}, "cheese", 300), "unknown");
    int melted = 0, firstTick = -1;
    float top = 0;
    const uint32_t shape = f.version();
    for (int i = 0; i < 20000 && melted < 512; ++i) {
        const auto r = f.step();
        melted += r.melted - r.frozen;
        if (melted && firstTick < 0) firstTick = i;
        for (int x = 9; x < 15; ++x) if (f.solid(x, 3, 12)) top = std::max(top, f.kelvin(x, 3, 12));
    }
    CHECK(melted == 512 && count(f, true) == 512, "%d cells melted, %d liquid", melted, count(f, true));
    CHECK(firstTick > 10 && top <= 273.1f, "ice never gets warmer than 273 K: %.1f, first at tick %d", top, firstTick);
    CHECK(f.version() > shape, "the shape changed");
    for (int i = 0; i < 200; ++i) f.step();
    int high = 0;
    for (int z = 0; z < 24; ++z) for (int x = 0; x < 24; ++x) for (int y = 2; y < 14; ++y) high += f.at(x, y, z) != 0;
    CHECK(high == 0 && count(f, true) == 512, "the water lies flat: %d high", high);
    // a hard frost: the puddle freezes and holds
    f.setAmbient(230);
    int frozen = 0;
    for (int i = 0; i < 20000 && frozen < 512; ++i) frozen += f.step().frozen;
    CHECK(frozen >= 512 && count(f, false) == 512, "%d frozen", frozen);
}
static void time() {   // a melting front moves like the square root of time (Stefan)
    HeatConfig c; c.size = {1, 60, 1}; c.speed = 1000; c.airExchange = 0; c.cell = .05f; c.ambient = 313;
    HeatField g(c);
    g.box({0, 0, 0}, {1, 59, 1}, "ice", 273); g.box({0, 59, 0}, {1, 1, 1}, "stone", 313);
    // Stefan number of liquid water over ice, k = 3.5: s = 2 l sqrt(a t)
    const double a = 3.5 / 4.18e6, stefan = 4.18e6 * 40 / 306e6;
    double l = 0;                                             // l exp(l^2) erf(l) = St / sqrt(pi)
    for (double part = 1; part > 1e-9; part /= 2) if ((l + part) * std::exp((l + part) * (l + part)) * std::erf(l + part) < stefan / std::sqrt(3.14159265)) l += part;
    int at = 0;
    for (int i = 0; i < 40000; ++i) {
        g.set(0, 59, 0, uint8_t(findMaterial("stone") + 1), 313);     // kept hot
        g.conduct();
        int front = 0;
        for (int y = 58; y >= 0 && g.liquid(g.index(0, y, 0)); --y) ++front;
        if (front >= 12 && !at) at = i;
        if (at) break;
    }
    const double reached = at * .05 * 1000, exact = std::pow(12 * .05 / (2 * l), 2) / a;
    CHECK(at && std::abs(reached / exact - 1) < .25, "0.6 m of ice melted in %.0f s of %.0f s", reached, exact);
}
static void metal() {   // molten iron on ice: the ice melts under it, steam goes, the iron freezes; a cut piece falls
    HeatConfig c; c.size = {20, 16, 20}; c.speed = 300;
    HeatField f(c);
    f.box({4, 0, 4}, {12, 4, 12}, "ice", 253);
    f.box({8, 8, 8}, {4, 4, 4}, "iron", 2100);
    CHECK(count(f, true) == 64, "molten iron");
    HeatReport all;
    for (int i = 0; i < 3000; ++i) { const auto r = f.step(); all.melted += r.melted; all.frozen += r.frozen; all.boiled += r.boiled; all.moved += r.moved; }
    int iron = 0;
    for (uint8_t m : f.matter()) iron += m == findMaterial("iron") + 1;
    CHECK(iron == 64 && all.frozen >= 64 && all.boiled > 0 && all.melted > 100, "iron %d, frozen %d, steam %d, melted %d", iron, all.frozen, all.boiled, all.melted);
    HeatField s(c);
    s.box({5, 0, 5}, {2, 6, 2}, "stone", 293); s.box({5, 6, 5}, {8, 2, 2}, "stone", 293);
    for (int i = 0; i < 40; ++i) CHECK(s.step() == HeatReport{}, "a beam on a pillar holds");
    s.box({5, 3, 5}, {2, 1, 2}, "air", 0);
    for (int i = 0; i < 40; ++i) s.step();
    CHECK(s.solid(12, 5, 5) && !s.solid(12, 7, 5) && s.solid(5, 3, 5), "the upper part came down by one cell");
}
static void torch() {
    HeatConfig c; c.size = {20, 12, 20}; c.speed = 200; c.ambient = 263;
    HeatField f(c);
    f.box({4, 0, 9}, {12, 10, 2}, "ice", 258);
    const auto open = [&] { return !f.solid(10, 4, 9) && !f.solid(10, 4, 10); };
    int ticks = 0;
    for (; ticks < 4000 && !open(); ++ticks) { f.calm(); f.air({{10.5f, 4.5f, 10}, 4, 1300, 10}); f.step(); }
    CHECK(open() && f.solid(5, 4, 9) && f.solid(15, 4, 9), "a hole after %d ticks, the rest stands", ticks);
}
static void backends() {
    std::srand(3);
    for (int round = 0; round < 12; ++round) {
        HeatConfig c; c.size = {1 + std::rand() % 37, 1 + std::rand() % 9, 1 + std::rand() % 9}; c.speed = round % 3 ? 100.f : 20000.f;
        HeatField f(c);
        for (int z = 0; z < c.size[2]; ++z) for (int y = 0; y < c.size[1]; ++y) for (int x = 0; x < c.size[0];) {
            const uint8_t m = uint8_t(std::rand() % int(materials().size() + 1));
            for (int run = 1 + std::rand() % 12; run-- && x < c.size[0]; ++x) f.set(x, y, z, m, float(std::rand() % 4000));
        }
        f.air({{3, 2, 2}, 5, 3000, 8});
        HeatField reference = f;
        for (int i = 0; i < 6; ++i) reference.step(simd::SimdBackend::Scalar);
        for (auto b : {simd::SimdBackend::Sse2, simd::SimdBackend::Avx2, simd::SimdBackend::Neon, simd::SimdBackend::Wasm128}) {
            if (!simd::simdBackendAvailable(b)) continue;
            HeatField g = f;
            for (int i = 0; i < 6; ++i) g.step(b);
            CHECK(g.checksum() == reference.checksum(), "%s differs, round %d", simd::simdBackendName(b), round);
            if (!round) std::printf("ran %s\n", simd::simdBackendName(b));
        }
        for (size_t i = 0; i < f.cells(); ++i) CHECK(reference.energies()[i] >= 0 && reference.energies()[i] <= kMaxEnergy, "energy %d", reference.energies()[i]);
        if (failed) return;
    }
    HeatConfig c; c.size = {96, 32, 96};
    HeatField f(c);
    f.box({10, 0, 10}, {70, 20, 70}, "ice", 263); f.box({10, 0, 30}, {70, 20, 10}, "iron", 1500);
    for (auto b : {simd::SimdBackend::Scalar, simd::SimdBackend::Sse2, simd::SimdBackend::Avx2, simd::SimdBackend::Neon, simd::SimdBackend::Wasm128}) {
        if (!simd::simdBackendAvailable(b)) continue;
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < 10; ++i) f.conduct(b);
        std::printf("bench conduct 96x32x96 %s: %.2f ms\n", simd::simdBackendName(b), std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count() / 10);
    }
}
static void saved() {
    HeatConfig c; c.size = {16, 10, 16}; c.speed = 400;
    HeatField f(c);
    f.box({4, 0, 4}, {8, 6, 8}, "wax", 293);
    for (int i = 0; i < 50; ++i) { f.calm(); f.air({{8, 7, 8}, 5, 800, 8}); f.step(); }
    std::string bytes;
    { Archive a(&bytes); io(a, f); }
    HeatField g;
    { Archive a(std::as_const(bytes)); io(a, g); CHECK(a.ok(), "reads"); }
    CHECK(g.checksum() == f.checksum() && g.version() == f.version(), "the same state");
    for (int i = 0; i < 50; ++i) { f.calm(); g.calm(); CHECK(f.step() == g.step(), "the same future"); }
    CHECK(g.checksum() == f.checksum(), "after 50 steps");
}
// A wall that fills its volume to the edge: fire outside its cells reaches it, and an open volume lets the water go.
static void wall() {
    for (const bool drains : {false, true}) {
        HeatConfig c; c.size = {4, 8, 24}; c.cell = .25f; c.ambient = 268; c.speed = 600; c.drains = drains;
        HeatField f(c);
        f.box({0, 0, 0}, {4, 8, 24}, "ice", 265);
        int melted = 0, drained = 0, boiled = 0;
        for (int i = 0; i < 3000; ++i) { f.calm(); f.air({{2, 3, 12}, 10, 1473, 10}); const auto r = f.step(); melted += r.melted; drained += r.drained; boiled += r.boiled; }
        const int left = count(f, true) + count(f, false);
        CHECK(melted > 50 && f.solid(2, 2, 0), "drains %d: the fire melts what it reaches: %d", int(drains), melted);
        CHECK(drains ? drained > 50 && left == 4 * 8 * 24 - boiled - drained : drained == 0 && left == 4 * 8 * 24 - boiled, "drains %d: %d ran out, %d left", int(drains), drained, left);
    }
}
template <class F> static bool refuses(F f) { try { f(); } catch (const std::invalid_argument&) { return true; } return false; }
int main() {
    energy(); slab(); melting(); time(); metal(); torch(); wall(); backends(); saved();
    CHECK(refuses([] { HeatConfig c; c.size = {0, 1, 1}; HeatField f(c); }) && refuses([] { HeatConfig c; c.size = {1024, 1024, 2}; HeatField f(c); }) &&
          refuses([] { HeatConfig c; c.cell = 0; HeatField f(c); }) && refuses([] { HeatConfig c; c.ambient = -5; HeatField f(c); }), "bad sizes");
    if (!failed) std::puts("heat field: OK");
    return failed != 0;
}
