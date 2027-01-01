// Where the vertices of a drawn part are for those that need them outside of the graphics device: moved by faces and joints, by the wind of leaves and
// plants, or by their node (engine/render/MovedVertices.h and what calls it). The same as in the old C++. NEMI_TIME=1 prints how long it takes.
#include "engine/render/GiModelGeometry.h"
#include "engine/render/LumaModelDrawCasterSource.h"
#include "engine/render/SunShadowImpostorSource.h"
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
static mat4 matrix(float far, bool even = false) {
    const float3 at = place(far), axis = place(1);
    const float angle = some(-3, 3), x = some(-2, 2), y = some(.2f, 2);
    mat4 m = mat4::trs(at, quat::axisAngle(axis, angle), even ? float3{1, 1, 1} : float3{x, y, 1});
    if (chance(20)) m.m[size_t(upTo(16))] = chance(500) ? NAN : 0;
    return m;
}
static ModelVertex vertex(float size, int joints) {
    ModelVertex v{};
    v.pos = place(size), v.nrm = normalize(place(1));
    v.uv.x = some(0, 1), v.uv.y = some(0, 1);
    for (auto& j : v.joints) j = uint8_t(upTo(joints));
    for (auto& w : v.weights) w = chance(300) ? 0 : uint8_t(next());
    v.color = next() ^ next() << 12;
    if (chance(2)) v.pos.x = NAN;
    if (chance(2)) v.pos.y = 20000;
    return v;
}
static float4 breeze() {
    float4 w;
    w.x = some(-1, 1), w.y = some(-1, 1), w.z = some(-4096, 4096), w.w = some(0, 1);
    if (chance(50)) w.x = 1.1f;
    if (chance(20)) w.w = NAN;
    return w;
}

static void winds() {
    int good = 0;
    for (int n = 0; n < 20000; ++n) {
        const ModelVertex v = vertex(5, 4);
        const mat4 m = matrix(chance(50) ? 60000.f : 500.f);
        const float4 w = breeze();
        const auto kind = CanonicalVertexMotionKind(upTo(6));
        float3 at{1, 2, 3};
        const bool ok = canonicalVertexMotionPosition(kind, v, m, w, at);
        put(uint32_t(ok)), put(uint32_t(canonicalCanopyParamsValid(w))), put(uint32_t(modelCpuFiniteAffine(m)));
        if (ok) put(at), ++good;
        float reach = 0;
        const float least = some(0, 2);
        put(uint32_t(sunVsmPackedWindLocalOffset(w, least, reach))), put(reach);
    }
    if (good < 6000) ++gFailed, std::printf("FAIL too few vertices in the wind: %d\n", good);
    expect("leaves in the wind", 0x59deb4ba);
}

static CheckedPackedWindRig rigOf(int parts) {
    static const wind::WindMaskLibrary masks;
    std::vector<wind::WindNodeDesc> list;
    for (int i = 0; i < parts; ++i) {
        wind::WindNodeDesc d;
        d.parent = i ? upTo(i) : -1;
        const float3 a = place(5), b = place(1);
        d.pivot = {a.x, a.y, a.z}, d.tip = {a.x + b.x, a.y + b.y, a.z + b.z};
        list.push_back(d);
    }
    std::vector<uint8_t> rig, atlas;
    int w = 0, h = 0;
    const uint64_t seed = next();
    wind::packWindRig(wind::buildWindRig(list, {}, masks, seed), rig, w, h);
    masks.packAtlas(atlas, w, h);
    if (chance(100)) rig[size_t((1 + upTo(parts) * 4) * 4 + 10)] = uint8_t(next()); // a part on one that is not before it
    if (chance(100)) rig[size_t((1 + upTo(parts) * 4) * 4 + 12)] = 200;             // no such curve
    CheckedPackedWindRig out;
    out.nodes = uint32_t(parts);
    out.rig.pixels = std::make_shared<std::vector<uint8_t>>(rig), out.atlas.pixels = std::make_shared<std::vector<uint8_t>>(atlas);
    out.rig.width = out.atlas.width = wind::kTextureWidth;
    return out;
}

