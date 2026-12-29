#pragma once
// Volumes made of fields: what each field is, and the numbers they give, above 0 inside. Written in Fledge (volume_field.fdg).
#include "engine/render/Math3D.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

enum class SdfKind : uint8_t {
    // Legacy (document version 1 volume fields).
    Sphere, Box, Cylinder, Density, Noise, Union, Subtract, Intersect,
    // Exact primitives.
    RoundedBox, Capsule, Torus, Cone, Ellipsoid, Plane, MeshDistance,
    // Smooth booleans (radius k) and unary operations.
    SmoothUnion, SmoothSubtract, SmoothIntersect, Shell, Offset,
};

inline constexpr size_t kSdfMaxFields = 48;

struct SdfOp {
    SdfKind kind{};
    render::float3 center{}, size{1, 1, 1};
    float radius = .5f, radius2 = .1f, frequency = 1, amplitude = 1, threshold = .5f, k = 0;
    int left = -1, right = -1, dimension = 0, seed = 0;
    // Frame of a primitive: mirror p about the volume origin planes, q = rotation^T (p - center), then repeat, twist, bend.
    bool rotated = false;
    std::array<float, 9> rotation{1, 0, 0, 0, 1, 0, 0, 0, 1};   // row-major R, local -> world
    uint8_t mirror = 0;                                         // bit 0 x, 1 y, 2 z: p = |p| before the frame
    render::float3 repeatSpacing{0, 0, 0};                      // 0 on an axis: no repetition
    std::array<int, 3> repeatCount{1, 1, 1};
    float twist = 0, bend = 0;                                  // radians per metre (around local Y / Z)
    std::vector<uint8_t> texels;                                // Density
    // MeshDistance: baked signed distances (negative inside), x fastest.
    render::float3 gridOrigin{};
    float gridSpacing = 1;
    std::vector<float> grid;
};

struct SdfProgram {
    std::vector<SdfOp> ops;
    // True when every operation is 1-Lipschitz (|value(p)-value(q)| <= |p-q|), plus noiseMargin for bounded noise:
    // a brick whose centre value exceeds its half diagonal (+ margin) has no surface and is skipped.
    bool lipschitz = true;
    float noiseMargin = 0;
};

// The number of the last field at a place. Throws if a noise is asked too far away.
float evaluateSdf(const SdfProgram& program, render::float3 p);
// The numbers first .. first + count of nx * ny * nz places, x first, place (x, y, z) at origin + (x, y, z) * step. closeBoundary: at the border
// nothing is inside.
std::vector<float> sampleSdfLattice(const SdfProgram& program, render::float3 origin, render::float3 step, std::array<uint32_t, 3> dims, uint32_t first,
                                    uint32_t count, bool closeBoundary = false);
// Between the numbers of a cube of side * side * side places.
float cubeValue(std::span<const float> values, int side, float x, float y, float z);

} // namespace nemi::fledge
