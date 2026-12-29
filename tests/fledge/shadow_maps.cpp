// Virtual shadow maps: the pages of the sun and of lamps, which of them a picture asks for, where they lie in the light and the filter
// (engine/render/SunShadow*.h, VirtualShadow*.h, SunVirtualShadows.h). The recorded results are those of the C++ before.
#include "engine/render/SunVirtualShadows.h"
#include "engine/render/VirtualShadowLegacyGroundDemand.h"
#include "engine/render/VirtualShadowLocalFeedback.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
using namespace nemi;
using namespace nemi::render;
namespace own = nemi::render::sun_virtual_shadows;

static uint64_t state = 1;
static uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
static bool chance(uint32_t percent) { return below(100) < percent; }
static float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }

static uint32_t hash = 2166136261u;
static FILE* dump;
static void add(double v) {
    if (dump) std::fprintf(dump, "%.17g\n", v);
    uint64_t bits = 0;
    if (v != 0) std::memcpy(&bits, &v, 8);
    if (v != v) bits = 1;
    for (int i = 0; i < 8; ++i) hash = (hash ^ uint32_t((bits >> (8 * i)) & 255u)) * 16777619u;
}
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }
static uint32_t taken(const char* what) {
    if (dump) std::fprintf(dump, "# %s\n", what);
    const uint32_t out = hash;
    hash = 2166136261u;
    return out;
}
static int failed = 0;
static void expect(const char* what, uint32_t is, uint32_t want) {
    if (is != want) std::printf("FAIL %s: %08x, want %08x\n", what, is, want), failed = 1;
}


static void add(float4 v) { add(v.x), add(v.y), add(v.z), add(v.w); }
static void add(const mat4& m) { for (float v : m.m) add(v); }
static void add(const SunVsmPage& p) { add(p.level), add(double(p.x)), add(double(p.y)); }
static void add(const SunVsmBounds& b) { add(b.minX), add(b.minY), add(b.maxX), add(b.maxY); }

// Randoms are taken one after the other: the order of arguments is not the same everywhere.
static float3 place(float size) {
    const float x = real(-size, size), y = real(-size, size), z = real(-size, size);
    return {x, y, z};
}
static float3 way() {
    for (;;) {
        const float3 v = place(1);
        if (length(v) > .1f) return normalize(v);
    }
}
static SunVsmWorldBounds box(float size, float most) {
    const float3 at = place(size);
    const float x = real(0, most), y = real(0, most), z = real(0, most);
    return {at, {at.x + x, at.y + y, at.z + z}};
}
static const double nowhere[] = {NAN, INFINITY, -INFINITY, 1e9, -3e9};

// ---- The sun ----

static SunVsmProjection light(bool upright = false) {
    static SunVsmProjectionTracker tracker;
    float3 sun = way();
    if (upright && chance(20)) sun = {real(-.1, .1), 1, real(-.1, .1)};
    const float scale = real(.1, 3);
    const auto around = box(100, 300);
    if (!tracker.update(sun * scale, around, 1 + below(3))) std::abort();
    return tracker.projection();
}

static void windows() {
    for (int i = 0; i < 6000; ++i) {
        const double size = chance(5) ? 5e8 : chance(50) ? 6000 : 40;
        double x = real(-size, size), y = real(-size, size);
        if (chance(2)) x = nowhere[below(5)];
        const auto f = SunVsmFrame::at(x, y, chance(2) ? 0 : 1 + below(4));
        add(f.valid());
        for (const auto& w : f.windows) add(double(w.minX)), add(double(w.minY));
        for (int k = 0; k < 12; ++k) {
            const double wide = std::exp2(real(0, 11));
            double px = x + real(-wide, wide), py = y + real(-wide, wide);
            if (chance(1)) py = nowhere[below(5)];
            const int level = int(below(10)) - 1, guard = int(below(4));
            add(f.pageAt(px, py, level, guard));
            const double distance = chance(3) ? -1 : real(0, 900), footprint = chance(3) ? NAN : std::exp2(real(-9, 2));
            const auto s = sunVsmSelect(f, px, py, distance, footprint);
            add(s.page), add(s.texelMetres), add(s.withinQualityLimit);
        }
    }
    expect("windows of the sun", taken("windows"), 0x64b1722b);
}

static mat4 pictured(float3 eye, float3 to, bool zeroToOne) {
    const float fov = real(.3, 1.6), wide = real(.5, 2.5), zn = real(.05, .5), zf = real(50, 900);
    return mat4::perspective(fov, wide, zn, zf, zeroToOne) * mat4::lookAt(eye, to, {0, 1, 0});
}