static void parts() {
    int good = 0, whole = 0;
    for (int n = 0; n < 500; ++n) {
        const int count = 1 + upTo(30);
        const CheckedPackedWindRig rig = rigOf(count);
        std::vector<ModelVertex> vertices;
        std::vector<uint32_t> sides;
        for (int i = 0; i < 30; ++i) {
            vertices.push_back(vertex(5, 4));
            vertices.back().color = (vertices.back().color & 0xffff0000u) | (chance(100) ? 0xffffu : uint32_t(upTo(chance(50) ? count + 2 : count)));
            sides.push_back(uint32_t(i));
        }
        const mat4 m = matrix(500);
        const float4 w = breeze();
        for (uint32_t i : sides) {
            float3 at{};
            const bool ok = movedVertices(VertexMoving::Parts, vertices, std::span(&i, 1), m, rig.movers(w), std::span(&at, 1));
            put(uint32_t(ok));
            if (ok) put(at), ++good;
        }
        Primitive p;
        p.firstVertex = uint32_t(upTo(3)), p.vertexCount = uint32_t(20 + upTo(10));
        for (const auto kind : {CheckedVertices::Parts, CheckedVertices::Card, CheckedVertices::White}) {
            if (kind == CheckedVertices::White)
                for (auto& v : vertices) v.color = 0xffffffffu;
            float3 lo{1e30f, 1e30f, 1e30f}, hi{-1e30f, -1e30f, -1e30f};
            const bool ok = checkedVertexBox(kind, vertices, std::span(sides).subspan(5, 6), p, 8192, rig.movers({}), lo, hi);
            put(uint32_t(ok));
            if (ok) put(lo), put(hi), ++whole;
        }
        put(sunVsmShortestPart(rig));
    }
    if (good < 5000 || whole < 500) ++gFailed, std::printf("FAIL too few swaying vertices: %d, %d\n", good, whole);
    expect("parts that sway", 0xe1b0a1d8);
}

static Model figure(bool bent) {
    Model m;
    m.vb.id = m.ib.id = m.morphTex.id = 1, m.morphTexWidth = 64;
    for (int k = 1 + upTo(2); k > 0; --k) {
        Image i;
        i.width = 1 + upTo(90), i.height = 1 + upTo(90);
        i.rgba.resize(size_t(i.width * i.height) * 4 - (chance(100) ? 1 : 0));
        for (auto& b : i.rgba) b = uint8_t(next());
        m.images.push_back(std::move(i));
    }
    for (int k = 1 + upTo(3); k > 0; --k) {
        Material s;
        s.baseColor.x = some(0, 1.5f), s.baseColor.y = some(0, 1), s.baseColor.z = some(0, 1), s.metallic = some(0, 1);
        s.baseTex = chance(700) ? upTo(int(m.images.size())) : -1, s.mrTex = chance(500) ? upTo(int(m.images.size())) : -1;
        s.castShadow = !chance(100);
        m.materials.push_back(s);
    }
    const int joints = 1 + upTo(6);
    m.nodes.resize(size_t(2 + joints));
    for (size_t n = 0; n < m.nodes.size(); ++n) {
        m.bindWorld.push_back(mat4::translate(place(3)));
        m.nodes[n].parent = -1, m.order.push_back(int(n));
        m.nodes[n].t = place(2);
    }
    if (bent) {
        Skin& s = m.skins.emplace_back();
        for (int j = 0; j < joints; ++j) {
            s.joints.push_back(2 + j);
            s.inverseBind.push_back(mat4::translate(place(2)));
        }
    }
    for (int k = 0; k < 2; ++k) {
        auto& mesh = m.meshes.emplace_back();
        m.nodes[size_t(k)].mesh = k;
        const bool skinned = bent && chance(700);
        if (skinned) m.nodes[size_t(k)].skin = 0;
        for (int n = 1 + upTo(2); n > 0; --n) {
            Primitive p;
            p.material = upTo(int(m.materials.size()));
            p.firstVertex = uint32_t(m.vertices.size()), p.vertexCount = uint32_t(3 + upTo(12)), p.firstIndex = uint32_t(m.indices.size());
            if (skinned)
                for (int j = 0; j < joints; ++j) p.jointPalette.push_back(uint16_t(upTo(joints)));
            for (uint32_t v = 0; v < p.vertexCount; ++v) {
                m.vertices.push_back(vertex(3, joints + (chance(10) ? 1 : 0)));
                if (std::isnan(m.vertices.back().pos.x)) m.vertices.back().pos.x = 0;
            }
            for (int i = 3 * (1 + upTo(8)); i > 0; --i) m.indices.push_back(chance(2) ? 99999 : p.firstVertex + uint32_t(upTo(int(p.vertexCount))));
            p.indexCount = uint32_t(m.indices.size()) - p.firstIndex;
            if (bent && chance(500)) {
                p.morphTargets = 1 + upTo(4);
                for (size_t i = size_t(p.morphTargets) * p.vertexCount * 6; i > 0; --i) p.morphDeltas.push_back(some(-1, 1));
                if (chance(50)) p.morphDeltas.pop_back();
            }
            mesh.primitives.push_back(p);
        }
    }
    return m;
}
static Pose poseOf(const Model& m) {
    Pose out(m.nodes.size());
    for (auto& n : out) {
        n.t = place(2);
        const float3 axis = place(1);
        const float angle = some(-3, 3);
        n.r = quat::axisAngle(axis, angle);
        for (int k = 0; k < 4; ++k) n.w[k] = chance(400) ? 0 : some(-1, 1);
    }
    return out;
}
static void put(bool ok, const std::vector<GeometryClipmapLumaSceneCaster>& list) {
    put(uint32_t(ok)), put(uint32_t(list.size()));
    for (const auto& c : list)
        for (const float4& v : {c.triangle.a, c.triangle.b, c.triangle.c}) put(v.x), put(v.y), put(v.z), put(v.w);
}

