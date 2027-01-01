// Boxes around figures in every pose, for the shadow of the sun (engine/render/SunShadowSkinSource.h, SunShadowBakedSource.h): the numbers of the
// old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/SunShadowBakedSource.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
template <class T> static void put(T v) {
    uint8_t b[sizeof v];
    std::memcpy(b, &v, sizeof v);
    for (uint8_t x : b) gHash = (gHash ^ x) * 16777619u;
}
static void put(float v) { put(v == 0 ? 0u : std::bit_cast<uint32_t>(v)); }
static void put(bool good, const SunVsmWorldBounds& b) {
    put(good);
    if (good) put(b.lo.x), put(b.lo.y), put(b.lo.z), put(b.hi.x), put(b.hi.y), put(b.hi.z);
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

static float3 place(float size) {
    float3 v;
    v.x = some(-size, size), v.y = some(-size, size), v.z = some(-size, size);
    return v;
}
static mat4 turn(float size) {
    const float3 p = place(size), axis = place(1);
    const float angle = some(-3, 3), s = some(.5f, 1.5f);
    return mat4::trs(p, quat::axisAngle(axis, angle), {s, 1, s});
}

static void build(Model& m, int joints, int parts, int vertices, int faces) {
    m.vb = {1}, m.ib = {2};
    m.nodes.resize(size_t(joints) + 1);
    m.nodes[0].mesh = 0, m.nodes[0].skin = 0;
    m.skins.resize(1);
    for (int j = 0; j < joints; ++j) m.skins[0].joints.push_back(j + 1), m.skins[0].inverseBind.push_back(turn(1));
    m.meshes.resize(1);
    if (faces) m.morphTex = {5}, m.morphTexWidth = 2048;
    for (int k = 0; k < parts; ++k) {
        auto& p = m.meshes[0].primitives.emplace_back();
        p.firstVertex = uint32_t(m.vertices.size()), p.vertexCount = uint32_t(vertices), p.firstIndex = uint32_t(m.indices.size()), p.indexCount = uint32_t(vertices / 2 * 3);
        const int palette = std::min(joints, 1 + upTo(12));
        const int from = upTo(joints - palette + 1);
        for (int j = 0; j < palette; ++j) p.jointPalette.push_back(uint16_t(from + j));
        for (int i = 0; i < vertices; ++i) {
            auto& v = m.vertices.emplace_back();
            v.pos = place(2);
            for (int c = 0; c < 4; ++c) v.joints[c] = uint8_t(upTo(palette)), v.weights[c] = uint8_t(c && upTo(2) ? 0 : 1 + upTo(200));
        }
        for (uint32_t i = 0; i < p.indexCount; ++i) m.indices.push_back(p.firstVertex + uint32_t(upTo(vertices)));
        p.morphTargets = faces;
        for (int i = 0; i < faces * vertices * 6; ++i) p.morphDeltas.push_back(some(-.2f, .2f));
    }
}
static void spoil(Model& m) {
    auto& p = m.meshes[0].primitives[0];
    switch (upTo(12)) {
    case 0: m.vertices[size_t(m.indices[p.firstIndex])].pos.y = NAN; break;
    case 1: m.vertices[size_t(m.indices[p.firstIndex])].pos.y = 9000; break;
    case 2: std::memset(m.vertices[size_t(m.indices[p.firstIndex])].weights, 0, 4); break;
    case 3: m.vertices[size_t(m.indices[p.firstIndex])].joints[0] = 200; break;
    case 4: m.indices[p.firstIndex] = 100000; break;
    case 5: p.indexCount -= 1; break;
    case 6: p.vertexCount += 100000; break;
    case 7: if (p.morphTargets) p.morphDeltas.pop_back(); break;
    case 8: if (p.morphTargets) p.morphDeltas[1] = INFINITY; break;
    case 9: p.morphAliasMesh = 0; break;
    case 10: m.vb = {}; break;
    default: p.morphTargets += 1;
    }
}
static void bake(Model& m, int rows) {
    auto& b = m.baked;
    b.tex = {3}, b.skin = 0, b.joints = int(m.skins[0].joints.size()), b.rows = rows, b.fps = some(5, 30);
    for (int at = 1; at < rows;) {
        const int n = std::min(rows - at, 1 + upTo(12));
        b.clips.push_back({at, n}), at += n;
    }
    for (int i = 0; i < rows * b.joints; ++i) {
        const mat4 t = turn(4);
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 4; ++c) b.pending.push_back(t.at(r, c));
    }
}
static BakedSample sample(const Model& m) {
    BakedSample s;
    s.clipA = upTo(int(m.baked.clips.size()) + 1) - 1, s.clipB = upTo(int(m.baked.clips.size()) + 1) - 1;
    s.timeA = some(0, 4), s.timeB = some(-.1f, 4), s.loopA = upTo(2), s.loopB = upTo(2), s.mix = some(-.2f, 1.2f);
    if (chance(20)) s.timeA = NAN;
    if (chance(20)) s.clipB = 99;
    if (chance(20)) s.mix = INFINITY;
    if (chance(20)) s.timeB = 1e9f;
    return s;
}

