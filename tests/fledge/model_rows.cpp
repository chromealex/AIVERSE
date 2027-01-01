// What a model needs before it is drawn (engine/render/ModelRows.h, called by Model.cpp and ModelMerge.cpp): order of nodes, boxes, names of clips, built
// solids, directions for pictures, tables for the graphics device. The same as in the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/MeshBuilder.h"
#include "engine/render/ModelMerge.h"
#ifndef MODEL_ROWS_OLD
#include "engine/render/ModelRows.h"
#endif
#include <algorithm>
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
static void put(float3 v) { put(v.x), put(v.y), put(v.z); }

static void put(const Model& m) {
    for (int n : m.order) put(uint32_t(n));
    for (const auto& n : m.nodes) put(uint32_t(n.parent)), put(uint32_t(n.mesh)), put(n.t), put(n.s), put(n.r.x), put(n.r.y), put(n.r.z), put(n.r.w);
    put(m.boundsMin), put(m.boundsMax), put(uint32_t(m.meshes.size()));
    for (const auto& mesh : m.meshes) {
        put(mesh.boundsMin), put(mesh.boundsMax), put(uint32_t(mesh.deformable)), put(mesh.shadowBatch.boundsMin), put(mesh.shadowBatch.boundsMax);
        for (const auto& p : mesh.primitives) put(p.boundsMin), put(p.boundsMax), put(p.firstIndex), put(p.indexCount);
    }
    for (uint32_t i : m.indices) put(i);
    for (const auto& v : m.vertices) put(v.pos), put(v.nrm), put(v.uv.x), put(v.uv.y), put(v.tangent.x), put(v.tangent.y), put(v.tangent.z), put(v.tangent.w), put(v.color);
}

static Model model(bool still) {
    Model m;
    const int nodes = 1 + upTo(20), meshes = 1 + upTo(4), materials = 1 + upTo(3);
    for (int k = 0; k < materials; ++k) {
        Material s;
        s.doubleSided = chance(300);
        m.materials.push_back(s);
    }
    for (int k = 0; k < meshes; ++k) {
        auto& mesh = m.meshes.emplace_back();
        for (int n = upTo(4); n >= 0; --n) {
            Primitive p;
            p.firstVertex = uint32_t(m.vertices.size()), p.firstIndex = uint32_t(m.indices.size()), p.vertexCount = uint32_t(3 + upTo(20)), p.material = upTo(materials);
            const bool plain = chance(600), placed = chance(700);
            for (uint32_t i = 0; i < p.vertexCount; ++i) {
                ModelVertex v{};
                v.pos = place(4), v.nrm = normalize(place(1)), v.color = next();
                if (placed) v.uv.x = some(0, 1), v.uv.y = some(0, 1);
                if (!plain) v.tangent = {0, 1, 0, -1};
                m.vertices.push_back(v);
            }
            for (int i = 3 * upTo(12); i > 0; --i) m.indices.push_back(p.firstVertex + uint32_t(upTo(int(p.vertexCount))));
            p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            if (!still && chance(400)) {
                p.morphTargets = 1 + upTo(5);
                for (size_t i = size_t(p.morphTargets) * p.vertexCount * 6; i > 0; --i) p.morphDeltas.push_back(some(-1, 1));
                if (chance(50)) p.morphDeltas[size_t(upTo(int(p.morphDeltas.size())))] = chance(500) ? INFINITY : 3e38f;
                if (chance(50)) p.morphDeltas.pop_back();
            }
            mesh.primitives.push_back(p);
        }
        if (!still && chance(200)) mesh.shadowBatch.indexCount = uint32_t(m.indices.size());
    }
    for (int n = 0; n < nodes; ++n) {
        auto& node = m.nodes.emplace_back();
        node.name = "node " + std::to_string(n);
        node.parent = chance(700) ? upTo(nodes + 2) - 1 : -1;
        node.mesh = chance(700) ? upTo(meshes) : -1;
        node.t = place(5), node.s = {some(.5f, 2), some(.5f, 2), some(.5f, 2)};
        const float3 axis = place(1);
        const float angle = some(-3, 3);
        node.r = quat::axisAngle(axis, angle);
        node.runtimeMutable = chance(60);
    }
    return m;
}

static void models() {
    int refused = 0, joined = 0;
    for (int n = 0; n < 4000; ++n) {
        const bool still = chance(500);
        Model m = model(still);
        try {
            m.finalize();
            put(m);
            if (still && chance(700)) {
                ModelMergeOptions o;
                o.maxExtent = 1000;
                if (chance(400)) o.keepNodes = {"node 1", "node 3"};
                joined += mergeStaticPrimitives(m, o).merged;
                put(m);
            }
            prepareModelUpload(m);
            put(m);
        } catch (const std::exception& e) {
            ++refused;
            for (const char* c = e.what(); *c; ++c) put(uint32_t(uint8_t(*c)));
        }
    }
    if (refused < 50 || refused > 2000 || joined < 100) ++gFailed, std::printf("FAIL models: %d refused, %d joined\n", refused, joined);
    expect("models", 0x7b2a2dd5);
}