static void lights() {
    for (int i = 0; i < 8000; ++i) {
        const auto p = light(true);
        add(p.right), add(p.up), add(p.towardsSun), add(p.minLightZ), add(p.maxLightZ), add(double(p.spaceRevision));
        for (int k = 0; k < 4; ++k) {
            auto b = box(400, 60);
            if (chance(3)) b.hi.x = chance(50) ? NAN : b.lo.x - 1;
            add(p.projectBounds(b));
        }
        const float3 at = place(200);
        add(p.project(at)), add(p.depth01(at));
        const auto f = p.frameAt(at);
        const int level = int(below(8));
        const auto q = p.project(at);
        const double x = q.x, y = q.y;
        SunVsmPage page = f.pageAt(x, y, level);
        if (chance(5)) page.x += 1 << 27;
        mat4 m;
        const bool good = p.pageMatrix(page, chance(50), m);
        add(good), add(m);
        const bool zeroToOne = chance(50);
        const float3 to = place(200);
        const mat4 vp = pictured(at, to, zeroToOne);
        SunVsmFeedbackUniforms u;
        const int w = 1 + int(below(1920)), h = 1 + int(below(1080));
        const unsigned phase = below(4);
        const bool made = sunVsmMakeFeedbackUniforms(p, f, vp, at, w, h, zeroToOne, u, 0, 0, phase, chance(50));
        add(made);
        if (!made) continue;
        add(u.inverseViewProj), add(u.eye), add(u.right), add(u.up), add(u.towardsSun), add(u.depthRange), add(u.source), add(u.grid);
        for (const auto& v : u.windows) add(v);
        for (int k = 0; k < 6; ++k) {
            const float uvx = real(0, 1), uvy = real(0, 1);
            const float depth = chance(3) ? 1 : 1 - std::exp2(real(-9, 0));
            float3 world{};
            const bool there = sunVsmReconstructReceiver(u.inverseViewProj, {uvx, uvy}, depth, zeroToOne, world);
            add(there);
            if (there) add(world);
            const auto s = sunVsmReceiverSelection(p, f, u.inverseViewProj, at, {uvx, uvy}, depth, w, h, zeroToOne);
            add(s.page), add(s.texelMetres), add(s.withinQualityLimit);
        }
    }
    expect("the light of the sun", taken("lights"), 0x01982d0e);
    for (int i = 0; i < 4000; ++i) {
        SunVsmEnvelopeBuilder all;
        for (int k = 0, n = int(below(6)); k < n; ++k) {
            auto b = box(50, 40);
            if (below(60) == 0) b.lo.y = NAN;
            const mat4 to = mat4::translate(place(below(40) ? 300 : 9000)), turn = mat4::rotateY(real(-3, 3)), size = mat4::scale(place(3));
            mat4 m = to * turn * size;
            if (below(60) == 0) m.m[3] = .01f;
            add(all.append(b, m));
        }
        SunVsmWorldBounds b;
        const bool good = all.finish(b);
        add(good), add(double(all.count()));
        if (good) add(b.lo), add(b.hi);
    }
    expect("the box around everything", taken("envelopes"), 0xd412469b);
}

static SunVsmDepthBinding bound(const SunVsmFrame& f) {
    SunVsmDepthBinding b;
    b.atlas.id = 1, b.table.id = 2, b.layout = SunVsmAtlasLayout::make(64), b.frame = f, b.frameFence = 7;
    return b;
}

static void filters() {
    for (int i = 0; i < 4000; ++i) {
        const auto p = light();
        const float3 at = place(100);
        const auto f = p.frameAt(at);
        const uint32_t missing = below(3) ? 0 : below(20), wave = 1 + below(200);
        const auto fetch = [&](const SunVsmTexelAddress& a, float& z) {
            const uint32_t h = uint32_t(a.page.x * 128 + a.x) * 73856093u ^ uint32_t(a.page.y * 128 + a.y) * 19349663u ^ uint32_t(a.page.level) * 83492791u;
            if (h / 7 % 1000 < missing) return false;
            z = float(h % wave) / float(wave);
            return true;
        };
        for (int k = 0; k < 6; ++k) {
            const float3 seen = at + place(chance(10) ? 900 : 20);
            float3 n = way();
            n = n * real(.1, 4);
            if (below(50) == 0) n = {};
            const auto g = sunVsmReceiverGradient(p, n);
            add(g.x), add(g.y);
            const auto q = p.project(seen);
            const auto r = sunVsmFilterLevel(f, int(below(9)), q.x, q.y, p.depth01(seen), g, fetch);
            add(r.level), add(r.visibility);
            const double footprint = std::exp2(real(-8, 0));
            const float bias = chance(3) ? 5 : real(0, 4);
            const auto s = sunVsmSample(bound(f), p, seen, n, length(seen - at), footprint, bias, fetch);
            add(s.level), add(s.visibility);
        }
    }
    expect("the filter of the sun", taken("filter"), 0xda1cfb4e);
}

