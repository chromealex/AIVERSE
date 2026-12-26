// Soft ground: loads are carried, nothing is lost, slopes hold their angle, tracks stay, every backend gives the same bits, saves go on.
#include "engine/core/Archive.h"
#include "engine/world/ground/SoftGround.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <chrono>
#include <random>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::ground;
static int failed = 0;
static constexpr simd::SimdBackend kBackends[]{simd::SimdBackend::Scalar, simd::SimdBackend::Sse2, simd::SimdBackend::Avx2, simd::SimdBackend::Neon, simd::SimdBackend::Wasm128};
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)

static void carries() {
    for (const auto& m : materials()) {
        GroundField f({.size = {80, 80}, .cell = .025f, .material = m.name, .depth = 2});
        const int64_t before = f.volume();
        const GroundTool plate{.shape = GroundTool::Box, .at = {1, 1}, .width = .3f, .length = .3f, .load = 1800};     // 20 kPa
        const auto t = f.press(plate);
        const double exact = std::max(0., (20000 - double(m.soft)) / double(m.stiff));
        CHECK(std::abs(double(t.sink) - exact) < .001 && (t.carried || exact == 0), "%s sinks %.4f of %.4f m", m.name, double(t.sink), exact);
        const auto again = f.press(plate);
        CHECK(again.sink < .0005f && std::abs(again.height - t.height) < .0005f, "%s: the same load again: %.4f m deeper", m.name, double(again.sink));
        auto heavy = plate; heavy.load *= 2;
        CHECK(f.press(heavy).height < t.height - .001f || exact == 0, "%s: twice the load goes deeper", m.name);
        for (int i = 0; i < 200; ++i) f.step();
        CHECK(f.volume() + f.packed() == before, "%s: %lld of %lld", m.name, (long long)(f.volume() + f.packed()), (long long)before);
    }
}
static void people() {
    const auto boot = [](const char* m) { GroundField f({.size = {60, 60}, .cell = .02f, .material = m, .depth = 1.5f}); return double(f.press({.shape = GroundTool::Foot, .at = {.6f, .6f}, .width = .1f, .length = .29f, .load = 785}).sink); };
    const double powder = boot("powder"), snow = boot("snow"), mud = boot("mud"), sand = boot("sand"), soil = boot("soil");
    std::printf("a person of 80 kg sinks: powder %.0f cm, snow %.0f, mud %.0f, sand %.1f, soil %.1f\n", powder * 100, snow * 100, mud * 100, sand * 100, soil * 100);
    CHECK(powder > .35 && powder < .7 && snow > .08 && snow < .2 && mud > .1 && mud < .2 && sand > .02 && sand < .06 && soil < .02, "as in life");
}
// Cells as large as a foot is wide: wherever it is set down, it leaves a print.
static void coarse() {
    for (int i = 0; i < 100; ++i) {
        GroundField f({.size = {30, 30}, .cell = .1f, .material = "snow", .depth = .4f});
        const float x = 1.5f + .01f * float(i % 10), z = 1.5f + .01f * float(i / 10);
        const auto t = f.press({.shape = GroundTool::Foot, .at = {x, z}, .along = {1, float(i % 3)}, .width = .1f, .length = .28f, .load = 785});
        CHECK(t.cells > 0 && t.sink > .02f && t.sink < .4f, "a foot at %.2f %.2f: %d cells, %.3f m", x, z, t.cells, t.sink);
    }
}
static void slopes() {
    for (const char* name : {"sand", "mud", "snow"}) {
        GroundField f({.size = {160, 160}, .cell = .05f, .material = name, .depth = .2f});
        f.heap(4, 4, 1.2f, 2.5f);
        const int64_t before = f.volume();
        int ticks = 0;
        while (f.step() && ticks < 60000) ++ticks;
        const auto& m = f.material();
        double steep = 0;
        for (int z = 0; z < 160; ++z) for (int x = 1; x < 160; ++x) steep = std::max(steep, std::abs(double(f.at(x, z) - f.at(x - 1, z))) / kMetre);
        CHECK(f.volume() == before && f.packed() == 0, "%s: nothing is lost", name);
        CHECK(steep <= double(m.slope * .05f + m.wall) + .001, "%s: steepest step %.3f m", name, steep);
        // a round pile, not a square one
        const double straight = double(f.heightAt(4 + 1.2f, 4)), corner = double(f.heightAt(4 + .8485f, 4 + .8485f));
        CHECK(std::abs(straight - corner) < .12, "%s: %.2f and %.2f m at the same distance", name, straight, corner);
        CHECK(!f.step(), "%s rests after %d ticks", name, ticks);
        std::printf("%s: at rest after %d ticks, steepest %.3f m per cell\n", name, ticks, steep);
    }
}
static void tracks() {
    GroundField snow({.size = {200, 100}, .cell = .05f, .material = "snow", .depth = .5f});
    for (int i = 0; i < 80; ++i) snow.press({.shape = GroundTool::Wheel, .at = {1 + .1f * float(i), 2.5f}, .along = {1, 0}, .width = .25f, .radius = .35f, .load = 4000});
    while (snow.step()) {}
    CHECK(snow.heightAt(5, 2.5f) < .42f && snow.heightAt(5, 1.5f) == .5f && snow.pressed(100, 50) > .08f, "a rut: %.2f m", double(snow.heightAt(5, 2.5f)));
    float across = 0;
    for (int i = 40; i < 160; ++i) across = std::max(across, std::abs(snow.heightAt(.05f * float(i), 2.5f) - snow.heightAt(5, 2.5f)));
    CHECK(across < .01f, "the rut is even: %.3f m", double(across));
    GroundField mud({.size = {100, 100}, .cell = .04f, .material = "mud", .depth = .5f});
    mud.press({.shape = GroundTool::Ball, .at = {2, 2}, .radius = .3f, .load = 3000});
    const float fresh = mud.heightAt(2, 2);
    float rim = 0;
    for (int i = 0; i < 100; ++i) rim = std::max(rim, float(mud.at(i, 50)) / kMetre);
    CHECK(rim > .505f, "mud rises around: %.3f m", double(rim));
    while (mud.step()) {}
    CHECK(mud.heightAt(2, 2) > fresh + .01f, "mud flows back: %.3f, was %.3f m", double(mud.heightAt(2, 2)), double(fresh));
    // on the hard floor and held from above
    GroundField thin({.size = {40, 40}, .cell = .05f, .material = "powder", .depth = .1f});
    const auto floor = thin.press({.at = {1, 1}, .width = .3f, .length = .3f, .load = 1e6f});
    CHECK(!floor.carried && floor.height == 0, "the floor");
    GroundField held({.size = {40, 40}, .cell = .05f, .material = "powder", .depth = 1});
    CHECK(std::abs(held.press({.at = {1, 1}, .width = .3f, .length = .3f, .load = 1e6f, .lowest = .8f}).height - .8f) < 1e-4f, "held");
    held.fall(.1f);
    CHECK(std::abs(held.heightAt(1, 1) - .9f) < .001f, "fresh snow in the track");
}
static GroundTool tool(std::mt19937& r, float size) {
    std::uniform_real_distribution<float> u(0, 1);
    return {.shape = GroundTool::Shape(r() % 4), .at = {u(r) * size, u(r) * size}, .along = {u(r) - .5f, u(r) - .5f}, .width = .05f + u(r) * .4f, .length = .05f + u(r) * .6f, .radius = .1f + u(r) * .4f, .load = 100 + 9000 * u(r)};
}
static void backends() {
    for (const auto& m : materials()) for (const int n : {1, 7, 61}) {
        std::mt19937 r(uint32_t(n) * 7u);
        GroundField first({.size = {n, n + 2}, .cell = .06f, .material = m.name, .depth = .6f});
        first.heap(1, 1, 1.5f, 1);
        for (const auto b : kBackends) {
            if (!simd::simdBackendAvailable(b)) continue;
            auto a = first, c = first;
            auto same = r;
            for (int i = 0; i < 60; ++i) {
                const auto t = tool(same, .06f * float(n));
                CHECK(a.press(t, simd::SimdBackend::Scalar) == c.press(t, b), "press");
                a.step(simd::SimdBackend::Scalar); c.step(b);
                if (a.checksum() != c.checksum()) { CHECK(false, "%s differs in %s, round %d", simd::simdBackendName(b), m.name, i); break; }
            }
        }
    }
}
static void saves() {
    std::mt19937 r(5);
    GroundField f({.size = {80, 90}, .cell = .05f, .material = "sand", .depth = .7f});
    for (int i = 0; i < 30; ++i) { f.press(tool(r, 4)); f.step(); }
    std::string bytes;
    { Archive a(&bytes); io(a, f); }
    GroundField g;
    { Archive a(std::as_const(bytes)); io(a, g); CHECK(a.ok(), "reads"); }
    for (int i = 0; i < 30; ++i) { const auto t = tool(r, 4); CHECK(f.press(t) == g.press(t) && f.step() == g.step(), "the same future"); }
    CHECK(f.checksum() == g.checksum() && f.version() == g.version() && f.volume() + f.packed() == g.volume() + g.packed(), "the same state");
    const auto refuses = [](GroundConfig c) { try { GroundField x(c); } catch (const std::invalid_argument&) { return true; } return false; };
    CHECK(refuses({.size = {0, 3}}) && refuses({.size = {2000, 2000}}) && refuses({.material = "jam"}) && refuses({.depth = 9}) && refuses({.cell = 0}), "bad fields");
    CHECK(f.press({.at = {-9, -9}, .load = 100}).cells == 0 && f.press({.at = {NAN, 1}, .load = 100}).cells == 0 && f.press({.at = {1, 1}, .load = NAN}).cells == 0, "nothing under it");
}
static void bench() {
    for (const auto b : kBackends) {
        if (!simd::simdBackendAvailable(b)) continue;
        GroundField f({.size = {512, 512}, .cell = .05f, .material = "sand", .depth = .4f});
        for (int i = 0; i < 40; ++i) f.heap(float(i % 8) * 3 + 2, float(i / 8) * 5 + 2, 1.5f, 3);
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 60; ++i) f.step(b);
        std::printf("bench step 512x512 %s: %.2f ms\n", simd::simdBackendName(b), std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 60);
    }
}
int main(int argc, char** argv) {
    carries(); people(); coarse(); slopes(); tracks(); backends(); saves();
    if (argc > 1 && !std::strcmp(argv[1], "bench")) bench();
    std::puts(failed ? "soft ground: FAILED" : "soft ground: OK");
    return failed != 0;
}
