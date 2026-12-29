// What throws the shadow of the sun, draws that MACRO repeats and triangles of the ground (engine/fledge/sun_sources.fdg, selected_draws.fdg,
// ground_triangle.fdg): a digest of what the C++ code gave.
#include "engine/render/GeometryClipmapSurfaceSource.h"
#include "engine/render/LumaCasterDrawRoute.h"
#include "engine/render/MacroTileReplay.h"
#include "engine/render/SunShadowActorSource.h"
#include "engine/render/SunShadowTerrainSource.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>

using namespace nemi;
using namespace nemi::render;

static uint64_t g = 1469598103934665603ull;
static void add(uint64_t v) { g = (g ^ v) * 1099511628211ull, g ^= g >> 29; }
static void add(bool v) { add(uint64_t(v)); }
static void add(int v) { add(uint64_t(v)); }
static void add(float v) { add(uint64_t(std::bit_cast<uint32_t>(v == 0 ? 0.f : v))); }
static void add(double v) { add(std::bit_cast<uint64_t>(v == 0 ? 0. : v)); }
static void add(float3 v) { add(v.x), add(v.y), add(v.z); }

static std::mt19937 r(11);
static uint32_t below(uint32_t n) { return uint32_t(r() % n); }
static bool one(uint32_t n) { return below(n) == 0; }
static float real(float a, float b) { return a + (b - a) * (float(r() >> 8) / 16777216.f); }
static float odd() {
    const float list[] = {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity(), -9000.f, 8192.f, 8193.f, 0.f};
    return list[below(6)];
}
static float3 place(float far) {
    float3 p;
    p.x = real(-far, far), p.y = real(-far, far), p.z = real(-far, far);
    if (one(60)) (&p.x)[below(3)] = odd();
    return p;
}
static SunVsmWorldBounds box(float far, float size) {
    SunVsmWorldBounds b;
    b.lo = place(far);
    b.hi = b.lo;
    b.hi.x += real(0, size), b.hi.y += real(0, size), b.hi.z += real(-.02f * size, size);
    return b;
}
static mat4 turn() {
    mat4 m{};
    for (int i = 0; i < 16; ++i)
        if (i % 4 != 3) m.m[i] = i < 12 ? real(-1.5f, 1.5f) : real(-300, 300);
    if (one(40)) m.m[below(16)] = one(2) ? odd() : 0.5f;
    return m;
}

static void envelopes() {
    for (int k = 0; k < 6000; ++k) {
        SunVsmEnvelopeBuilder b;
        const uint32_t n = below(12);
        for (uint32_t i = 0; i < n; ++i) {
            const auto part = box(k % 9 ? 300.f : 6000.f, 20);
            add(one(3) ? b.append(part) : b.append(part, turn()));
        }
        SunVsmWorldBounds whole;
        const bool good = b.finish(whole);
        add(good), add(uint64_t(b.count())), add(whole.lo), add(whole.hi), add(whole.valid());
        const auto small = box(300, 5);
        add(sunVsmPoseInsideEnvelope(small, whole)), add(sunVsmPoseInsideEnvelope(whole, small)), add(sunVsmPoseInsideEnvelope(small, small));
    }
}

struct Ground {
    float3 pos;
    uint32_t colour;
    float morph[2];
};
static void ground() {
    for (int k = 0; k < 3000; ++k) {
        std::vector<Ground> v(below(40));
        for (auto& p : v) p.pos = place(k % 7 ? 500.f : 8200.f), p.colour = uint32_t(r()), p.morph[0] = one(300) ? odd() : real(-90, 90), p.morph[1] = odd();
        std::vector<uint32_t> sides(v.empty() ? below(4) : 3 * below(30) + (one(20) ? 1 : 0));
        for (auto& s : sides) s = v.empty() ? 0 : one(2000) ? uint32_t(r()) | 0x80000000u : below(uint32_t(v.size()));
        const auto b = sunVsmTerrainMorphBounds(v, sides);
        add(bool(b));
        if (b) add(b->lo), add(b->hi);
        for (int i = 0; i < 4; ++i) {
            const auto piece = box(200, 40);
            const float3 eye = place(400);
            const int levels = int(below(9));
            const float reach = real(-5, 60);
            const auto c = sunVsmTerrainLodChoice(eye, piece.lo, piece.hi, levels, reach);
            add(c.level), add(c.morph.eye), add(c.morph.start), add(c.morph.end), add(c.morph.valid());
            const float next = real(-20, 20);
            add(c.morph.position(piece.hi, next));
            const uint32_t there = below(4) ? below(256) : 0;
            const int wanted = int(below(11)) - 1;
            add(sunVsmTerrainResidentLevel(wanted, levels, [&](int l) { return (there >> l & 1) != 0; }));
        }
    }
}

