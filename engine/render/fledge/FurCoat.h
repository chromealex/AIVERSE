#pragma once
// Fur for models: the short hair as a texture that repeats, and tufts of triangles on a mesh. Written in Fledge (fur_coat.fdg).
#include "engine/render/Model.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct alignas(16) FurTile {
    uint32_t size = 256, columns = 64, rows = 12, seed = 7;
    float density = .8f, comb = .35f, variation = .6f;
    float style = 0; // 0 plain, 1 long, 2 spots, 3 waves
    float occlusion = 0, reserved[3]{};
};
struct FurSample {
    float tone, coverage, slopeX, slopeY;
};
static_assert(sizeof(FurTile) == 48 && sizeof(FurSample) == 16);

// x and y in hairs: columns and rows of the tile.
FurSample furSpot(const FurTile& tile, float x, float y);
FurSample furPixel(const FurTile& tile, uint32_t index);
// The pixels first .. first + count of pictures in RGBA; `normals` may be empty. gain: how much brighter.
void paintFur(const FurTile& tile, float gain, float relief, size_t first, size_t count, std::span<uint8_t> colours, std::span<uint8_t> normals);

struct FurTufts {
    uint32_t count, seed;
    int32_t flow;          // the hair grows by the texture along: 0 v, 1 -v, 2 u, 3 -u
    int32_t split, forked; // 1: three blades for each instead of one spike; 1: bent locks have three tips
    float length, radius, comb, taper, lay, repeat, along, lockWidth, guard, clump, softness, fade;
};

// Turns the UVs of the vertices along the growth and darkens one side. Gives the first and the last V.
render::float2 dressFur(const FurTufts& tufts, std::span<render::ModelVertex> vertices);
// Adds tufts on the triangles that are chosen, evenly over their area; fewer tufts are always the first ones of more. `most*`: room for
// what is new. False if the triangles have no area.
bool growFur(const FurTufts& tufts, render::float2 span, std::span<const uint32_t> chosen, std::vector<render::ModelVertex>& vertices,
             std::vector<uint32_t>& indices, size_t mostVertices, size_t mostIndices);

} // namespace nemi::fledge