// ---- Which pages stand in the atlas ----

template <class Cache> static void state_of(const Cache& c) {
    const auto s = c.stats();
    const auto& p = c.planStats();
    for (size_t v : {s.resident, s.pending, s.pinned, s.free, size_t(s.evictions), p.requested, p.readyBeforePlan, p.missingBeforePlan, p.scheduled, p.deferred,
                     p.invalid, p.omitted, p.excluded}) add(double(v));
}

template <class Cache, class Wait, class Page>
static void step(Cache& cache, std::vector<Wait>& waiting, const std::vector<typename Cache::Request>& ask, size_t budget, Page&& of) {
    std::vector<typename Cache::Job> jobs;
    cache.plan(ask, budget, jobs);
    for (const auto& j : jobs) of(j.page), add(j.allocation.physicalSlice), waiting.push_back(j);
    state_of(cache);
    for (const auto& r : ask) {
        const auto a = cache.resolve(r.page);
        add(a.physicalSlice);
        if (a.valid()) add(double(a.generation));
    }
    for (size_t i = 0; i < waiting.size();) {
        if (chance(40)) { ++i; continue; }
        add(cache.finish(waiting[i], !chance(10)));
        waiting[i] = waiting.back();
        waiting.pop_back();
    }
    state_of(cache);
}

static void sunPages() {
    for (int i = 0; i < 60; ++i) {
        SunVsmPageCache cache;
        const int slots = 1 + int(below(200));
        add(cache.initialize(slots));
        std::vector<SunVsmJob> waiting;
        double x = 0, y = 0;
        uint64_t revision = 1;
        for (int f = 0; f < 40; ++f) {
            x += real(-3, 3), y += real(-3, 3);
            if (below(20) == 0) x += 300;
            if (below(30) == 0) ++revision;
            const auto frame = SunVsmFrame::at(x, y, revision);
            add(cache.setFrame(frame));
            const auto bounds = [&] {
                const double at = x + real(-8, 8), up = y + real(-8, 8), wide = real(0, 3), high = real(0, 3);
                return SunVsmBounds{at, up, at + wide, up + high};
            };
            if (chance(40)) {
                const auto a = bounds(), b = bounds();
                cache.invalidateCaster(a, b);
            }
            if (below(60) == 0) cache.invalidateCaster({1, 1, 0, 0}, {});
            if (chance(30)) {
                std::vector<SunVsmBounds> out;
                for (uint32_t k = below(4); k > 0; --k) out.push_back(bounds());
                if (below(20) == 0) out.push_back({1, 1, 0, 0});
                add(cache.setExcludedBounds(out));
            }
            std::vector<SunVsmRequest> ask;
            for (uint32_t k = below(400); k > 0; --k) {
                const int level = int(below(8)), priority = int(below(12)) - 2;
                const double px = x + real(-6, 6), py = y + real(-6, 6);
                SunVsmPage p = frame.pageAt(px, py, level);
                if (chance(3)) p.x += 90;
                ask.push_back({p, priority});
            }
            step(cache, waiting, ask, below(120), [](const SunVsmPage& p) { add(p); });
        }
    }
    expect("pages of the sun", taken("sun pages"), 0xc13a9e44);
}

// ---- Lamps ----

static VirtualShadowMapIdentity identity(uint64_t light, bool point, int face) {
    return {light, 1 + light % 3, 1, point ? VirtualShadowLightKind::Point : VirtualShadowLightKind::Spot, uint8_t(face),
            light % 2 ? ShadowSourceOwner::Legacy : ShadowSourceOwner::Luma};
}

static void add(const LocalShadowPage& p) { add(double(p.map.light)), add(p.map.face), add(p.layer), add(p.x), add(p.y); }