static void figures() {
    for (int k = 0; k < 4000; ++k) {
        std::vector<uint64_t> names(below(20));
        for (auto& n : names) n = one(200) ? 0 : one(3) ? ~uint64_t(below(400)) : 1 + uint64_t(below(900)) * 7919;
        SunVsmActorRoster list;
        const auto domain = one(50) ? box(9000, 1) : SunVsmWorldBounds{{-500, -500, -500}, {500, 500, 500}};
        add(list.begin(names, domain));
        std::shuffle(names.begin(), names.end(), r);
        for (const uint64_t n : names) {
            const auto b = box(300, 3);
            if (!one(80)) add(list.consume(one(100) ? n + 1 : n, b));
            for (uint32_t i = below(4); i; --i) {
                const auto thing = box(300, 1);
                const uint32_t slot = one(50) ? 1 : uint32_t(r());
                add(list.consumeAttachment(n, slot, thing));
            }
        }
        add(list.complete()), add(list.refused), add(uint64_t(list.attachments.size()));
        for (const auto& a : list.attachments) add(a.first), add(uint64_t(a.second));
        for (const auto n : list.expected) add(n);
    }
    for (int i = 0; i < 64; ++i) add(int(chooseLumaCasterDrawRoute(i & 1, i & 2, i & 4, i & 8, i & 16, i & 32)));
}

static uint32_t number() { return one(3) ? 0 : one(3) ? 1 : one(6) ? uint32_t(r()) : below(30) * 3; }

static macro::SelectedOpaqueCommand command() {
    using namespace macro;
    SelectedOpaqueCommand c;
    c.kind = SelectedOpaqueKind(below(8));
    const bool gpu = c.gpuSelected(), custom = c.kind == SelectedOpaqueKind::CustomOpaque;
    c.sourceSlot = one(30) ? uint32_t(r()) : below(900);
    c.owner = custom ? selectedCustomOpaqueOwner(c.sourceSlot) : selectedOpaqueOwner(c.kind == SelectedOpaqueKind::Mesh, c.sourceSlot);
    c.pipeline.id = c.vertex.id = c.index.id = 1 + below(9);
    c.cpu.instanceCount = 1;
    if (gpu) {
        c.gpuArguments.id = 3, c.gpuOffset = below(9) * 20, c.gpuDrawCount = c.kind == SelectedOpaqueKind::StrataIndirect ? 1 + below(50) : 1, c.gpuStride = 20;
        if (c.kind == SelectedOpaqueKind::GpuIcb) c.icbToken = 1 + below(9), c.icbSourceReplay = one(2);
        if (c.kind == SelectedOpaqueKind::GpuIcb && !c.icbSourceReplay) c.gpuArguments = {}, c.gpuOffset = c.gpuDrawCount = c.gpuStride = 0;
    } else {
        c.cpu.indexCount = 3 + 3 * below(50);
        if (!custom) c.cpu.instanceCount = 1 + below(4), c.instanceOrdinal = below(c.cpu.instanceCount), c.instancePalette = one(4);
    }
    if (!custom) c.macroMode = uint8_t(below(5));
    if (custom) c.customOrdinal = below(90);
    static const std::shared_ptr<int> thing = std::make_shared<int>(1);
    if (one(3)) {
        c.surfaceRay = std::shared_ptr<const SurfaceRayBinding>(thing, reinterpret_cast<const SurfaceRayBinding*>(thing.get()));
        c.surfaceRaySource = std::shared_ptr<const SurfaceRayShaderSource>(thing, reinterpret_cast<const SurfaceRayShaderSource*>(thing.get()));
        c.macroMode = 3, c.instancePalette = false;
        if (gpu) c.surfaceRayIndexBound = 3 * (1 + below(9));
        if (c.kind == SelectedOpaqueKind::StrataIndirect) c.gpuOffset = 0;
    }
    if (one(3)) switch (below(18)) {
        case 0: c.owner = number(); break;
        case 1: c.pipeline.id = 0; break;
        case 2: c.vertex.id = 0; break;
        case 3: c.index.id = 0; break;
        case 4: c.macroMode = uint8_t(below(7)); break;
        case 5: c.icbSourceReplay = !c.icbSourceReplay; break;
        case 6: c.customOrdinal = one(2) ? 65536 : number(); break;
        case 7: c.cpu.instanceCount = number(); break;
        case 8: c.instanceOrdinal = number(); break;
        case 9: c.cpu.firstInstance = number(); break;
        case 10: c.instancePalette = !c.instancePalette; break;
        case 11: c.surfaceRay.reset(); break;
        case 12: c.surfaceRayIndexBound = number(); break;
        case 13: c.gpuOffset = number(); break;
        case 14: c.cpu.indexCount = number(); break;
        case 15: c.gpuDrawCount = number(); break;
        case 16: c.gpuStride = number() + 20 * below(2); break;
        case 17: c.icbToken = number(); break;
        }
    return c;
}

