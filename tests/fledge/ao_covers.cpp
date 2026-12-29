// Holes of leaves for rays, places of models in the tree of rays, copies of the depth and how fine rays are: the numbers of the old C++.
// NEMI_TIME=1 prints how long it takes.
#include "engine/render/LumaWeaveHybridAoAlphaRegistry.h"
#include "engine/render/LumaWeaveHybridAoInstanceAbi.h"
#include "engine/render/LumaWeaveHybridDepthScratch.h"
#include "engine/render/LumaWeaveHybridResolution.h"
#include "engine/render/LumaWeaveHybridResolutionGovernor.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace nemi::render;
using namespace nemi::render::hybrid;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void add(const void* p, size_t n) {
    for (size_t i = 0; i < n; ++i) gHash = (gHash ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
}
template <class T> static void put(T v) { add(&v, sizeof v); }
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
static volatile uint64_t gKeep;

static std::vector<uint8_t> noise(size_t n, int kind) {
    std::vector<uint8_t> out(n);
    const uint8_t same = uint8_t(next());
    for (auto& b : out) b = kind == 0 ? same : kind == 1 ? uint8_t(next()) : upTo(9) ? 255 : uint8_t(next());
    return out;
}
struct Picture {
    uint32_t width, height;
    std::vector<uint8_t> rgba;
    std::vector<std::vector<uint8_t>> copies;
    std::vector<ModelAlphaMipView> views;
};
static Picture picture(int most, int kind) {
    Picture p;
    p.width = uint32_t(1 + upTo(most));
    p.height = uint32_t(1 + upTo(most));
    p.rgba = noise(size_t(p.width) * p.height * 4, kind);
    uint32_t w = p.width, h = p.height;
    const int step = upTo(2) ? 4 : 1;
    const uint32_t byte = step == 1 ? 0 : upTo(5) ? 3 : uint32_t(upTo(4));
    while (w > 1 || h > 1) {
        w = std::max(1u, w / 2), h = std::max(1u, h / 2);
        p.copies.push_back(noise(size_t(w) * h * step, kind));
        p.views.push_back({w, h, {}, uint32_t(step), byte});
        if (!upTo(12)) break;
    }
    for (size_t i = 0; i < p.copies.size(); ++i) p.views[i].pixels = p.copies[i];
    if (!p.views.empty() && !upTo(12)) { // something wrong
        auto& v = p.views[size_t(upTo(int(p.views.size())))];
        const int what = upTo(4);
        if (what == 0) v.width += 1;
        if (what == 1) v.alphaOffset = 4;
        if (what == 2) v.pixels = v.pixels.first(v.pixels.size() - 1);
        if (what == 3) v.height = 0;
    }
    return p;
}
static void put(const ModelAlphaSpatialCoverage& c) {
    put(c.width), put(c.height);
    add(c.cells.data(), c.cells.size() * 2);
    put(c.valid());
}
static std::shared_ptr<const ModelAlphaCoverage> keep(const Picture& p) {
    const bool nearest = upTo(2), repeat = upTo(2), has = upTo(5);
    const uint8_t low = uint8_t(upTo(3) ? 255 : upTo(256)), high = uint8_t(upTo(3) ? 0 : upTo(256));
    return retainModelAlphaCoverage(p.width, p.height, p.rgba, nearest, repeat, has, low, high, upTo(3) ? std::span<const ModelAlphaMipView>(p.views) : std::span<const ModelAlphaMipView>{});
}

static void covers() {
    for (int i = 0; i < 1500; ++i) {
        const Picture p = picture(i % 20 ? 40 : 200, i % 3);
        ModelAlphaSpatialCoverage c;
        const bool repeat = upTo(2);
        put(buildModelAlphaSpatialCoverage({p.width, p.height, p.rgba}, p.views, repeat, c));
        put(c);
        uint8_t low = uint8_t(next()), high = uint8_t(next());
        extendModelAlphaEnvelope(p.rgba, low, high);
        put(low), put(high);
        std::vector<ModelAlphaR8Mip> small;
        const uint32_t wide = p.width * uint32_t(1 + 3 * upTo(2));
        put(buildModelAlphaR8Mips(wide, p.height, p.rgba, small) || buildModelAlphaR8Mips(p.width * 4, p.height, p.rgba, small));
        for (const auto& m : small) put(m.width), put(m.height), add(m.pixels.data(), m.pixels.size());
        if (const auto k = keep(p)) {
            put(k->width), put(k->height), put(k->nearest), put(k->repeat), put(k->hasMips), put(k->mipLo), put(k->mipHi), put(k->baseRedMax);
            add(k->alpha.data(), k->alpha.size());
            put(k->spatial);
        } else put(7);
    }
    for (int i = 0; i < 500; ++i) {
        const int cells = 1 + upTo(64), c = upTo(cells), side = 1 + upTo(4096);
        const auto t = modelAlphaCellTaps(uint32_t(c), uint32_t(cells), uint32_t(side));
        put(t.first), put(t.last);
    }
    expect("covers", 0xb8bcf8df);
}

static void pages() {
    HybridAoAlphaRegistry r;
    std::vector<std::shared_ptr<const ModelAlphaCoverage>> all;
    for (int i = 0; i < 60; ++i) all.push_back(keep(picture(90, i % 3)));
    for (int i = 0; i < 600; ++i) {
        HybridAoResourceAlphaPolicy p;
        p.enabled = upTo(20);
        p.mode = HybridAoResourceAlphaMode(i / 100 % 3);
        p.maxTexels = i / 200 == 1 ? 20000 : 2000000;
        p.maxPages = i / 200 == 2 ? 20 : 4096;
        put(r.begin(uint64_t(1 + i / 50), p));
        const int n = upTo(6);
        for (int k = 0; k < n; ++k) {
            const auto page = r.resolveCoverage(all[size_t(upTo(int(all.size())))]);
            put(page.has_value());
            if (page) put(page->offset), put(page->width), put(page->height), put(page->flags), put(page->uvError), put(page->certified);
        }
        put(r.texelCount()), put(r.pageCount()), put(r.spatialPageCount());
        if (!upTo(8)) r.cancel();
        const auto atlas = r.seal();
        put(bool(atlas));
        if (atlas && i % 10 == 0) put(atlas->revision), add(atlas->texels.data(), atlas->texels.size() * 4);
    }
    for (int i = 0; i < 400; ++i) {
        HybridAoAlphaAtlas a;
        a.texels.resize(size_t(upTo(3)));
        uint32_t at = 77;
        auto lo = noise(size_t(upTo(30)), 1), hi = lo;
        for (auto& b : hi) b = uint8_t(std::max<int>(b, upTo(256)));
        if (!lo.empty() && !upTo(4)) std::swap(lo[0], hi[0]);
        if (!upTo(9)) hi.push_back(255);
        put(appendHybridAoAlphaTexels(a, lo, hi, at)), put(at);
        put(appendHybridAoAlphaRgba8(a, lo, at)), put(at);
        add(a.texels.data(), a.texels.size() * 4);
    }
    int good = 0;
    for (int i = 0; i < 4000; ++i) {
        HybridAoAlphaSource s;
        s.enabled = s.certified = true;
        s.width = uint32_t(1 + upTo(80)), s.height = uint32_t(1 + upTo(80)), s.offset = uint32_t(upTo(5000));
        s.flags = uint32_t(upTo(8));
        const int what = upTo(24);
        if (what == 0) s.enabled = false;
        if (what == 1) s.certified = false;
        if (what == 2) s.width = 0;
        if (what == 3) s.height = 4097;
        if (what == 4) s.uvWord = uint32_t(upTo(14));
        if (what == 5) s.vertexAlphaWord = uint32_t(upTo(14));
        if (what == 6) s.flags = 32;
        if (what == 7) s.flags = 0x80000001u;
        if (what == 8) s.flags = 8, s.cutoff = float(upTo(2));
        if (what == 9 || what == 10) s.flags = uint32_t(16 + upTo(2));
        if (what == 11) s.factor = some(-1, 2);
        if (what == 12) s.cutoff = some(-1, 2);
        if (what == 13) s.uvError = some(-1, 2);
        if (what == 14) s.alphaError = NAN;
        if (what == 15) s.uvTransform[size_t(upTo(6))] = upTo(2) ? 2e6f : -NAN;
        if (what == 16) s.offset = UINT32_MAX;
        const uint32_t words = uint32_t(upTo(12000)), step = uint32_t(upTo(8) ? 12 : upTo(12));
        const bool ok = s.valid(words, step);
        good += ok;
        put(ok);
    }
    put(good);
    expect("pages", 0x7d53e8e5);
}

static std::array<float, 16> world(int i) {
    std::array<float, 16> m{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    const float size = i % 4 ? 1.5f : some(0.001f, 90);
    for (int c = 0; c < 3; ++c)
        for (int r = 0; r < 3; ++r) m[size_t(c * 4 + r)] = some(-size, size);
    for (int r = 0; r < 3; ++r) m[size_t(12 + r)] = some(-900, 900);
    const int what = upTo(20);
    if (what == 0) m[size_t(upTo(16))] = upTo(2) ? NAN : INFINITY;
    if (what == 1) m[3] = .1f;
    if (what == 2) m[12] = 2e6f;
    if (what == 3) m[4] = m[0], m[5] = m[1], m[6] = m[2];
    if (what == 4) m[0] = m[1] = m[2] = 0;
    return m;
}
static void places() {
    int good = 0;
    for (int i = 0; i < 20000; ++i) {
        const auto m = world(i);
        float o[3];
        for (float& v : o) v = some(-1000, 1000);
        if (!upTo(40)) o[upTo(3)] = upTo(2) ? NAN : -2e6f;
        const auto row = hybridAoPrepareInstance(m, o);
        put(row.has_value());
        if (row) add(&*row, sizeof *row), ++good;
    }
    put(good);
    expect("places", 0x53590da6);
}

static void plans() {
    for (int i = 0; i < 6000; ++i) {
        const uint32_t w = uint32_t(upTo(i % 3 ? 3000 : 17000)), h = uint32_t(upTo(i % 5 ? 3000 : 17000));
        const uint32_t most = i % 7 ? 16384 : uint32_t(upTo(6000));
        const uint64_t budget = upTo(4) ? UINT64_MAX : uint64_t(upTo(100000000));
        if (const auto p = planAtlas(w, h, most, budget)) {
            put(p->count), put(p->width), put(p->height), put(p->bytes);
            for (const auto& l : p->levels) put(l.width), put(l.height), put(l.offsetY), put(l.groupsX), put(l.groupsY);
        } else put(5);
        auto p = planCompactAtlas(w, h, most, budget);
        put(p.has_value());
        if (!p) continue;
        put(p->count), put(p->width), put(p->height), put(p->bytes);
        for (const auto& l : p->levels) put(l.x), put(l.y), put(l.width), put(l.height);
        if (!upTo(9)) p->levels[size_t(upTo(int(p->count)))].width += 1;
        if (!upTo(30)) p->count = uint32_t(upTo(20));
        const auto s = planDepthScratch(*p, budget / 3);
        put(s.has_value());
        if (s) put(s->width[0]), put(s->width[1]), put(s->height[0]), put(s->height[1]), put(s->bytes);
    }
    ResolutionGovernor g;
    TraceResolutionGovernor t;
    float load = 4;
    for (int i = 0; i < 60000; ++i) {
        if (i % 150 == 0) load = some(1, 9);
        const float took = upTo(200) ? some(load * .7f, load * 1.3f) : upTo(2) ? NAN : -1.f;
        const int heat = upTo(3000) ? 0 : upTo(4);
        const bool full = !upTo(3000), hot = !upTo(3000);
        if (!upTo(2500)) g.setQualityCeiling(ResolutionTier(upTo(6)));
        put(g.observe(took, 4, ThermalPressure(heat), full)), put(g.tier());
        put(t.observe(took, 4, hot)), put(t.divisor());
        if (i % 50) continue;
        const uint32_t w = uint32_t(upTo(20000));
        const auto e = resolutionExtent(w, w / 2, g.tier());
        const auto x = t.extent(w, w / 3);
        put(e.width), put(e.height), put(x.width), put(x.height);
    }
    expect("plans", 0x819c64be);
}

int main() {
    covers();
    pages();
    places();
    plans();
    gState = 5;
    Picture p;
    p.width = p.height = 1024;
    p.rgba = noise(4 << 20, 1);
    std::vector<uint8_t> one = noise(1 << 20, 1);
    std::vector<ModelAlphaR8Mip> small;
    timed("smaller copies of 1024", 1, [&](int) { gKeep = buildModelAlphaR8Mips(1024, 1024, one, small); });
    for (const auto& m : small) p.views.push_back({m.width, m.height, m.pixels, 1, 0});
    timed("least and most of 1024", 1, [&](int) { uint8_t a = 255, b = 0; extendModelAlphaEnvelope(p.rgba, a, b); gKeep = a + b; });
    ModelAlphaSpatialCoverage c;
    timed("cells of 1024", 1, [&](int) { gKeep = buildModelAlphaSpatialCoverage({1024, 1024, p.rgba}, p.views, true, c); });
    std::shared_ptr<const ModelAlphaCoverage> k;
    timed("keep 1024", 1, [&](int) { k = retainModelAlphaCoverage(1024, 1024, p.rgba, false, true, true, 255, 0, p.views); });
    timed("keep 1024 without copies", 1, [&](int) { k = retainModelAlphaCoverage(1024, 1024, p.rgba, false, true, false); });
    HybridAoAlphaRegistry r;
    HybridAoResourceAlphaPolicy policy;
    policy.enabled = true;
    timed("a page of 1024", 1, [&](int) { r.reset(); r.begin(1, policy); gKeep = r.resolveCoverage(k)->offset; r.seal(); });
    r.begin(1, policy);
    timed("a page again", 1000, [&](int) { gKeep = r.resolveCoverage(k)->offset; });
    HybridAoAlphaSource s;
    s.enabled = s.certified = true, s.width = s.height = 64;
    timed("a source", 1000, [&](int) { gKeep = s.valid(9999, 12); });
    const float o[3]{1, 2, 3};
    std::array<float, 16> m{1, 0, .5f, 0, 0, 2, 0, 0, 0, .3f, 1, 0, 5, 6, 7, 1};
    timed("a place", 1000, [&](int i) { m[12] = float(i); gKeep = hybridAoPrepareInstance(m, o).has_value(); });
    timed("copies of the depth", 1000, [&](int i) { gKeep = planCompactAtlas(1920 + i % 2, 1080, 16384, UINT64_MAX)->bytes; });
    timed("one under the other", 1000, [&](int i) { gKeep = planAtlas(1920 + i % 2, 1080, 16384, UINT64_MAX)->bytes; });
    const auto plan = *planCompactAtlas(1920, 1080, 16384, UINT64_MAX);
    timed("two pictures", 1000, [&](int) { gKeep = planDepthScratch(plan, UINT64_MAX)->bytes; });
    ResolutionGovernor g;
    timed("a frame", 1000, [&](int i) { gKeep = g.observe(3.f + float(i % 3), 4, ThermalPressure::Nominal, false); });
    std::printf("(%d)\n", gFailed);
    return gFailed ? 1 : 0;
}
