// What things need on the screen and how many grains a camera sees: the numbers of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/MacroFrustumEstimate.h"
#include "engine/render/MacroProjectedDetail.h"
#include "engine/render/MacroScreenDemand.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi::render;
using namespace nemi::render::macro;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
template <class T> static void put(T v) {
    uint8_t b[sizeof v];
    std::memcpy(b, &v, sizeof v);
    for (uint8_t x : b) gHash = (gHash ^ x) * 16777619u;
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
template <class F> static void timed(const char* what, int n, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < n; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / n);
    }
    std::printf("%s %.3f us\n", what, best);
}
static volatile double gKeep;

static float3 point(float r) {
    float3 p;
    p.x = some(-r, r), p.y = some(-r, r), p.z = some(-r, r);
    return p;
}
static mat4 view(int i) {
    mat4 m;
    for (float& v : m.m) v = 0;
    const float zoom = some(.5f, 3), turn = some(-.5f, .5f);
    m.at(0, 0) = zoom, m.at(1, 1) = zoom * 1.6f, m.at(0, 2) = turn, m.at(2, 0) = -turn;
    if (i % 5) m.at(2, 2) = 1.001f, m.at(2, 3) = some(2, 9), m.at(3, 2) = 1, m.at(3, 3) = some(0, 12);
    else m.at(2, 2) = .1f, m.at(2, 3) = .5f, m.at(3, 3) = 1;
    if (!upTo(60)) m.m[size_t(upTo(16))] = upTo(2) ? NAN : INFINITY;
    return m;
}
static void box(float3& lo, float3& hi) {
    lo = point(6);
    const float3 d = point(1.5f);
    hi = {lo.x + std::abs(d.x), lo.y + std::abs(d.y), lo.z + std::abs(d.z)};
    const int what = upTo(50);
    if (what == 0) std::swap(lo.x, hi.x);
    if (what == 1) lo.y = NAN;
    if (what == 2) hi = lo;
}

static void squares() {
    int seen = 0;
    for (int i = 0; i < 20000; ++i) {
        const mat4 m = view(i);
        float3 lo, hi;
        box(lo, hi);
        ScreenDemandRect r{1, 2, 3, 4};
        const uint32_t w = uint32_t(upTo(100) ? 1 + upTo(4000) : upTo(20000)), h = uint32_t(1 + upTo(3000));
        const auto kind = projectScreenDemand(m, lo, hi, w, h, i % 2, r);
        seen += kind == ScreenDemandProjection::Bounded;
        put(kind), put(r.left), put(r.top), put(r.right), put(r.bottom);
    }
    put(seen);
    for (int i = 0; i < 120; ++i) {
        ScreenDemandCollector c;
        const uint32_t w = uint32_t(200 + upTo(2000)), h = uint32_t(200 + upTo(1200));
        const uint32_t most = i % 3 ? maxScreenTileDemands : uint32_t(upTo(300)), visits = i % 4 ? maxScreenDemandVisits : uint32_t(upTo(4000));
        put(c.begin(w, h, most, visits));
        const int n = upTo(80);
        for (int k = 0; k < n; ++k) {
            float3 lo, hi;
            box(lo, hi);
            const mat4 m = view(k);
            const uint32_t priority = uint32_t(upTo(20)), rate = upTo(20) ? uint32_t(2 + 2 * upTo(2)) : 3;
            put(c.add(m, lo, hi, k % 2, priority, rate));
        }
        const auto& s = c.stats();
        put(s.projected), put(s.outside), put(s.invalid), put(s.uniqueTiles), put(s.visitedTiles), put(s.skippedRegions), put(s.truncated), put(s.regionBudgetLimited);
        ScreenTilePlan p;
        const uint64_t budget = uint64_t(20000 + upTo(4000000));
        const uint32_t jobs = uint32_t(upTo(600));
        put(c.plan(budget, jobs, p, ScreenTileOrder(i % 2), {}, ScreenTileQualityPolicy(i / 2 % 2)));
        put(p.sampleCount), put(p.uniqueDemands), put(p.skippedTiles), put(p.budgetLimited);
        for (const auto& t : p.tiles) put(t.id), put(t.samplesPerAxis);
        if (p.tiles.empty()) continue;
        ScreenGrid grid;
        ScreenTileRasterView v;
        const ScreenTile& t = p.tiles[p.tiles.size() / 2];
        put(makeTileScreenGrid(w, h, t.samplesPerAxis, true, grid)), put(makeScreenTileRasterView(grid, t, v));
        put(v.rasterWidth), put(v.rasterHeight), put(v.scaleBias);
        float4 at;
        at.x = some(-3, 3), at.y = some(-3, 3), at.z = some(-1, 1), at.w = some(.1f, 9);
        put(tileRasterClip(v, at));
    }
    expect("squares", 0x58450dcc);
}