static void commands() {
    using namespace macro;
    for (int k = 0; k < 200000; ++k) add(validSelectedOpaqueCommand(command()));
    for (int k = 0; k < 20000; ++k) {
        std::vector<gfx::DrawIndexedIndirectCommand> list(below(6));
        uint32_t next = 0;
        for (auto& c : list) {
            c.indexCount = one(40) ? number() : 3 + 3 * below(1000), c.instanceCount = 1 + below(5), c.firstInstance = next, c.baseVertex = one(60) ? -1 : 7;
            if (one(90)) c.instanceCount = number();
            if (one(90)) c.firstInstance = number();
            next += c.instanceCount;
        }
        uint64_t n = 5;
        add(surfaceRayMdiIndexCount(list, one(20) ? number() : next, n)), add(n);
        gfx::DrawIndexedIndirectCommand a;
        a.indexCount = number(), a.instanceCount = one(9) ? number() : 1, a.firstIndex = number(), a.baseVertex = int32_t(number()), a.firstInstance = one(9) ? number() : 0;
        const size_t indices = below(700), vertices = below(3000), step = below(5) * 15;
        add(validIcbSourceCommand(a, indices, one(50) ? size_t(1) << 40 : vertices, step));
        float4 m{9, 9, 9, 9};
        const uint32_t owner = number();
        const float depth = one(20) ? odd() : real(-.1f, 1.1f);
        add(tileReplayMetadata(owner, depth, TileReplayPhase(k % 3), one(2), m)), add(m.x), add(m.y), add(m.z), add(m.w);
    }
}

struct Seen {
    std::array<float, 3> position;
    std::array<float, 3> normal;
    std::array<float, 4> tangent;
    std::array<float, 2> uv;
    std::array<float, 4> clip;
};
static void triangles() {
    for (int k = 0; k < 40000; ++k) {
        const int64_t x = int64_t(below(1000000)) - 500000, z = int64_t(below(1000000)) - 500000;
        const int64_t far = k % 11 ? 0 : 999800000;
        GeometryClipmapSurfaceTriangle t;
        for (auto& v : t.vertices) {
            v.worldXcm = far + x + (one(9) ? 0 : below(800)), v.worldZcm = z + (one(9) ? 0 : below(800));
            v.heightMetres = one(90) ? odd() : real(-3, 3) * (k % 5 ? 1.f : 500.f);
        }
        if (one(60)) t.vertices[1] = t.vertices[0];
        for (const double n : geometryClipmapSurfaceNormal(t)) add(n);
        GeometryClipmapRenderOriginCm middle;
        middle.x = far + x - below(5000), middle.y = one(200) ? int64_t(1) << 40 : int64_t(below(400)) - 200, middle.z = z - below(5000);
        for (const auto& v : t.vertices)
            for (const float p : geometryClipmapSurfacePosition(v, middle)) add(p);
        std::array<float, 16> vp;
        for (float& f : vp) f = real(-1, 1);
        vp[15] = 60;
        if (one(80)) vp[below(16)] = odd();
        std::array<std::array<float, 2>, 3> uv;
        for (auto& u : uv) u[0] = one(300) ? odd() : real(0, 9), u[1] = real(0, 9);
        Seen s[3]{};
        add(geometryClipmapProjectedTriangle(t, middle, vp, uv, s));
        for (const auto& v : s) {
            for (const float f : v.position) add(f);
            for (const float f : v.normal) add(f);
            for (const float f : v.tangent) add(f);
            for (const float f : v.uv) add(f);
            for (const float f : v.clip) add(f);
        }
    }
}