struct Lamp {
    bool point;
    float3 at, way;
    float reach, outer;
    uint64_t key;
};
static Lamp lamp(uint64_t key) {
    Lamp l;
    l.point = chance(50), l.at = place(30), l.way = way(), l.reach = real(2, 40), l.outer = real(.2, .99), l.key = key;
    return l;
}
static void put(LocalShadowProjectionSet& set, const Lamp& l) {
    std::vector<int> free;
    for (int i = 0; i < kLocalShadowLayers; ++i) if (!set.frame.maps[size_t(i)].valid()) free.push_back(i);
    const int sides = l.point ? 6 : 1;
    if (int(free.size()) < sides) return;
    const float n = std::clamp(l.reach * .001f, .001f, .05f);
    for (int s = 0; s < sides; ++s) {
        const size_t pick = below(uint32_t(free.size())), at = size_t(free[pick]);
        free.erase(free.begin() + long(pick));
        const auto id = identity(l.key, l.point, s);
        const bool good = l.point ? localShadowPointProjection(id, l.at, n, l.reach, set.projections[at])
                                  : localShadowSpotProjection(id, l.at, l.way, l.outer, n, l.reach, set.projections[at]);
        if (good) set.frame.maps[at] = id;
    }
}

static void lamps() {
    for (int i = 0; i < 20000; ++i) {
        LocalShadowProjection p;
        const bool point = chance(40);
        const uint64_t key = 1 + below(9);
        const auto id = identity(key, point, point ? int(below(6)) : 0);
        const float3 at = place(50);
        float3 to = way();
        if (chance(20)) to = {0, chance(50) ? 1.f : -1.f, 0};
        else to = to * real(.01, 5);
        const float n = chance(5) ? 0 : real(.001, .5), f = chance(5) ? .1f : real(1, 90), outer = chance(5) ? 1.2f : real(.05, .999);
        const bool good = point ? localShadowPointProjection(id, at, n, f, p) : localShadowSpotProjection(id, at, to, outer, n, f, p);
        add(good);
        if (!good) continue;
        add(p.position), add(p.forward), add(p.up), add(p.right), add(p.halfTangent), add(p.valid());
        mat4 m;
        add(p.matrix(chance(50), m)), add(m);
        const int px = int(below(128)), py = int(below(128));
        add(p.pageMatrix({id, 3, px, py}, chance(50), m)), add(m);
        for (int k = 0; k < 4; ++k) {
            float2 uv{};
            float depth = 0;
            const float3 seen = at + place(f);
            const bool there = p.receiver(seen, uv, depth);
            add(there);
            if (there) add(uv.x), add(uv.y), add(depth);
            const auto b = box(60, 20);
            LocalShadowBounds out;
            const auto how = p.projectBounds({b.lo, b.hi}, out);
            add(int(how)), add(out.minX), add(out.minY), add(out.maxX), add(out.maxY);
        }
        add(localShadowPointFace(chance(3) ? float3{} : place(2)));
        LocalShadowProjection moved = p;
        if (chance(50)) moved.position.x += chance(50) ? 1e-3f : 0.f;
        add(localShadowSameProjection(p, moved));
    }
    expect("the light of lamps", taken("lamps"), 0xbcb15b38);
    for (int i = 0; i < 4000; ++i) {
        LocalShadowProjectionSet set;
        const Lamp l = lamp(1);
        put(set, l);
        LocalShadowRasterBank::Binding b;
        b.atlas.id = 1, b.table.id = 2, b.layout = VirtualShadowAtlasLayout::make(64), b.frame = set.frame, b.frameFence = 7;
        LocalShadowSampleUniforms u;
        const auto id = identity(1, l.point, 0);
        const bool packed = localShadowPackSampling(b, set, id.light, id.lifetime, 7, u, id.owner);
        add(packed);
        if (!packed) continue;
        const uint32_t missing = below(3) ? 0 : below(20), wave = 1 + below(200);
        for (int k = 0; k < 12; ++k) {
            float3 seen = l.at + place(l.reach);
            if (chance(30)) { // near an edge of the cube
                const float y = real(.99, 1.01), z = real(-1, 1), wide = real(.1, l.reach);
                seen = l.at + float3{1, y, z} * wide;
            }
            const float bias = chance(3) ? .06f : real(0, .001);
            add(localShadowVisibility(u, seen, bias, [&](const LocalShadowTap& t, float& z) {
                const uint32_t h = uint32_t(t.x) * 73856093u ^ uint32_t(t.y) * 19349663u ^ uint32_t(t.layer) * 83492791u;
                if (h / 7 % 1000 < missing) return false;
                z = float(h % wave) / float(wave) * .2f + t.depth * .9f;
                return true;
            }));
        }
    }
    expect("the filter of lamps", taken("lamp filter"), 0xa529a4d4);
}