static void figures() {
    int kept = 0, bakedOnes = 0;
    for (int run = 0; run < 1500; ++run) {
        Model m;
        const int joints = 1 + upTo(20), parts = 1 + upTo(4), vertices = 4 + upTo(40), faces = upTo(3) ? 0 : 1 + upTo(5);
        build(m, joints, parts, vertices, faces);
        if (chance(150)) spoil(m);
        m.sunVsmSkinCatalog = captureSunVsmSkinCatalog(m);
        put(bool(m.sunVsmSkinCatalog)), kept += bool(m.sunVsmSkinCatalog);
        bake(m, 1 + upTo(30));
        if (chance(50)) m.baked.pending[size_t(upTo(int(m.baked.pending.size())))] = chance(500) ? NAN : 9000.f;
        if (chance(30)) m.baked.clips.push_back({m.baked.rows, 2});
        m.sunVsmBakedCatalog = captureSunVsmBakedCatalog(m);
        put(bool(m.sunVsmBakedCatalog)), bakedOnes += bool(m.sunVsmBakedCatalog);
        if (const auto& c = m.sunVsmBakedCatalog)
            for (const auto& b : c->bounds) put(true, b);
        for (int k = 0; k < 6; ++k) {
            std::vector<mat4> pose(m.nodes.size());
            const float far = chance(30) ? 9000 : 6;
            for (auto& p : pose) p = turn(far);
            float weights[8];
            for (float& w : weights) w = chance(10) ? NAN : some(-2, 2);
            const size_t part = size_t(upTo(int(m.meshes[0].primitives.size()) + 1));
            SunVsmWorldBounds b;
            const bool first = sunVsmSkinPrimitiveBounds(m, 0, part, m.skins[0], pose, b, chance(20) ? nullptr : weights);
            put(first, b);
            const bool second = sunVsmMorphPrimitiveBounds(m, 0, part, weights, b);
            put(second, b);
            const BakedSample s = sample(m);
            float4 rows;
            const bool third = sunVsmBakedRows(m, s, rows);
            put(third);
            if (third) put(rows.x), put(rows.y), put(rows.z);
            const bool fourth = sunVsmBakedSampleBounds(m, s, b);
            put(fourth, b);
            const bool fifth = sunVsmBakedMorphBounds(m, s, 0, part, weights, b);
            put(fifth, b);
        }
    }
    put(kept), put(bakedOnes);
    if (kept < 1200 || bakedOnes < 1000) ++gFailed, std::printf("FAIL too few figures: %d, %d\n", kept, bakedOnes);
    expect("figures", 0x326f869f);
}

static void times() {
    Model m;
    build(m, 40, 3, 6000, 0);
    timed("boxes of the joints", 60, [&](int) { gKeep = double(captureSunVsmSkinCatalog(m)->revision); });
    m.sunVsmSkinCatalog = captureSunVsmSkinCatalog(m);
    bake(m, 300);
    timed("boxes of a baked animation", 30, [&](int) { gKeep = double(captureSunVsmBakedCatalog(m)->rows); });
    m.sunVsmBakedCatalog = captureSunVsmBakedCatalog(m);
    std::vector<mat4> pose(m.nodes.size());
    for (auto& p : pose) p = turn(6);
    SunVsmWorldBounds b;
    timed("a part in a pose", 20000, [&](int) { gKeep = sunVsmSkinPrimitiveBounds(m, 0, 1, m.skins[0], pose, b); });
    BakedSample s;
    s.clipA = s.clipB = 0;
    float4 rows;
    timed("rows of a baked animation", 200000, [&](int) { gKeep = sunVsmBakedRows(m, s, rows); });
}

int main() {
    figures(), times();
    if (!gFailed) std::puts("boxes around figures: as before");
    return gFailed;
}