template <class F> static void timed(const char* name, int calls, F f) {
    if (!std::getenv("NEMI_TIME")) return;
    double best = 1e9;
    for (int k = 0; k < 5; ++k) {
        const auto t = std::chrono::steady_clock::now();
        for (int i = 0; i < calls; ++i) f(i);
        best = std::min(best, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t).count() / calls);
    }
    std::printf("  %s: %.4f us\n", name, best);
}

int main() {
    envelopes();
    const uint64_t a = g;
    ground();
    const uint64_t b = g;
    figures();
    const uint64_t c = g;
    commands();
    const uint64_t d = g;
    triangles();
    std::printf("%016llx %016llx %016llx %016llx %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)c, (unsigned long long)d,
                (unsigned long long)g);
    const uint64_t kept = g;

    std::vector<SunVsmWorldBounds> boxes(256);
    std::vector<mat4> turns(256);
    for (auto& x : boxes) do x = box(300, 9); while (!x.valid());
    for (auto& m : turns)
        for (int i = 0; i < 12; ++i)
            if (i % 4 != 3) m.m[i] = real(-1, 1);
    timed("a box into the envelope", 60000, [&, e = SunVsmEnvelopeBuilder()](int i) mutable { add(e.append(boxes[size_t(i & 255)], turns[size_t(i & 255)])); });
    std::vector<Ground> v(4225);
    for (auto& p : v) p.pos.x = real(-90, 90), p.pos.y = real(-9, 9), p.pos.z = real(-90, 90), p.morph[0] = real(-9, 9);
    std::vector<uint32_t> sides(24576);
    for (auto& s : sides) s = below(4225);
    timed("the box of 4225 vertices of ground", 200, [&](int) { add(bool(sunVsmTerrainMorphBounds(v, sides))); });
    timed("a level of the ground", 100000, [&](int i) { add(sunVsmTerrainLodChoice(boxes[size_t(i & 255)].hi, boxes[7].lo, boxes[7].hi, 4, 60).level); });
    std::vector<uint64_t> names(400);
    for (size_t i = 0; i < names.size(); ++i) names[i] = 77 * i + 5;
    timed("400 figures with a thing each", 200, [&](int) {
        SunVsmActorRoster list;
        list.begin(names, {{-500, -500, -500}, {500, 500, 500}});
        for (const uint64_t n : names) list.consume(n, {{0, 0, 0}, {1, 1, 1}}), list.consumeAttachment(n, 1, {{0, 0, 0}, {1, 1, 1}});
        add(list.complete());
    });
    std::vector<macro::SelectedOpaqueCommand> list(256);
    for (auto& x : list) x = command();
    timed("the check of a command", 400000, [&](int i) { add(macro::validSelectedOpaqueCommand(list[size_t(i & 255)])); });
    GeometryClipmapSurfaceTriangle t;
    t.vertices = {{{0, 0, 1}, {200, 0, 2}, {0, 200, 1}}};
    std::array<float, 16> vp{};
    vp[0] = vp[5] = vp[10] = 1, vp[15] = 9;
    Seen s[3];
    timed("a triangle of the ground", 100000, [&](int) { add(geometryClipmapProjectedTriangle(t, {}, vp, {}, s)); });

    const uint64_t want = 0x9aab084bfcfc36bfull;
    if (kept != want) {
        std::printf("another result: %016llx\n", (unsigned long long)kept);
        return 1;
    }
    std::puts("ok");
}
