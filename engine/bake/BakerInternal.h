// What the light baker (Baker.cpp), its GPU path (GpuBaker.h) and tests share. The structs are rows for
// engine/fledge/light_bake.fdg, which has the same ones.
#pragma once
#include <cstdint>
#include <vector>
#include "BakeScene.h"
#include "engine/spatial/fledge/RayTree.h"

namespace nemi::bake::detail {

inline uint64_t mixKey(uint64_t a, uint64_t b) {
    uint64_t h = a ^ (b + 0x9e3779b97f4a7c15ull + (a << 6) + (a >> 2));
    h ^= h >> 33; h *= 0xff51afd7ed558ccdull; h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ull; h ^= h >> 33;
    return h;
}

// A triangle in the world.
struct Tri {
    float3 v0, e1, e2;
    float3 n0, n1, n2;
    float3 face;
    float2 t0, t1, t2;
    uint32_t colors[3];
    int32_t material, instance;
};

struct Matter {
    static constexpr int32_t VertexColors = 1, TwoSides = 2, Picture = 4, Holes = 8;
    float3 albedo, emissive;
    float cutoff;
    int32_t texels = 0, width = 0, height = 0, flags = 0;   // texels: place in SceneRT::texels
};

struct Lamp {
    float3 pos, color, dir;
    float radius, outer, inner;
    int32_t bakedOnly;
};

struct Work {
    static constexpr int32_t Sun = 1, Ways = 2, SunInPicture = 4;
    float3 sun, sunColor, sky, ground;
    float sunCos = 1, skyStrength = 1;
    float eps = 1e-3f;   // rays start so far off a surface
    float texelWorld = 1, strength = 1, aoDistance = 0, aoStrength = 0;
    int32_t samples = 1, bounces = 0, sunRays = 1, flags = 0;
    uint32_t seed = 0;
};

struct SceneRT {
    const BakeScene* scene = nullptr;
    std::vector<Tri> tris;
    std::vector<fledge::RayTri> corners;   // of tris, in the order of the leaves
    std::vector<fledge::RayNode> nodes;
    std::vector<Matter> matters;
    std::vector<uint32_t> texels;          // RGBA8 of all pictures
    std::vector<Lamp> lamps;
    Work work;
    float3 low, high;

    float3 albedoAt(size_t tri, float u, float v) const;
    bool hidden(float3 from, float3 way, float most) const;
};

bool buildSceneRT(const BakeScene& scene, const BakeSettings& settings, SceneRT& rt, std::string& error);

// The surface behind a texel of a page.
struct BakeTexel {
    float3 pos, nrm, fn;
    int32_t region = -1;
};

struct BakeLit {
    float3 indirect, direct, way;
    float sun = 1;
    int32_t valid = 0;
};
// bake::BakeIntegrator (BakeScene.h) fills these in place of the CPU.
struct BakePageResult { std::vector<BakeLit> lit; };

} // namespace nemi::bake::detail