static void lampPages() {
    for (int i = 0; i < 60; ++i) {
        LocalShadowPageCache cache;
        add(cache.initialize(1 + int(below(200))));
        std::vector<LocalShadowJob> waiting;
        LocalShadowProjectionSet set;
        uint64_t key = 1;
        for (int f = 0; f < 40; ++f) {
            if (f == 0 || below(6) == 0) {
                if (chance(30)) set = {};
                for (uint32_t k = below(4); k > 0; --k) put(set, lamp(key++));
            }
            if (!set.valid()) put(set, lamp(key++));
            add(cache.setFrame(set.frame));
            const auto bounds = [&] {
                VirtualShadowMapIdentity map = set.frame.maps[below(16)];
                if (!map.valid()) map = identity(1 + below(uint32_t(key)), false, 0);
                const double x = real(0, 1), y = real(0, 1), w = real(0, .1), h = real(0, .1);
                return LocalShadowBounds{map, x, y, x + w, y + h};
            };
            if (chance(40)) {
                const auto a = bounds(), b = bounds();
                cache.invalidateCaster(a, b);
            }
            if (chance(30)) {
                std::vector<LocalShadowBounds> out;
                for (uint32_t k = below(4); k > 0; --k) out.push_back(bounds());
                add(cache.setExcludedBounds(out));
            }
            std::vector<LocalShadowRequest> ask;
            for (uint32_t k = below(300); k > 0; --k) {
                const int layer = int(below(16)), x = int(below(20)), y = int(below(12)), priority = int(below(12)) - 2;
                LocalShadowPage p{set.frame.maps[size_t(layer)], layer, x, y};
                if (chance(3)) p.map = identity(999, false, 0);
                ask.push_back({p, priority});
            }
            step(cache, waiting, ask, below(120), [](const LocalShadowPage& p) { add(p); });
        }
    }
    expect("pages of lamps", taken("lamp pages"), 0x13e491dc);
}

// ---- What a picture asks for ----

static std::vector<gfx::VirtualTextureVisibleRegion> regions(int count, int layers, int spread, int from) {
    std::vector<gfx::VirtualTextureVisibleRegion> out;
    for (int i = 0; i < count; ++i) {
        gfx::VirtualTextureVisibleRegion r{};
        const int x = (from + int(below(uint32_t(spread)))) & 127, y = (from + int(below(uint32_t(spread)))) & 127;
        r.u0 = x / 128. + real(0, .0078);
        r.v0 = y / 128. + real(0, .0078);
        r.layer = int(below(uint32_t(layers))), r.priority = int(below(2000)) - 3;
        if (below(100) == 0) r.desiredMip = 1;
        if (below(100) == 0) r.layer = layers;
        if (below(100) == 0) r.u0 = below(2) ? NAN : 1;
        out.push_back(r);
    }
    return out;
}

