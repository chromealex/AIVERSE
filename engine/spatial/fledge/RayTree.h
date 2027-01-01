#pragma once
// Triangles for rays: a tree of boxes, built once, then for any number of threads. The code is Fledge: ray_tree.fdg.
#include "engine/spatial/FloatVector.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct RayTri {
    render::float3 v0, e1, e2;   // a corner and the ways from it to the others
    int32_t id = 0;
};

// With count 0 the children are `first` and `first` + 1, else these are triangles.
struct RayNode {
    render::float3 low, high;
    int32_t first = 0, count = 0;
};

struct RayHit {
    float t = 0, u = 0, v = 0;
    int32_t id = -1;   // -1: nothing
    bool back = false;
};

// Puts `tris` in the order of the leaves.
std::vector<RayNode> rayNodes(std::span<RayTri> tris);

class RayTree {
public:
    void build(std::vector<RayTri> tris);
    // The first triangle between two distances along a way.
    RayHit first(render::float3 from, render::float3 way, float most, float least = 0) const;
    bool any(render::float3 from, render::float3 way, float most, float least = 0) const;
    size_t triangles() const { return tris_.size(); }

private:
    std::vector<RayNode> nodes_;
    std::vector<RayTri> tris_;
};

} // namespace nemi::fledge