static void clips() {
    static const char* const words[] = {"Attack", "attack", "ATTACK", "Attack - 1", "attack_02", "Attack1", "Attack Slam", "Walk", "walk 2", "Stand", "", "Attac", "Walk\xc3\x89"};
    const int count = int(std::size(words));
    for (int n = 0; n < 5000; ++n) {
        Model m;
        for (int k = upTo(8); k > 0; --k) m.clips.emplace_back().name = words[upTo(count)];
        put(uint32_t(m.findClip(words[upTo(count)])));
    }
    expect("names of clips", 0xae9f796c);
}

static void solids() {
    for (int n = 0; n < 400; ++n) {
        std::vector<MeshBuilder> builders(size_t(1 + upTo(4)));
        std::vector<ModelPart> parts;
        for (auto& b : builders) {
            for (int k = 1 + upTo(3); k > 0; --k) {
                b.color(next() | next() << 20);
                const float3 at = place(3), size = place(2);
                if (chance(500)) b.box(at, size);
                else b.sphere(at, some(.1f, 2), 5, 7);
            }
            const float3 at = place(9), size = place(3);
            parts.push_back({"part", &b, {}, mat4::translate(at) * mat4::rotateY(some(-3, 3)) * mat4::scale(size)});
        }
        put(*modelFromParts("solid", parts));
    }
    expect("built solids", 0x4faa4fdf);
}

static void tables() {
#ifndef MODEL_ROWS_OLD
    for (int n = 0; n < 300; ++n) {
        std::vector<uint8_t> rgba(size_t(4 * (1 + upTo(300))));
        for (auto& b : rgba) b = uint8_t(next());
        std::vector<uint8_t> alpha(rgba.size() / 4), two(rgba.size() / 2);
        imageChannels(rgba, 3, 1, alpha), imageChannels(rgba, 0, 2, two);
        for (size_t i = 0; i < alpha.size(); ++i)
            if (alpha[i] != rgba[i * 4 + 3] || two[i * 2] != rgba[i * 4] || two[i * 2 + 1] != rgba[i * 4 + 1]) ++gFailed, std::puts("FAIL channels of a picture");
        std::vector<float> moves(size_t(3 * upTo(200))), out(moves.size() / 3 * 4 + 4, 7);
        for (auto& x : moves) x = some(-1, 1);
        facePixels(moves, out);
        for (size_t i = 0; i < moves.size(); ++i)
            if (out[i / 3 * 4 + i % 3] != moves[i] || out[i / 3 * 4 + 3] != 7) ++gFailed, std::puts("FAIL faces as a picture");
    }
#endif
}

static void times() {
    gState = 21;
    Model m = model(true);
    m.meshes.resize(1), m.meshes[0].primitives.resize(1), m.meshes[0].shadowBatch = {};
    for (auto& n : m.nodes) n.mesh = 0;
    auto& p = m.meshes[0].primitives[0];
    m.vertices.clear(), m.indices.clear();
    for (int i = 0; i < 100000; ++i) {
        ModelVertex v{};
        v.pos = place(4), v.uv.x = 1;
        m.vertices.push_back(v);
    }
    for (int i = 0; i < 300000; ++i) m.indices.push_back(uint32_t(upTo(100000)));
    p.firstIndex = p.firstVertex = 0, p.vertexCount = 100000, p.indexCount = 300000;
    timed("boxes of 100000 triangles", 5, [&](int) { m.finalize(); gKeep = m.order.size(); });
    p.morphTargets = 4, p.morphDeltas.assign(4 * 6 * 100000, .1f);
    timed("the same with four faces", 5, [&](int) { m.finalize(); gKeep = m.order.size(); });
    Model figure;
    for (const char* name : {"Stand", "Walk", "Run", "Death", "Attack - 1", "Attack - 2", "Spell", "Birth"}) figure.clips.emplace_back().name = name;
    timed("a clip by its name", 100000, [&](int) { gKeep = size_t(figure.findClip("Run")); });
    timed("a clip by a part of its name", 100000, [&](int) { gKeep = size_t(figure.findClip("attack")); });
    MeshBuilder b;
    b.sphere({}, 1, 100, 200);
    timed("a solid of 20000 vertices", 10, [&](int) { gKeep = modelFromParts("ball", {{"ball", &b, {}, {}}})->vertices.size(); });
}

int main() {
    models(), clips(), solids(), tables(), times();
    if (!gFailed) std::puts("model rows: as before");
    return gFailed;
}
