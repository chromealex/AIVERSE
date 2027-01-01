#pragma once
// Boxes, tubes and leaves as triangles, for lists of elements that a model is made of. Written in Fledge (element_mesh.fdg).
#include "engine/render/Math3D.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct ElementPoint {
    render::float3 p, n;
    render::float2 uv;
};
enum class ElementKind : int32_t { Box, Tube, Leaves };

// 24 points for each box (13 numbers) and cluster of leaves (8), 2 * (sides + 1) for each tube (8).
std::vector<ElementPoint> elementPoints(ElementKind kind, std::span<const float> elements, uint32_t sides = 0);
// Adds the triangles between the points of `count` elements; the first point has the number `base`.
void addElementCorners(std::vector<uint32_t>& out, ElementKind kind, size_t count, uint32_t sides, uint32_t base);

} // namespace nemi::fledge