static void asks() {
    SunVsmRequestScratch scratch;
    for (int i = 0; i < 700; ++i) {
        const double x = real(-900, 900), y = real(-900, 900), dx = real(-3, 3), dy = real(-3, 3);
        const auto was = SunVsmFrame::at(x, y, 5), now = SunVsmFrame::at(x + dx, y + dy, below(30) ? 5 : 6);
        const int count = int(below(700)), spread = 1 + int(below(128)), from = int(below(128));
        const auto list = regions(count, 8, spread, from);
        std::vector<SunVsmRequest> out;
        SunVsmReceiverFeedbackStats s;
        sunVsmExpandReceiverRequests(list, was, now, out, s, scratch, chance(50) ? kSunVsmMaxRequests : below(800));
        for (const auto& r : out) add(r.page), add(r.priority);
        for (size_t v : {s.receiverRequests, s.expandedRequests, s.staleRequests, s.duplicateRequests, s.omittedRequests}) add(double(v));
    }
    expect("what a picture asks of the sun", taken("sun asks"), 0x66e16c0a);
    for (int i = 0; i < 700; ++i) {
        LocalShadowProjectionSet was;
        for (uint32_t k = 1 + below(5); k > 0; --k) put(was, lamp(k));
        auto now = was;
        if (chance(30)) {
            const size_t l = below(16);
            now.frame.maps[l] = {}, now.projections[l] = {};
            put(now, lamp(50));
        }
        const int count = int(below(500)), spread = 1 + int(below(128)), from = int(below(128));
        const auto list = regions(count, 16, spread, from);
        std::vector<LocalShadowRequest> out;
        LocalShadowFeedbackStats s;
        localShadowExpandRequests(list, was, now, out, s, chance(50) ? kVirtualShadowMaxRequests : below(800));
        for (const auto& r : out) add(r.page), add(r.priority);
        for (size_t v : {s.direct, s.expanded, s.stale, s.omitted}) add(double(v));
    }
    expect("what a picture asks of lamps", taken("lamp asks"), 0x8738decd);
    for (int i = 0; i < 400; ++i) {
        SunVsmProjection p = light();
        const uint64_t revision = p.spaceRevision;
        p.audience = {3, 1, 2};
        const float3 at = place(100);
        const auto f = p.frameAt(at);
        const auto list = [&](const SunVsmFrame& of) {
            std::vector<SunVsmRequest> out;
            for (uint32_t k = below(60); k > 0; --k) {
                const int level = int(below(8)), x = int(below(12)), y = int(below(12));
                out.push_back({{level, of.windows[size_t(level)].minX + x - (chance(5) ? 20 : 0), of.windows[size_t(level)].minY + y}, int(k)});
            }
            return out;
        };
        const auto primary = list(f);
        SunVsmSecondaryDemand more;
        for (uint32_t k = below(8); k > 0; --k) {
            SunVsmViewDemand v;
            v.projection = p, v.projection.audience.view = 2 + below(9), v.projection.spaceRevision = chance(5) ? revision + 1 : revision;
            const float3 beside = at + place(1);
            v.frame = v.projection.frameAt(beside);
            v.capturedFence = 9 + below(4);
            v.requests = list(v.frame);
            more.views.push_back(v);
        }
        std::vector<SunVsmRequest> out;
        SunVsmMultiViewStats s;
        add(sunVsmMergeViewDemand(p, f, primary, more, 13, out, s, chance(50) ? kSunVsmMaxRequests : below(80)));
        for (const auto& r : out) add(r.page), add(r.priority);
        for (size_t v : {s.acceptedViews, s.rejectedViews, s.outsideRequests, s.duplicateRequests, s.omittedRequests}) add(double(v));
    }
    expect("several views", taken("views"), 0x3be632ac);
    for (int i = 0; i < 400; ++i) {
        LocalShadowProjectionSet set;
        std::vector<PointLight> lights;
        for (uint32_t k = 1 + below(5); k > 0; --k) {
            Lamp l = lamp(2 * k + 1);
            l.at.y = real(.2, 8);
            put(set, l);
            PointLight p;
            p.pos = l.at, p.radius = l.reach, p.key = uint32_t(l.key), p.virtualShadowLifetime = 1 + l.key % 3;
            if (!l.point) p.dir = normalize(l.way), p.cosOuter = l.outer, p.cosInner = l.outer;
            if (chance(60)) p.groundY = real(-1, 1);
            if (chance(5)) p.radius *= 1.1f;
            if (chance(5)) p.sourceRadius = 1;
            lights.push_back(p);
        }
        const float ox = real(-60, 10), oz = real(-60, 10), extent = real(10, 120);
        const int size = 16 + int(below(500));
        std::vector<LocalShadowRequest> out;
        add(legacyLocalShadowGroundRequests(lights, set, ox, oz, extent, size, out));
        for (const auto& r : out) add(r.page), add(r.priority);
    }
    expect("the ground under lamps", taken("ground"), 0x57fe41f7);
}

// ---- A scene with its own shaders ----

