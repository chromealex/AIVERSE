#pragma once
// What a ray from the pointer meets first. Infinity: nothing. Written in Fledge (picking.fdg).
#include "engine/spatial/FloatVector.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct Ray { float x, y, z, toX, toY, toZ; };
struct PickBox { float x, y, z, halfX, halfY, halfZ, yaw; }; // turned around the vertical axis
struct PickHit { int32_t number = -1; float distance; };

// Three corners for each triangle, by `order` or as they come: `size` numbers for a corner, its place first. `edge`: how far outside
// of a triangle still counts, `flat`: triangles seen from their side.
float rayTriangles(const Ray& ray, std::span<const float> corners, int size, std::span<const uint32_t> order, float edge, float flat);
float rayBox(const Ray& ray, const PickBox& box); // from inside: where the ray leaves it
PickHit rayBoxes(const Ray& ray, std::span<const PickBox> boxes);

// The radius of a ball around the middle inside of a closed surface, 0 without one; corners as in rayTriangles.
float shellInside(std::span<const float> corners, int size, std::span<const uint32_t> order);
// Does a ball of radius `inner` around the middle hide a ball at `center`? `ahead`: where the eye looks; `flat`: without perspective.
bool shellHides(const render::float3& eye, const render::float3& ahead, bool flat, const render::float3& center, float bound, float inner);

// Three numbers for the place at the start of each item.
template <class Item>
float rayMesh(const Ray& ray, const std::vector<Item>& corners, std::span<const uint32_t> order, float edge, float flat) {
    static_assert(sizeof(Item) % sizeof(float) == 0);
    constexpr size_t size = sizeof(Item) / sizeof(float);
    return rayTriangles(ray, {reinterpret_cast<const float*>(corners.data()), corners.size() * size}, int(size), order, edge, flat);
}

} // namespace nemi::fledge