static void parts() {
    int close = 0;
    for (int i = 0; i < 20000; ++i) {
        const mat4 m = view(i);
        mat4 world = view(i + 1);
        if (upTo(40)) world.at(3, 0) = world.at(3, 1) = world.at(3, 2) = 0, world.at(3, 3) = 1;
        float3 lo, hi;
        box(lo, hi);
        const int w = upTo(3000), h = 1 + upTo(2000);
        const double pixels = projectedDetailPixelsPerMetre(m, world, lo, hi, w, h);
        close += std::isfinite(pixels);
        put(pixels);
        MaterialProfile p = microstructurePreset(MicrostructurePreset(i % 23));
        if (!upTo(9)) p.mode = MaterialMode(upTo(4));
        if (p.mode == MaterialMode::NormalHeight || !upTo(5)) p.heightTex = 0;
        const double scale = upTo(20) ? std::pow(10., some(1, 7)) : upTo(2) ? INFINITY : -1.;
        put(projectedDetailMask(p, scale, i % 7 ? 512 : 1, 256));
    }
    put(close);
    expect("parts", 0x70c6e6f1);
}

static GrainEstimateTriangle triangle() {
    GrainEstimateTriangle t;
    const float3 c = point(5);
    for (auto& p : t.points) {
        const float3 d = point(2);
        p = {c.x + d.x, c.y + d.y, c.z + d.z};
    }
    t.chartArea = some(0, 3), t.sitesPerChartM2 = some(0, 90000);
    t.doubleSided = upTo(2);
    if (upTo(2)) {
        std::array<double, 3> r;
        for (double& x : r) x = some(0, 70000);
        t.mixedSitesPerChartM2 = r;
    }
    if (!upTo(40)) t.chartArea = 0;
    if (!upTo(40)) t.points[1] = t.points[0];
    return t;
}
static GrainEstimateView camera() {
    GrainEstimateView v;
    v.eye = {some(-2, 2), some(-2, 2), 4};
    const double a = some(-1, 1), c = std::sqrt(1 - a * a);
    v.right = {c, 0, a}, v.forward = {a, 0, -c};
    v.tanX = some(.1f, 2), v.tanY = some(.1f, 2), v.nearMetres = some(.01f, 2), v.farMetres = some(3, 20);
    v.width = 1 + upTo(3000), v.height = 1 + upTo(2000);
    return v;
}
static void grains() {
    int64_t faces = 0;
    for (int i = 0; i < 3000; ++i) {
        std::vector<GrainEstimateTriangle> all(size_t(upTo(30)));
        for (auto& t : all) t = triangle();
        GrainEstimateView v = camera();
        const int what = upTo(100);
        if (what == 0) v.up = {0, .5, 0};
        if (what == 1) v.width = 0;
        if (what == 2) v.farMetres = v.nearMetres;
        if (what == 3 && !all.empty()) all[0].points[2].y = NAN;
        if (what == 4 && !all.empty()) all[0].mixedSitesPerChartM2 = std::array<double, 3>{1, -1, 0};
        if (what == 5 && !all.empty()) all[0].chartArea = -1;
        const auto e = estimateGrainsInFrustum(all, v);
        put(e.valid), put(e.chartAreaM2), put(e.worldAreaM2), put(e.expectedSites), put(e.projectedPixels), put(uint64_t(e.clippedTriangles));
        put(int64_t(e.centreTriangle ? int64_t(*e.centreTriangle) : -1)), put(e.centreChartMetres);
        faces += int64_t(e.clippedTriangles);
    }
    put(faces);
    expect("grains", 0xebe1a767);
}

int main() {
    squares();
    parts();
    grains();
    gState = 7;
    const mat4 m = view(1);
    mat4 world = m;
    world.at(3, 0) = world.at(3, 1) = world.at(3, 2) = 0, world.at(3, 3) = 1;
    const float3 lo{-1, -1, 1}, hi{1, 1, 2};
    ScreenDemandRect r;
    timed("the rectangle of a box", 1000, [&](int) { projectScreenDemand(m, lo, hi, 1920, 1080, true, r); gKeep = r.left; });
    ScreenDemandCollector c;
    timed("a frame starts", 100, [&](int) { gKeep = c.begin(1920, 1080); });
    timed("100 boxes", 10, [&](int) {
        c.begin(1920, 1080);
        for (int i = 0; i < 100; ++i) {
            const float x = float(i % 10) * .3f - 1.5f, y = float(i / 10) * .2f - 1;
            c.add(m, {x, y, 1}, {x + .4f, y + .3f, 2}, true, uint32_t(i % 7), 2);
        }
        gKeep = c.stats().uniqueTiles;
    });
    timed("pixels of a metre", 1000, [&](int) { gKeep = projectedDetailPixelsPerMetre(m, world, lo, hi, 1920, 1080); });
    const MaterialProfile p = microstructurePreset(MicrostructurePreset::Sand);
    timed("parts of a material", 1000, [&](int) { gKeep = projectedDetailMask(p, 5000, 512, 512); });
    std::vector<GrainEstimateTriangle> all(1000);
    for (auto& t : all) t = triangle();
    const auto v = camera();
    timed("grains on 1000 triangles", 10, [&](int) { gKeep = estimateGrainsInFrustum(all, v).expectedSites; });
    std::printf("(%d)\n", gFailed);
    return gFailed ? 1 : 0;
}
