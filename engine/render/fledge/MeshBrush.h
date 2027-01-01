#pragma once
// Shapes the points of a mesh by hand and all at once: brushes, smoothing, noise along the normals. Written in Fledge (mesh_brush.fdg).
// For building models, not for the render loop.
#include "engine/render/Math3D.h"
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

struct BrushPoint {
    render::float3 position{}, normal{0, 1, 0};
    float pressure = 1;
};

// One touch of a brush. clip: 2 bits for each axis: 1 only where it is not negative, 2 only where it is.
struct BrushTouch {
    render::float3 center{}, normal{0, 1, 0};
    float radius = .1f, strength = .5f, sign = 1;
    uint32_t brush = 0, clip = 0;
};

struct BrushStroke {
    uint32_t brush; // 0 raise, 1 smooth, 2 flatten, 3 protect, 4 protect the others, 5 protect nothing
    float sign, radius, strength, spacing;
    uint32_t symmetry; // a bit for each axis
};

// The points next to point i are neighbors[offsets[i] .. offsets[i + 1]).
struct MeshLinks {
    std::span<const uint32_t> offsets, neighbors;
};

// In the order in which they are made: each with its images in the mirrors after it.
std::vector<BrushTouch> brushTouches(const BrushStroke& stroke, std::span<const BrushPoint> points);
// A point is {place, how much it is protected}.
void applyBrush(std::span<render::float4> state, MeshLinks links, std::span<const BrushTouch> touches);

// Every point goes a part of the way to the middle of those next to it. `kept`, if not empty: not 0 for those that stay.
void smoothPoints(std::span<const render::float3> from, MeshLinks links, std::span<const uint8_t> kept, float factor, std::span<render::float3> to);
// Two steps each time, one there and one back, so that the mesh does not shrink.
void smoothPoints(std::span<render::float3> points, MeshLinks links, std::span<const uint8_t> kept, int times, float there, float back);

struct Bumps {
    int32_t noise; // 0: `amplitude` everywhere
    float amplitude, frequency;
    int32_t seed, octaves;
};

// Nothing for points that are too far away for the noise.
std::optional<float> bumpAt(const Bumps& bumps, render::float3 point);
bool raisePoints(std::span<const render::float3> from, std::span<const render::float3> normals, const Bumps& bumps, std::span<render::float3> to);

// One over the radius of the surface at each point, more than 0 where it stands out.
void surfaceBends(std::span<const render::float3> points, std::span<const render::float3> normals, MeshLinks links, std::span<float> bends);

} // namespace nemi::fledge
