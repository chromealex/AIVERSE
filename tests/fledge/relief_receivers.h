// Receivers of reliefs in two frames for tests: cameras, sheets with their pieces and patches, and what a frame writes down of them.
#pragma once
#include "engine/render/MacroSurfaceRayStrataProof.h"
#include "engine/render/MacroTemporalReceivers.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <vector>

namespace relief {
using namespace nemi;
using namespace nemi::render;
using namespace nemi::render::macro;
namespace tg = nemi::render::texture_graph;

inline uint64_t state = 1;
inline uint32_t below(uint32_t n) {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return uint32_t(state % n);
}
inline bool chance(uint32_t percent) { return below(100) < percent; }
inline float real(double lo, double hi) { return float(lo + (hi - lo) * (below(1u << 24u) / double(1u << 24u))); }
inline float3 point(double most) {
    const float x = real(-most, most), y = real(-most, most), z = real(-most, most);
    return {x, y, z};
}

inline const float kOdd[] = {NAN, INFINITY, -INFINITY, 0, 1e30f, 1};

inline mat4 turned(float3 axis, float angle, float3 at) {
    const float l = length(axis);
    axis = l > .01f ? axis * (1 / l) : float3{0, 0, 1};
    const float c = std::cos(angle), s = std::sin(angle), t = 1 - c;
    mat4 m = mat4::identity();
    m.m[0] = t * axis.x * axis.x + c, m.m[1] = t * axis.x * axis.y + s * axis.z, m.m[2] = t * axis.x * axis.z - s * axis.y;
    m.m[4] = t * axis.x * axis.y - s * axis.z, m.m[5] = t * axis.y * axis.y + c, m.m[6] = t * axis.y * axis.z + s * axis.x;
    m.m[8] = t * axis.x * axis.z + s * axis.y, m.m[9] = t * axis.y * axis.z - s * axis.x, m.m[10] = t * axis.z * axis.z + c;
    m.m[12] = at.x, m.m[13] = at.y, m.m[14] = at.z;
    return m;
}

inline mat4 place(double most) {
    if (chance(20)) return mat4::identity();
    const float3 axis = point(1);
    const float angle = chance(30) ? 0 : real(-3, 3);
    const float3 at = point(most);
    return turned(axis, angle, at);
}

inline mat4 spoiled(mat4 m, uint32_t percent) {
    if (!chance(percent)) return m;
    const uint32_t at = below(16), how = below(3);
    if (how == 0) m.m[at] = kOdd[below(6)];
    else if (how == 1) m.m[at] += real(-.001, .001);
    else m.m[at] *= 1.00004f;
    return m;
}

inline Camera camera(double size) {
    Camera c;
    c.target = point(size * .1);
    c.distance = real(size * .8, size * 2);
    c.pitch = real(-.3, .3), c.yaw = real(-.3, .3);
    c.ortho = chance(35);
    c.fovY = real(.2, 1);
    c.zNear = c.distance * real(.1, .5), c.zFar = c.distance * real(2, 20);
    return c;
}

struct Scene {
    std::shared_ptr<const SurfaceRayProgram> programs[2];
    std::vector<std::shared_ptr<const SurfaceRayPlanarChart>> charts;
    std::vector<std::shared_ptr<const SurfaceRayTrianglePatch>> patches;
};

inline SurfaceRayProgram program(bool small) {
    const std::string bound = small ? "0.0001" : "0.001";
    const std::string text = R"({"version":1,"size":64,"nodes":[{"id":"a","op":"macroGrains","inputs":[]},{"id":"c","op":"macroHeight","inputs":["a"],"properties":{"amplitudeMetres":)" +
                             std::string(small ? "0.00005" : "0.0002") + R"(,"reliefBoundMetres":)" + bound +
                             R"(}},{"id":"n","op":"normal","inputs":["c"],"properties":{"normalMetric":"physical","reliefBoundMetres":)" + bound +
                             R"(}}],"outputs":{"height":"c","normal":"n"}})";
    std::string error;
    auto p = SurfaceRayProgram::compile(tg::compile(Json::parse(text)), &error);
    if (!p) std::printf("no program: %s\n", error.c_str()), std::exit(1);
    return std::move(*p);
}

// A sheet of nu x nv squares with a picture that repeats every `tile` metres; `bend` turns each column against the one before.
inline Model sheet(uint32_t nu, uint32_t nv, float tile, float across, float along, float bend) {
    Model m;
    MeshDef mesh;
    float x = -.5f * float(nu) * across * tile, z = 0;
    const mat4 pose = chance(50) ? mat4::identity() : place(.01);
    std::vector<float> xs{x}, zs{z};
    for (uint32_t i = 0; i < nu; ++i) {
        const float a = bend * float(i);
        x += across * tile * std::cos(a), z += across * tile * std::sin(a);
        xs.push_back(x), zs.push_back(z);
    }
    for (uint32_t j = 0; j <= nv; ++j)
        for (uint32_t i = 0; i <= nu; ++i) {
            ModelVertex v{};
            const float a = bend * (float(i) - .5f);
            v.pos = pose.transformPoint({xs[i], (float(j) - .5f * float(nv)) * along * tile, zs[i]});
            v.nrm = normalize(pose.transformDir({-std::sin(a), 0, std::cos(a)}));
            v.uv = {float(i) * across, float(j) * along};
            m.vertices.push_back(v);
        }
    for (uint32_t j = 0; j < nv; ++j)
        for (uint32_t i = 0; i < nu; ++i) {
            const uint32_t a = j * (nu + 1) + i, b = a + 1, c = b + nu + 1, d = a + nu + 1;
            for (const uint32_t k : {a, b, c, a, c, d}) m.indices.push_back(k);
        }
    Primitive p;
    p.vertexCount = uint32_t(m.vertices.size()), p.indexCount = uint32_t(m.indices.size()), p.material = 0;
    mesh.primitives.push_back(p);
    m.meshes.push_back(std::move(mesh));
    return m;
}

inline Scene scene() {
    Scene s;
    s.programs[0] = std::make_shared<const SurfaceRayProgram>(program(true));
    s.programs[1] = std::make_shared<const SurfaceRayProgram>(program(false));
    while (s.charts.size() < 6) {
        SurfaceRayPlanarChart c;
        const float across = real(.4, 1), along = real(.4, 1);
        if (certifySurfaceRayPlanarChart(sheet(1, 1, .01f, across, along, 0), 0, 0, c)) s.charts.push_back(std::make_shared<const SurfaceRayPlanarChart>(c));
    }
    while (s.patches.size() < 12) {
        SurfaceRayTrianglePatch p;
        const uint32_t nu = s.patches.size() < 6 ? 1 : 1 + below(5);
        const uint32_t nv = 1 + below(s.patches.size() < 6 ? 2 : 6);
        const float across = real(.3, 1), along = real(.3, 1), bend = real(-.03, .03);
        if (certifySurfaceRayTrianglePatch(sheet(nu, nv, .01f, across, along, bend), 0, 0, p, 128)) s.patches.push_back(std::make_shared<const SurfaceRayTrianglePatch>(p));
    }
    return s;
}

struct Shot {
    Camera camera;
    mat4 projection{};
    float2 jitter{};
    bool jittered = false, zero = true;
    uint32_t width = 96, height = 96;
};

inline Shot shot(const Shot* before) {
    Shot s;
    if (before) {
        s = *before;
        const float3 step = point(chance(30) ? 0 : chance(70) ? 1e-6 : 1e-4);
        s.camera.target = s.camera.target + step;
        if (chance(10)) s.camera.yaw += real(-.001, .001);
    } else {
        s.camera = camera(.012);
        s.width = 64 + below(64), s.height = 64 + below(64);
        s.jittered = chance(40), s.zero = chance(60);
    }
    s.projection = s.camera.proj(float(s.width) / float(s.height), s.zero) * s.camera.view();
    if (s.jittered) {
        const float x = real(-.45, .45), y = real(-.45, .45);
        s.jitter = {x / float(s.width), y / float(s.height)};
        s.projection = mat4::translate({2 * s.jitter.x, 2 * s.jitter.y, 0}) * s.projection;
    }
    return s;
}

inline float3 eyeOf(const Camera& c) { return c.ortho ? normalize(c.eye() - c.target) : c.eye(); }

inline TemporalReceiverSource receiver(const Scene& sc, const Shot& s, uint32_t entity) {
    TemporalReceiverSource r;
    const uint32_t kind = below(10);
    r.owner = entity;
    r.revision = 5, r.world = chance(50) ? mat4::identity() : place(.002);
    r.key.entity = 70 + entity, r.key.modelNamespace = 1, r.key.node = entity % 3;
    if (kind < 2) { // not a relief
        r.key.indexCount = 6, r.mode = uint8_t(below(4));
        return r;
    }
    auto& p = r.graphHistory;
    r.mode = 3, r.historyEligible = false, r.graphCurrentOnly = true;
    p.generation = p.planarProgram = sc.programs[chance(85) ? 0 : 1];
    if (kind < 6) {
        p.planarChart = sc.charts[below(uint32_t(sc.charts.size()))];
        r.key.indexCount = p.planarChart->indexCount;
    } else {
        p.trianglePatch = sc.patches[below(uint32_t(sc.patches.size()))];
        r.key.indexCount = p.trianglePatch->indexCount;
        if (kind == 9) p.strataPairedOnly = r.key.strataCluster = true, r.key.modelNamespace = uint64_t(reinterpret_cast<uintptr_t>(p.trianglePatch.get()));
    }
    p.projection = s.projection, p.ray = eyeOf(s.camera), p.featureMetres = p.planarProgram->minFeature();
    p.vertex.id = 1, p.index.id = 2, p.geometryRevision = 3, p.materialRevision = 4, p.indexCount = r.key.indexCount;
    p.width = s.width, p.height = s.height, p.orthographic = s.camera.ortho, p.zeroToOne = s.zero;
    p.nativeJitterGrid = s.jittered, p.jitterUv = s.jitter;
    return r;
}

inline void spoil(TemporalReceiverSource& r, const Scene& sc) {
    auto& p = r.graphHistory;
    switch (below(28)) {
        case 0: r.owner = below(3) * 70000; break;
        case 1: r.key.entity = 0; break;
        case 2: r.key.frameLocal = true; break;
        case 3: r.key.strataCluster = !r.key.strataCluster; break;
        case 4: r.mode = uint8_t(below(6)); break;
        case 5: r.historyEligible = !r.historyEligible; break;
        case 6: r.graphCurrentOnly = !r.graphCurrentOnly; break;
        case 7: r.revision++; break;
        case 8: r.world = spoiled(r.world, 100); break;
        case 9: p.generation = std::make_shared<const int>(1); break;
        case 10: p.planarChart = std::make_shared<const SurfaceRayPlanarChart>(*sc.charts[0]); break;
        case 11: p.trianglePatch = std::make_shared<const SurfaceRayTrianglePatch>(*sc.patches[0]); break;
        case 12: p.planarProgram.reset(); break;
        case 13: p.projection = spoiled(p.projection, 100); break;
        case 14: p.ray = p.ray * 1.0001f; break;
        case 15: p.ray.x = kOdd[below(6)]; break;
        case 16: p.featureMetres = below(2) ? p.featureMetres * 2 : -1; break;
        case 17: p.vertex.id = below(3); break;
        case 18: p.index.id = below(5); break;
        case 19: p.geometryRevision++; break;
        case 20: p.firstIndex += 3; break;
        case 21: p.indexCount += below(4); break;
        case 22: p.baseVertex = int(below(3)) - 1; break;
        case 23: p.width = below(3) * 20000; break;
        case 24: p.orthographic = !p.orthographic; break;
        case 25: p.nativeJitterGrid = !p.nativeJitterGrid; break;
        case 26: p.jitterUv.x += .001f; break;
        case 27: p.strataPairedOnly = !p.strataPairedOnly; break;
    }
}

} // namespace relief
