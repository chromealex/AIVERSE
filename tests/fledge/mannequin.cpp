// Plain solids and the figure that walks: the numbers of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/ProceduralHumanoid.h"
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


static void put(const std::string& s) { for (char c : s) put(c); }
static void put(float3 v) { put(v.x), put(v.y), put(v.z); }
static void put(const Model& m) {
    for (const Node& n : m.nodes) put(n.name), put(n.parent), put(n.mesh), put(n.t), put(int(n.children.size()));
    for (int i : m.order) put(i);
    for (const MeshDef& mesh : m.meshes) {
        put(mesh.name);
        for (const Primitive& p : mesh.primitives) put(p.material), put(p.firstIndex), put(p.indexCount), put(p.firstVertex), put(p.vertexCount);
    }
    for (const Material& a : m.materials) put(a.name), put(a.baseColor.x), put(a.metallic), put(a.roughness), put(a.castShadow), put(a.vertexColors);
    for (const ModelVertex& v : m.vertices) put(v);
    for (uint32_t i : m.indices) put(i);
}
static void put(const AnimClip& c) {
    put(c.name), put(c.duration);
    for (const AnimChannel& a : c.channels) {
        put(a.node), put(a.path), put(a.interp), put(a.comps);
        for (float v : a.times) put(v);
        for (float v : a.values) put(v);
    }
}
static float3 point(float r) {
    float3 p;
    p.x = some(-r, r), p.y = some(-r, r), p.z = some(-r, r);
    return p;
}
static void solids(int count) {
    int refused = 0;
    for (int i = 0; i < count; ++i) {
        Model m;
        m.nodes.resize(2);
        addProceduralMaterial(m, {"a", {1, .5f, .2f, 1}, some(0, 1), some(0, 1)});
        addProceduralMaterial(m, {"b"});
        ProceduralMeshWriter w(m, upTo(2), "thing");
        try {
            if (upTo(20)) w.setMaterial(0);
            for (int k = upTo(5); k >= 0; --k) {
                if (!upTo(3)) w.setMaterial(upTo(30) ? upTo(2) : 2);
                const float3 a = point(3), b = point(1);
                quat q;
                q.x = some(-1, 1), q.y = some(-1, 1), q.z = some(-1, 1), q.w = some(-1, 1);
                if (upTo(3)) q = qnormalize(q);
                const float ra = some(0, 1), rb = some(0, 1);
                const int rings = upTo(9), parts = upTo(14);
                switch (upTo(4)) {
                case 0: w.box(a, {ra, rb, .3f}, q); break;
                case 1: w.ellipsoid(a, {ra, rb, .3f}, q, rings, parts); break;
                case 2: w.frustum(a, upTo(20) ? a + b : a, ra, rb, parts, rings & 1); break;
                default: w.disc(a, b, ra, parts);
                }
            }
            put(w.finish());
        } catch (const std::exception& e) { put(std::string(e.what())), ++refused; }
        put(m);
    }
    std::printf("%d of %d refused\n", refused, count);
    expect("solids", 0x6d852582);
}

int main() {
    solids(2000);
    humanoid::HumanoidBones b;
    Model m = humanoid::makeHumanoid(&b);
    humanoid::addGaitVariants(m, b, 5);
    put(m);
    for (int i : b.fingers) put(i);
    expect("bones", 0xd27d0a82);
    float bits = 0;
    for (const AnimClip& c : m.clips) for (const AnimChannel& a : c.channels) for (float v : a.values) bits += std::abs(v);
    std::printf("%zu clips, %.5f\n", m.clips.size(), bits);
    if (const char* to = std::getenv("NEMI_CLIPS"); FILE* f = to ? std::fopen(to, "wb") : nullptr) {
        for (const AnimClip& c : m.clips) for (const AnimChannel& a : c.channels) std::fwrite(a.values.data(), 4, a.values.size(), f);
        std::fclose(f);
    }
    for (const AnimClip& c : m.clips) put(c);
    expect("clips", 0x4f374ed9);
    humanoid::MannequinStyle style;
    style.segments = 11;
    put(humanoid::addMannequinMeshes(m, b, style));
    put(m);
    expect("body", 0xe48f755b);
    timed("a figure with its moves", 1, [&](int) { gKeep = humanoid::makeHumanoid().clips[1].channels[3].values[5]; });
    timed("its body", 1, [&](int) {
        Model one = humanoid::makeHumanoidSkeleton();
        gKeep = humanoid::addMannequinMeshes(one, b);
    });
    return gFailed != 0;
}