static void scenes() {
    std::vector<int> scratch;
    for (int i = 0; i < 3000; ++i) {
        std::vector<own::Cell> cells;
        const int spread = 1 + int(below(40)), levels = 1 + int(below(8));
        std::vector<own::Page> seen;
        for (uint32_t k = below(200); k > 0; --k) {
            const int view = int(below(2)), level = int(below(uint32_t(levels))), x = int(below(uint32_t(spread))) - spread / 2, y = int(below(uint32_t(spread))) - 9;
            const own::Page p{view, {level, x, y}};
            if (std::find(seen.begin(), seen.end(), p) == seen.end()) seen.push_back(p), cells.push_back({p, int(k)});
        }
        std::vector<own::Block> blocks;
        own::gather(cells, blocks);
        for (const auto& c : cells) add(c.slot), add(c.x), add(c.y);
        for (const auto& b : blocks) add(b.view), add(b.level), add(double(b.x0)), add(double(b.y0)), add(double(b.x1)), add(double(b.y1)), add(b.x), add(b.y);
    }
    expect("pages laid into one picture", taken("blocks"), 0x302c360f);
    for (int i = 0; i < 20000; ++i) {
        const float coarser = chance(30) ? 0 : real(0, 8);
        const double finer = std::exp2(real(0, 13)), coarsest = real(0, 900), room = real(20, 2000);
        add(own::fit(coarser, finer, coarsest, room));
    }
    expect("how coarse a picture is", taken("fit"), 0xa2e5e703);
    for (int i = 0; i < 500; ++i) {
        own::Frame space;
        double x = real(-900, 900), y = real(-900, 900);
        for (int v = 0; v < 2; ++v) if (v == 0 || chance(50)) space.views[size_t(v)] = SunVsmFrame::at(x, y, uint64_t(v) + 1);
        x += real(-2, 2), y += real(-2, 2);
        const int view = space.views[1].valid() ? int(below(2)) : 0;
        std::vector<SunVsmRequest> seen;
        for (uint32_t k = below(300); k > 0; --k) {
            const int level = int(below(8)), px = int(below(140)), py = int(below(140)), priority = below(50) ? int(below(3000)) : 1 << 26;
            const auto& w = space.views[size_t(view)].windows[size_t(level)];
            seen.push_back({{level, w.minX + px, w.minY + py}, priority});
        }
        std::vector<own::Request> out;
        const size_t direct = below(uint32_t(seen.size() + 1)), room = below(700);
        const int eyes = chance(50) ? 2 : 4, more = chance(50) ? 4 << 24 : 0;
        own::ask(space, seen, {view, direct, x, y, eyes, room, more}, scratch, out);
        for (const auto& r : out) add(r.page.view), add(r.page.page), add(r.priority);
    }
    expect("what a scene asks for", taken("scene asks"), 0x4e48629c);
    for (int i = 0; i < 6000; ++i) {
        const auto p = light();
        SunVirtualShadowsFrame f;
        f.y = way(), f.x = normalize(cross(f.y, way())), f.z = cross(f.x, f.y);
        f.unit = chance(50) ? 1 : real(.01, 3);
        const float3 eye = place(500);
        own::Block b;
        b.view = int(below(2)), b.level = int(below(8)), b.x0 = int(below(400)) - 200, b.y0 = int(below(400)) - 200;
        b.x1 = b.x0 + below(8), b.y1 = b.y0 + below(8);
        const auto r = own::region(p, b, f, eye, chance(50));
        add(r.clip), add(r.right), add(r.up), add(r.sun), add(r.centreX), add(r.centreY), add(r.halfX), add(r.halfY), add(r.texel), add(r.level);
    }
    expect("what is drawn at once", taken("regions"), 0xafa896f5);
}

// All boxes in all maps at once give what each one gives alone.
static void together() {
    for (int i = 0; i < 300; ++i) {
        LocalShadowProjectionSet set;
        for (uint32_t k = 1 + below(5); k > 0; --k) put(set, lamp(k));
        std::vector<LocalShadowWorldBounds> boxes;
        for (uint32_t k = below(30); k > 0; --k) {
            const auto b = box(60, 20);
            boxes.push_back({b.lo, b.hi});
        }
        std::vector<LocalShadowCoveredBox> found;
        if (!localShadowProjectBoxes(set, boxes, found)) failed = 1;
        size_t at = 0;
        for (size_t b = 0; b < boxes.size(); ++b) for (int l = 0; l < kLocalShadowLayers; ++l) {
            if (!set.frame.maps[size_t(l)].valid()) continue;
            LocalShadowBounds one;
            if (set.projections[size_t(l)].projectBounds(boxes[b], one) != LocalShadowCoverage::Intersects) continue;
            if (at == found.size() || found[at].box != b || found[at].layer != l || found[at].bounds.map != one.map || found[at].bounds.minX != one.minX ||
                found[at].bounds.maxY != one.maxY) { failed = 1; std::puts("FAIL boxes together"); return; }
            ++at;
        }
        if (at != found.size()) failed = 1;
    }
}

// ---- Speed: NEMI_TIME=1 ----

static double sink;
template <class F> static void timed(const char* what, int count, F&& f) {
    double best = 1e30;
    for (int k = 0; k < 7; ++k) {
        const auto from = std::chrono::steady_clock::now();
        for (int i = 0; i < count; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - from).count() / count);
    }
    std::printf("%-44s %10.1f ns\n", what, best);
}

