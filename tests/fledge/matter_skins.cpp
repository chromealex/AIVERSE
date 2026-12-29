// Meshes put together from simple solids and the skins of matter that melts, gives way or bends (engine/render/MeshBuilder.h, HeatSurface.h,
// GroundSurface.h): every corner is that of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/GroundSurface.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace nemi;
using namespace nemi::render;
static uint32_t gState = 1, gHash = 2166136261u;
static int gFailed = 0;
static uint32_t next() { return gState = gState * 1664525u + 1013904223u, gState >> 8; }
static int upTo(int n) { return int(next() % uint32_t(n)); }
static bool chance(int perThousand) { return upTo(1000) < perThousand; }
static float some(float lo, float hi) { return lo + (hi - lo) * float(next() % 65536) / 65535.f; }
static void put(uint32_t v) {
    for (int i = 0; i < 4; ++i, v >>= 8) gHash = (gHash ^ (v & 255)) * 16777619u;
}
static void put(float v) {
    if (v == 0) v = 0;
    uint32_t bits;
    std::memcpy(&bits, &v, 4);
    put(std::isnan(v) ? 0x7fc00000u : bits);
}
static void put(const MeshBuilder& b) {
    put(uint32_t(b.vertexCount())), put(uint32_t(b.indices().size()));
    for (const auto& v : b.vertices()) put(v.pos.x), put(v.pos.y), put(v.pos.z), put(v.nrm.x), put(v.nrm.y), put(v.nrm.z), put(v.rgba);
    for (uint32_t i : b.indices()) put(i);
}
static void expect(const char* what, uint32_t want) {
    if (gHash != want) ++gFailed, std::printf("FAIL %s: %08x, want %08x\n", what, gHash, want);
    gHash = 2166136261u;
}
static volatile size_t gKeep;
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
static float3 place(float size) {
    float3 v;
    v.x = some(-size, size), v.y = some(-size, size), v.z = some(-size, size);
    return v;
}

static void solids() {
    for (int i = 0; i < 1500; ++i) {
        MeshBuilder b;
        for (int k = upTo(5); k >= 0; --k) {
            if (chance(500)) {
                const float3 at = place(5), axis = place(1);
                const float angle = some(-3, 3), size = some(-2, 2);
                b.transform(mat4::trs(at, quat::axisAngle(axis, angle), {size, 1, chance(100) ? 0.f : 1.5f}));
            }
            b.color(next());
            const float3 a = place(3), c = place(3);
            const float r = some(0, 3), h = chance(50) ? 0.f : some(-1, 4), top = some(-1, 3);
            const int parts = upTo(20);
            switch (upTo(6)) {
            case 0: b.box(a, c); break;
            case 1: { const float3 d = place(3); b.quad(a, c, chance(100) ? a : d, d); break; }
            case 2: { const bool ends = chance(700); b.cylinder(a, r, h, parts, ends, top); break; }
            case 3: b.cone(a, r, h, parts); break;
            case 4: { const int rings = 1 + upTo(9); b.sphere(a, r, rings, parts); break; }
            default: b.disc(a, r, parts);
            }
        }
        put(b);
    }
    expect("solids", 0x6375e610);
}

static void heats() {
    const auto all = heat::materials();
    int melted = 0;
    for (int i = 0; i < 160; ++i) {
        heat::HeatConfig c;
        for (int& n : c.size) n = 2 + upTo(12);
        c.cell = some(.02f, .5f), c.ambient = some(200, 2500);
        heat::HeatField f(c);
        for (int k = 1 + upTo(6); k > 0; --k) {
            std::array<int, 3> from, size;
            for (int a = 0; a < 3; ++a) from[size_t(a)] = upTo(c.size[size_t(a)]), size[size_t(a)] = 1 + upTo(6);
            const auto& m = all[size_t(upTo(int(all.size())))];
            const float kelvin = some(250, 2600);
            f.box(from, size, m.name, kelvin);
        }
        for (int k = upTo(20); k > 0; --k) {
            const int x = upTo(c.size[0]), y = upTo(c.size[1]), z = upTo(c.size[2]);
            const uint8_t m = uint8_t(upTo(int(all.size()) + 1));
            const float kelvin = some(250, 3000);
            f.set(x, y, z, m, kelvin);
        }
        for (int k = upTo(4); k > 0; --k) f.step();
        HeatSurface s;
        for (int twice = 0; twice < 2; ++twice) {
            heatSurface(f, s);
            for (const auto& p : s.parts) put(p);
        }
        for (size_t k = 0; k < f.cells(); ++k) melted += f.liquid(k);
    }
    for (int i = 0; i < 100; ++i) {
        const float3 c = heatColour(next() & 0xffffffu);
        put(c.x), put(c.y), put(c.z);
    }
    if (melted < 5000) ++gFailed, std::printf("FAIL too little melt: %d\n", melted);
    expect("hot matter", 0xc7bcb066);
}

