// Plants that lie down where something walked, and where they are rooted: the numbers of the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/GroundTreadModel.h"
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

static void walks() {
    size_t most = 0;
    for (int run = 0; run < 12; ++run) {
        TreadField f;
        const float reach = some(4, 40);
        f.configure({some(1, 20), some(.3f, 1)}, reach);
        put(f.cell());
        double now = run % 3 ? 5 : -5;
        std::vector<TreadBody> bodies;
        for (int i = 0; i < 12; ++i) {
            TreadBody b;
            b.id = uint64_t(upTo(11)), b.pos.x = some(-20, 20), b.pos.y = some(-2, 2), b.pos.z = some(-20, 20);
            b.radius = some(.1f, 2), b.height = some(.1f, 20);
            bodies.push_back(b);
        }
        float eyeX = 0, eyeZ = 0;
        for (int i = 0; i < 150; ++i) {
            for (TreadBody& b : bodies) if (upTo(3)) b.pos.x += some(-.4f, .6f), b.pos.z += some(-.5f, .5f);
            if (!upTo(40)) bodies[size_t(upTo(12))].pos.x += 30;
            eyeX += some(-.3f, 1), eyeZ += some(-.5f, .5f);
            if (!upTo(70)) eyeX -= 60;
            now += some(0, .2f);
            if (!upTo(100)) now -= 3;
            std::vector<TreadBody> seen = bodies;
            if (!upTo(10)) seen[2].pos.y = NAN, seen[3].radius = 0, seen[4].pos.x = 1e9f;
            if (!upTo(8)) seen.clear();
            f.step(seen, eyeX, upTo(60) ? eyeZ : INFINITY, now);
            put(uint32_t(f.live()));
            most = std::max(most, f.live());
            for (int k = 0; k < 20; ++k) {
                float3 at;
                at.x = eyeX + some(-reach, reach), at.y = 0, at.z = eyeZ + some(-reach, reach);
                const float high = some(-.2f, 4);
                const float3 v = f.bend(at, high, some(0, 1));
                put(v.x), put(v.y), put(v.z);
            }
            if (i % 10 == 0) for (uint8_t v : f.bytes()) put(v);
        }
    }
    std::printf("at most %zu cells\n", most);
    expect("walks", 0xeea87987);
}

static Model patch(int plants, bool good) {
    Model m;
    const int meshes = 1 + upTo(3), up = upTo(3);
    for (int k = 0; k < meshes; ++k) {
        mat4 w;
        for (float& v : w.m) v = 0;
        const float size = some(.3f, 3), turn = some(-3, 3);
        const int a = up == 0 ? 1 : 0, b = up == 2 ? 1 : 2;
        w.at(1, up) = (k & 1) && !good ? -size : size;
        w.at(0, a) = size * std::cos(turn), w.at(2, a) = size * std::sin(turn), w.at(0, b) = -size * std::sin(turn), w.at(2, b) = size * std::cos(turn);
        w.at(0, 3) = some(-2, 2), w.at(2, 3) = some(-2, 2), w.at(3, 3) = 1;
        if (!good && !upTo(6)) w.at(0, up) = .2f;
        MeshDef mesh;
        Primitive p;
        p.firstIndex = uint32_t(m.indices.size()), p.firstVertex = uint32_t(m.vertices.size());
        for (int i = 0; i < plants; ++i) {
            const float x = some(-4, 4), z = some(-4, 4), low = upTo(4) ? 0 : some(.2f, 1.5f), high = low + some(.1f, 1);
            const uint32_t first = uint32_t(m.vertices.size());
            const int points = 4 + upTo(5);
            for (int j = 0; j < points; ++j) {
                ModelVertex v;
                const float q[3]{x + some(-.1f, .1f), j < 2 ? low : low + (high - low) * float(j) / float(points), z + some(-.1f, .1f)};
                float* to = &v.pos.x;
                to[up] = q[1], to[a] = q[0], to[b] = q[2];
                if (j == 3 && i) v.pos = m.vertices[first - 1].pos;
                v.uv.x = some(-1, 2), v.uv.y = some(0, 1);
                m.vertices.push_back(v);
            }
            for (int j = 2; j < points; ++j) m.indices.insert(m.indices.end(), {first, first + uint32_t(j) - 1, first + uint32_t(j)});
        }
        p.indexCount = uint32_t(m.indices.size()) - p.firstIndex, p.vertexCount = uint32_t(m.vertices.size()) - p.firstVertex;
        mesh.primitives.push_back(p);
        m.meshes.push_back(mesh);
        Node n;
        n.mesh = k;
        if (upTo(5) || !k) m.nodes.push_back(n), m.bindWorld.push_back(w);
        else m.meshes[0].lods.push_back({}), m.meshes[0].lods.back().mesh = k;
    }
    m.boundsMin = {-6, 0, -6}, m.boundsMax = {6, some(1, 5), 6};
    if (!good && !upTo(5)) m.vertices[size_t(upTo(int(m.vertices.size())))].uv.x = 5;
    if (!good && !upTo(5)) m.indices[size_t(upTo(int(m.indices.size())))] = 1u << 30;
    return m;
}

int main() {
    walks();
    int refused = 0;
    for (int i = 0; i < 300; ++i) {
        Model m = patch(1 + upTo(30), i % 3 != 0);
        TreadModel t;
        const bool good = writeTreadRoots(m, t);
        refused += !good;
        put(good), put(t.reach), put(t.up);
        for (const ModelVertex& v : m.vertices) put(v.uv.x), put(v.uv.y), put(tread_detail::unpackUv(v.uv.x));
    }
    std::printf("%d refused\n", refused);
    expect("roots", 0x6a55efaf);
    TreadField f;
    f.configure({}, 24);
    std::vector<TreadBody> bodies(20);
    int frame = 0;
    timed("a frame with 20 bodies", 60, [&](int) {
        ++frame;
        for (size_t i = 0; i < bodies.size(); ++i) bodies[i].id = i, bodies[i].pos = {float(i) - 10 + float(frame) * .01f, 0, float(i % 5)};
        f.step(bodies, 0, 0, frame * .016);
    });
    timed("how a plant leans", 10000, [&](int i) { gKeep = f.bend({float(i % 20) - 10, 0, 1}, .5f).x; });
    const Model large = patch(4000, true);
    timed("roots of 4000 plants a mesh", 1, [&](int) {
        Model m = large;
        TreadModel t;
        gKeep = writeTreadRoots(m, t);
    });
    return gFailed != 0;
}