static void figures() {
    int thrown = 0, cast = 0;
    for (int n = 0; n < 1200; ++n) {
        const bool bent = chance(600);
        Model m = figure(bent);
        const Pose pose = poseOf(m);
        const mat4 world = matrix(100, chance(500));
        try {
            const auto g = giModelGeometry(m, world, chance(700) ? &pose : nullptr);
            put(uint32_t(g.triangles.size()));
            for (const auto& t : g.triangles) put(t.a), put(t.b), put(t.c), put(t.surface);
            for (const auto& a : g.albedos) put(a);
        } catch (const std::exception&) { put(7u), ++thrown; }
        std::vector<mat4> nodes;
        worldMatrices(m, pose, nodes);
        LumaRigidCasterDrawInputs draw;
        draw.nodeWorld = nodes, draw.materials = m.materials;
        draw.allowDeformation = bent;
        if (bent && chance(700)) draw.pose = pose;
        if (!bent && chance(500)) {
            const auto graph = chance(500) ? terraweave::canopyWindGraph() : chance(500) ? terraweave::horizonSpatialWindGraph() : terraweave::horizonExactFieldWindGraph();
            for (auto& s : m.materials)
                if (chance(600)) s.shaderGraph = graph;
            draw.checkedCanopyParams = breeze();
        }
        std::vector<GeometryClipmapLumaSceneCaster> list;
        const size_t limit = chance(100) ? 5 : 1000;
        const bool ok = appendLumaRigidIndexedCasters(m, world, m.vertices, [&](size_t, size_t, const Primitive& p) { return std::span<const uint32_t>(m.indices).subspan(p.firstIndex, p.indexCount); },
                                                      list, limit, {}, &draw);
        put(ok, list), cast += ok;
        list.clear();
        const bool plain = appendLumaRigidModelCasters(m, world, list, limit);
        put(plain, list);
    }
    if (thrown < 30 || thrown > 600 || cast < 500) ++gFailed, std::printf("FAIL figures: %d refused, %d cast\n", thrown, cast);
    expect("figures", 0x8a709b5e);
}

static void times() {
    gState = 11;
    const ModelVertex v = vertex(5, 4);
    const mat4 m = mat4::translate({4, 5, 6});
    float3 at;
    timed("a leaf in the wind", 100000, [&](int) { gKeep = size_t(canonicalVertexMotionPosition(CanonicalVertexMotionKind::Canopy, v, m, {.5f, .5f, 1, 1}, at)); });
    float reach;
    timed("reach of the wind", 100000, [&](int) { gKeep = size_t(sunVsmPackedWindLocalOffset({.5f, .5f, 1, 1}, 1, reach)); });
    Model big = figure(true);
    while (big.meshes[0].primitives[0].jointPalette.empty() || !big.meshes[0].primitives[0].morphTargets) big = figure(true);
    auto& p = big.meshes[0].primitives[0];
    big.meshes[0].primitives.resize(1), big.meshes.resize(1), big.nodes[1].mesh = -1;
    for (auto& s : big.materials) s.castShadow = true, s.baseTex = s.mrTex = -1;
    big.vertices.clear(), big.indices.clear(), p.firstIndex = p.firstVertex = 0, p.vertexCount = 20000, p.indexCount = 60000;
    for (int i = 0; i < 20000; ++i) {
        big.vertices.push_back(vertex(3, 1));
        big.vertices.back().pos = place(3);
    }
    for (int i = 0; i < 60000; ++i) big.indices.push_back(uint32_t(upTo(20000)));
    p.morphDeltas.assign(size_t(p.morphTargets) * 20000 * 6, .1f);
    const Pose pose = poseOf(big);
    timed("20000 triangles with joints and faces", 5, [&](int) { gKeep = giModelGeometry(big, {}, &pose).triangles.size(); });
    Model still = big;
    still.nodes[0].skin = -1, still.skins.clear(), still.meshes[0].primitives[0].jointPalette.clear(), still.meshes[0].primitives[0].morphTargets = 0;
    timed("20000 still triangles as casters", 5, [&](int) {
        std::vector<GeometryClipmapLumaSceneCaster> list;
        gKeep = size_t(appendLumaRigidModelCasters(still, m, list, 60000)) + list.size();
    });
}

int main() {
    winds(), parts(), figures(), times();
    if (!gFailed) std::puts("moved vertices: as before");
    return gFailed;
}