static void grounds() {
    for (int i = 0; i < 60; ++i) {
        ground::GroundConfig c;
        c.size = {1 + upTo(80), 1}, c.size[1] = 1 + upTo(80);
        c.cell = some(.02f, .3f), c.depth = some(.1f, 1), c.material = ground::materials()[size_t(upTo(7))].name;
        if (chance(300)) c.size[size_t(upTo(2))] = 33;
        ground::GroundField f(c);
        const float w = float(c.size[0]) * c.cell, d = float(c.size[1]) * c.cell;
        for (int k = upTo(5); k > 0; --k) {
            const float x = some(0, w), z = some(0, d), r = some(.05f, 2), h = some(-.3f, .5f);
            f.heap(x, z, r, h);
        }
        for (int k = upTo(9); k > 0; --k) {
            ground::GroundTool t;
            t.at[0] = some(0, w), t.at[1] = some(0, d), t.width = some(.05f, 1), t.length = some(.05f, 1), t.load = some(100, 5000), t.shape = ground::GroundTool::Shape(upTo(4));
            f.press(t);
        }
        MeshBuilder b;
        if (chance(300)) b.box({0, 0, 0}, {1, 1, 1});
        const auto [tw, td] = f.tiles();
        for (int z = 0; z < td; ++z)
            for (int x = 0; x < tw; ++x) groundTile(f, x, z, b);
        put(b);
    }
    expect("soft ground", 0x3f60c0da);
    for (int i = 0; i < 80; ++i) {
        ground::SoftBodyConfig c;
        for (int& n : c.cells) n = 1 + upTo(9);
        c.at[1] = some(0, 1), c.material = ground::softMaterials()[size_t(upTo(int(ground::softMaterials().size())))].name;
        ground::SoftBody s(c);
        ground::SoftPress p;
        p.at = {some(0, .5f), .8f, .2f}, p.half[0] = .3f;
        for (int k = upTo(12); k > 0; --k) s.step(.02f, nullptr, std::span(&p, 1));
        MeshBuilder b;
        softBodySurface(s, b);
        if (chance(300)) softBodySurface(s, b);
        put(b);
    }
    expect("soft bodies", 0x2d084dcd);
}

static void times() {
    timed("a box", 20000, [&](int) { MeshBuilder b; gKeep = b.box({0, 1, 0}, {1, 2, 3}).vertexCount(); });
    MeshBuilder kept;
    timed("a box more", 20000, [&](int i) { if (i % 1000 == 0) kept.clear(); gKeep = kept.box({0, 1, 0}, {1, 2, 3}).vertexCount(); });
    timed("a ball", 3000, [&](int) { MeshBuilder b; gKeep = b.sphere({0, 1, 0}, 2).vertexCount(); });
    timed("a cylinder", 3000, [&](int) { MeshBuilder b; gKeep = b.cylinder({0, 1, 0}, 2, 1).vertexCount(); });
    heat::HeatConfig c;
    heat::HeatField f(c);
    f.box({4, 0, 4}, {20, 9, 20}, "ice", 290), f.box({8, 9, 8}, {6, 4, 6}, "iron", 1700);
    HeatSurface s;
    timed("skin of hot matter", 6, [&](int) { heatSurface(f, s); gKeep = s.parts[0].vertexCount(); });
    ground::GroundField g{ground::GroundConfig{}};
    timed("a tile of soft ground", 200, [&](int) { MeshBuilder b; groundTile(g, 0, 0, b); gKeep = b.vertexCount(); });
    ground::SoftBody body{ground::SoftBodyConfig{}};
    timed("skin of a soft body", 1000, [&](int) { MeshBuilder b; softBodySurface(body, b); gKeep = b.vertexCount(); });
}

int main() {
    solids(), heats(), grounds(), times();
    if (!gFailed) std::puts("solids and skins of soft matter: as before");
    return gFailed;
}
