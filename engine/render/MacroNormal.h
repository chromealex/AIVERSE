#pragma once
// MACRO normal-first CPU import/bake reference. Never run this solver per frame.
#include "Math3D.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render::macro {

constexpr uint32_t maxNormalTileSide = 512;
// Explicit, already uploaded height fields need no normal integration workspace.
constexpr uint32_t maxExplicitReliefTextureSide = 2048;
struct NormalTileInput {
    uint32_t width = 0, height = 0;
    std::span<const uint8_t> normalRgba; // linear UNORM8 tangent-space XYZ or XY
    std::span<const uint8_t> heightRgba; // optional linear R, same dimensions
    bool normalXY = false;              // BC5-style positive-Z reconstruction
    float normalScale = 1.f;            // existing material XY scale
    float tileMetresU = 1.f, tileMetresV = 1.f;
    float maxDisplacementMetres = .002f;
    uint32_t maxIterations = 256;
    double relativeTolerance = 1e-6;
};

struct NormalHeightTile {
    uint32_t width = 0, height = 0;
    std::vector<float> heights;          // signed metres, row-major
    std::vector<float3> normals;        // unit tangent-space normals (+Z)
    uint32_t iterations = 0;
    double relativeResidual = 0;
    float appliedHeightScale = 1.f;
    bool explicitHeight = false;
};

// Periodic least-squares integration of slopes -nx/nz and -ny/nz.
// Zero-mean solution; mean tilt cannot be recovered as periodic height.
// If supplied, explicit height R maps [0,1] to [-max,+max] metres instead.
// Returns false on invalid input or nonconvergence, preserving out.
bool buildNormalHeightTile(const NormalTileInput& in, NormalHeightTile& out,
                           std::string* error = nullptr);

struct ReliefSample {
    float heightMetres = 0;
    float3 tangentNormal{0,0,1};
};
// Periodic bilinear sample in post-transform material UV; no allocations.
bool sampleNormalHeight(const NormalHeightTile& tile, float2 uv, ReliefSample& out);

} // namespace aiverse::render::macro
