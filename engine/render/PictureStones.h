#pragma once
// Stones that a repeating ground picture shows, as places for bodies.
//
// A gravel, soil or regolith map shows stones that are flat when the camera comes close. This file answers two
// questions for any renderer that owns ground: which stones does the picture show (findPictureStones, an import tool,
// from the height map of the material) and where on the ground does the terrain shader draw each of them
// (placePictureStones, runtime). A body standing on its own picture needs no change of the ground shader: the
// placement repeats the lookup of the shader, plain repeat or the stochastic lattice of StochasticTileSampling.h.
//
// Coordinates: u, v in tile units (the picture repeats every 1), v grows downwards like the rows of the image; ground
// x = u * scale, z = v * scale. `size` is the long axis of a stone in tile units.
//
// GPU-TWIN: exempt — the finder is an import step that runs once per picture; the placement is a streaming control
// path (one small patch of ground once when it comes near, then only drawn).
// SIMD: exempt — union-find over sorted pixels and a visit of a few hundred stones, both dominated by branches.
#include "Math3D.h"
#include "StochasticTileSampling.h"
#include "../data/Json.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render {

struct PictureStone {
    float u = 0, v = 0;             // centre, 0..1
    float size = 0;                 // long axis, tile units
    float wide = 1;                 // short axis / long axis, 0..1
    float high = .5f;               // height over the ground / long axis
    float turn = 0;                 // direction of the long axis, radians from +u towards +v
    float3 color{1, 1, 1};          // linear colour the picture has there; white without a colour map
};

struct PictureStoneSearch {
    float minSize = .008f;          // tile units; smaller spots stay picture
    float maxSize = .30f;
    float depth = .05f;             // tile units between heights 0 and 1
    float minHigh = .20f;           // height / short axis: flatter spots are ground, not stones
    float minWide = .45f;           // short axis / long axis: longer spots are edges of cracks and twigs
    float minFill = .80f;           // pixels of a spot / area of its ellipse: ragged spots are ground
};

// Heights are row-major, any range that `depth` scales; colour is optional RGBA8 (sRGB) of the same size. The picture is
// taken as periodic. Large stones first. Empty when the input is unusable.
std::vector<PictureStone> findPictureStones(uint32_t width, uint32_t height, std::span<const float> heights,
                                            std::span<const uint8_t> colorRgba, const PictureStoneSearch& search = {});

// *.stones.json: {"version": 1, "stones": [[u, v, size, wide, high, turn, r, g, b], ...]}.
Json pictureStonesToJson(const std::vector<PictureStone>& stones);
bool pictureStonesFromJson(const Json& json, std::vector<PictureStone>& out, std::string* error = nullptr);

struct PlacedPictureStone {
    double x = 0, z = 0;            // ground, world units
    float turn = 0;                 // long axis on the ground, radians from +x towards +z
    uint32_t stone = 0;             // index into the list
};

// Stones of the picture whose centre lies in [x0, x1) x [z0, z1), so neighbouring patches share none and miss none.
// `scale`: world units per tile. `stochastic`: the layer is drawn through the stochastic lattice with this seed; a
// stone stands only where its copy of the picture is the strongest of the three that the shader blends.
void placePictureStones(std::span<const PictureStone> stones, double scale, bool stochastic, uint32_t seed,
                        double x0, double z0, double x1, double z1, std::vector<PlacedPictureStone>& out);

} // namespace aiverse::render