static void times() {
    const auto p = light();
    const float3 at{10, 2, -30};
    const auto f = p.frameAt(at);
    timed("windows around the eye", 20000, [&](int i) { sink += double(p.frameAt({float(i % 50), 2, 3}).windows[2].minX); });
    timed("the page a pixel reads", 20000, [&](int i) { sink += sunVsmSelect(f, i % 20, 3, 40, .02).texelMetres; });
    timed("a box in the plane of the sun", 20000, [&](int i) { sink += p.projectBounds({{float(i % 50), 0, 0}, {float(i % 50 + 3), 4, 5}}).minX; });
    timed("the matrix of a page", 20000, [&](int i) { mat4 m; sink += p.pageMatrix({3, i % 50, 4}, true, m) + m.m[0]; });
    SunVsmEnvelopeBuilder all;
    const mat4 turned = mat4::rotateY(1);
    timed("a box joined with all", 9000, [&](int i) { sink += all.append({{float(i % 50), 0, 0}, {float(i % 50 + 3), 4, 5}}, turned); });
    LocalShadowProjectionSet set;
    put(set, {true, {0, 3, 0}, {}, 20, 0, 1});
    put(set, {false, {5, 3, 0}, {0, -1, 0}, 20, .7f, 2});
    LocalShadowProjection one;
    timed("one side of a lamp", 20000, [&](int i) { sink += localShadowPointProjection(identity(1, true, i % 6), {1, 2, 3}, .01f, 20, one) + one.up.x; });
    for (const auto& q : set.projections) if (q.map.valid()) one = q;
    timed("a box in the map of a lamp", 20000, [&](int i) { LocalShadowBounds b; sink += int(one.projectBounds({{float(i % 9), 0, 0}, {float(i % 9 + 3), 1, 1}}, b)) + b.minX; });
    timed("whether a set of maps is valid", 20000, [&](int) { sink += set.valid(); });

    // a picture of 1200 pages that the eye moves through, with 64 new pages a frame
    std::vector<gfx::VirtualTextureVisibleRegion> seen;
    for (int i = 0; i < 1200; ++i) {
        gfx::VirtualTextureVisibleRegion r{};
        r.layer = i / 200, r.u0 = double(i % 200 % 20 + 40) / 128, r.v0 = double(i % 200 / 20 + 50) / 128, r.priority = 1 + i * 7 % 500;
        seen.push_back(r);
    }
    std::vector<SunVsmRequest> ask;
    SunVsmReceiverFeedbackStats s;
    SunVsmRequestScratch scratch;
    timed("1200 seen pages and those beside them", 60, [&](int) { sunVsmExpandReceiverRequests(seen, f, f, ask, s, scratch); sink += double(ask.size()); });
    SunVsmPageCache cache;
    cache.initialize(2048);
    std::vector<SunVsmJob> jobs;
    timed("a frame of the pages of the sun", 200, [&](int i) {
        cache.setFrame(SunVsmFrame::at(at.x + i % 100 * .01, at.z, 1));
        const SunVsmBounds moved{at.x + i % 20 * .1, double(at.z), at.x + i % 20 * .1 + .5, at.z + .5};
        cache.invalidateCaster(moved, moved);
        cache.plan(ask, 64, jobs);
        for (const auto& j : jobs) sink += cache.finish(j, true);
        sink += double(cache.stats().resident);
    });
    const SunVsmPage page = ask[5].page;
    timed("the slot of one page", 20000, [&](int) { sink += cache.resolve(page).physicalSlice; });
    std::vector<LocalShadowRequest> local;
    LocalShadowFeedbackStats ls;
    for (auto& r : seen) while (!set.frame.maps[size_t(r.layer)].valid()) r.layer = (r.layer + 1) % 16;
    timed("1200 seen pages of lamps", 60, [&](int) { localShadowExpandRequests(seen, set, set, local, ls); sink += double(local.size()); });
    std::vector<own::Cell> cells;
    for (int i = 0; i < 200; ++i) cells.push_back({{0, {i / 50, i % 50 % 10, i % 50 / 10}}, i});
    std::vector<own::Block> blocks;
    timed("200 pages laid into one picture", 200, [&](int) { own::gather(cells, blocks); sink += double(blocks.size()); });
    own::Frame space;
    space.views[0] = f;
    std::vector<own::Request> wanted;
    std::vector<int> cellsOf;
    timed("what a scene asks for", 60, [&](int) { wanted.clear(); own::ask(space, ask, {0, 1000, at.x, at.z, 4, 1024, 0}, cellsOf, wanted); sink += double(wanted.size()); });
    timed("the matrix of what is drawn at once", 20000, [&](int i) { sink += own::region(p, {0, 3, i % 9, 2, i % 9 + 7, 9}, {}, at, true).texel; });
    std::vector<PointLight> lights(1);
    lights[0].pos = {0, 3, 0}, lights[0].radius = 20, lights[0].key = 1, lights[0].virtualShadowLifetime = 2;
    timed("the ground under a lamp", 200, [&](int) { sink += legacyLocalShadowGroundRequests(lights, set, -20, -20, 40, 256, local) + double(local.size()); });
}

int main() {
    if (const char* path = std::getenv("NEMI_DUMP")) dump = std::fopen(path, "w");
    if (const char* time = std::getenv("NEMI_TIME"); time && *time == '1') {
        times();
        return sink == 1.5;
    }
    windows();
    lights();
    filters();
    sunPages();
    lamps();
    lampPages();
    asks();
    scenes();
    together();
    if (dump) std::fclose(dump);
    std::puts(failed ? "FAILED" : "ok");
    return failed;
}
