#pragma once
// Replaces the sharp edges of a mesh by flat or round strips. Written in Fledge (bevel.fdg). For building models, not for
// the render loop.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct BevelPlace {
    float x, y, z;
};

struct BevelStyle {
    float amount;     // how far the faces move back from an edge; less where triangles are too narrow
    float sharp;      // the cosine of the angle between the faces from which an edge counts
    int32_t segments; // 1: a flat strip
    int32_t convex, concave; // 1: change edges of this kind
    BevelPlace low, high;    // only edges whose middle is in this box
};

struct BevelVertex {
    BevelPlace position, normal;
    float u, v;
};

struct BevelResult {
    std::vector<BevelVertex> vertices;
    std::vector<uint32_t> indices; // empty without a failure: no edge was sharp
    std::string failure;           // empty: it worked
};

// `uv` has two numbers for each place. The mesh has to be wound the same way everywhere, with at most two triangles at
// an edge; places closer than a millionth count as one.
BevelResult bevelMesh(std::span<const BevelPlace> places, std::span<const float> uv, std::span<const uint32_t> indices, const BevelStyle& style);

} // namespace nemi::fledge
