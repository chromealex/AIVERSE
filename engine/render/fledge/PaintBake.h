#pragma once
// Textures for a simple mesh from a detailed one, and paint that has worn off by what they show. Written in Fledge (paint_bake.fdg).
#include "engine/bake/fledge/MeshField.h"
#include "engine/render/Model.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// A triangle of the detailed surface in the order of the tree: v0, edges, vertex normals, unit face normal, how much the surface
// bends at each corner (1/m) in curv.xyz.
struct alignas(16) BakeTri {
    std::array<float, 4> v0{}, e1{}, e2{}, n0{}, n1{}, n2{}, fn{}, curv{};
};
// A texel of the simple mesh: place, unit normal, tangent (w: handedness); key[0] = y * width + x.
struct alignas(16) BakeTexel {
    std::array<float, 4> pos{}, nrm{}, tan{};
    std::array<uint32_t, 4> key{};
};
// normal: of the detailed surface by the axes of the texture, w = 1 if there is one; surface: x how open it is (0 to 1), y how much it
// bends (1/m), z how far it is above the simple mesh; position: the place on it.
struct alignas(16) BakeSample {
    std::array<float, 4> normal{}, surface{}, position{};
};
static_assert(sizeof(BakeTri) == 128 && sizeof(BakeTexel) == 64 && sizeof(BakeSample) == 48);

struct BakeTraceSettings {
    float distance = .05f;  // how far out and in to look for the detailed surface (m)
    float aoDistance = .3f; // how far to look for what shades it (m)
    float eps = 1e-5f;      // a small step off the surface before that (m)
};
inline constexpr uint32_t kBakeRotations = 64;

struct BakeRayBox {
    float low[3], high[3];
    int32_t first, count;
};
struct BakeRayFace {
    float corner[3], edge1[3], edge2[3];
    int32_t id;
};

struct BakeSource {
    std::vector<BoxNode> nodes; // for the kernel
    std::vector<BakeTri> tris;
    std::vector<std::array<float, 4>> directions; // over a half sphere around z
    std::vector<std::array<float, 4>> rotations;  // kBakeRotations times (cos, sin)
    std::vector<BakeRayBox> boxes;                // the same triangles as a tree for the processor
    std::vector<BakeRayFace> faces;
};

BakeSource bakeSource(std::span<const render::float3> points, std::span<const render::float3> normals, std::span<const float> bends,
                      std::span<const uint32_t> indices, uint32_t rays);
void bakeLook(const BakeSource& source, const BakeTraceSettings& reach, std::span<const BakeTexel> texels, std::span<BakeSample> out);
// The bits of a number in the other order, as a share of 1.
float evenShare(uint32_t i);

struct WearLayer {
    render::float3 color{};
    float amount = 0, roughness = .5f, metallic = 0;
    float width = .5f; // of an edge: how much of what stands out is worn (0..1]
};
struct WearSettings {
    render::float3 baseColor{.8f, .8f, .8f}; // linear
    float roughness = .7f, metallic = 0;
    float curvatureRadius = .05f; // what bends as much as a ball of this size counts fully (m)
    float noiseFrequency = 8, chipFrequency = 24;
    int seed = 0;
    WearLayer edge, dirt, chips;
};
// color: linear rgb and roughness; extra: metallic, then how much is edge, dirt, chip.
struct alignas(16) WearTexel {
    std::array<float, 4> color{}, extra{};
};
static_assert(sizeof(WearTexel) == 32);

void bakeWear(std::span<const BakeSample> samples, const WearSettings& wear, std::span<WearTexel> out);

// Puts places and normals of vertices where the matrix says.
void placeVertices(const render::mat4& matrix, std::span<render::ModelVertex> vertices);

struct BakeCover {
    std::vector<BakeTexel> texels;
    std::vector<uint32_t> slot; // of each texel of the picture its place in the list; all bits: not covered
    uint32_t outside = 0;       // triangles beside the picture
};
// The middles of the texels of a square picture that triangles cover by their UVs; the first triangle keeps a texel.
BakeCover coverTexels(std::span<const render::ModelVertex> vertices, std::span<const uint32_t> indices, const render::mat4& matrix, int size);

struct BakePicture {
    enum Kind : int32_t {
        Normals,
        Surface, // red open, green roughness, blue metallic
        Colours, // sRGB
        Masks,   // red how much it stands out (half: flat), green how hollow, blue edge wear, alpha dirt
    };
    Kind kind;
    int32_t size;
    int32_t rings;  // how far to go on beside what is covered
    int32_t shaded; // 1: how open it is goes into Surface
    render::float4 base;
    float roughness, metallic;
    float radius; // as WearSettings::curvatureRadius, for Masks
};
// RGBA. `worn` is empty for paint that is as new.
std::vector<uint8_t> bakePicture(const BakePicture& picture, std::span<const BakeSample> samples, std::span<const WearTexel> worn,
                                 std::span<const uint32_t> slot);

} // namespace nemi::fledge
