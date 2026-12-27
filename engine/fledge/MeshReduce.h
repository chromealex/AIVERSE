#pragma once
// Triangle meshes for levels of detail: fewer triangles over the same vertices, and an order of triangles that a GPU
// draws faster. Written in Fledge (nemi_fdg.fdg, triangle_order.fdg, Fledge's package decimate); the results are those of
// meshoptimizer 1.3 to the bit, on every platform. For import and preparation, not for the render loop.
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct MeshReduceInput {
    std::span<const uint32_t> indices; // three a triangle, all less than vertexCount
    const float* positions = nullptr;  // x, y, z of the first vertex
    size_t vertexCount = 0;
    size_t positionStride = 12;        // bytes from one vertex to the next
    // More values of the vertices, such as normals and colours, and how much a change of each counts.
    const float* attributes = nullptr;
    size_t attributeStride = 0;        // bytes from one vertex to the next
    std::span<const float> weights;    // one for each value of a vertex, empty: no attributes
};

struct MeshReduceOptions {
    size_t targetIndexCount = 0;
    float maxError = 0;         // a part of the largest side of the box around all vertices, or a distance
    bool lockBorder = false;    // the open border stays as it is
    bool absoluteError = false; // maxError and the error of the result are distances
};

struct MeshReduceResult {
    std::vector<uint32_t> indices; // empty after a failure
    float error = 0;
    std::string failure;           // empty: it worked
};

MeshReduceResult reduceMesh(const MeshReduceInput& input, const MeshReduceOptions& options);

// The same triangles in an order that uses the vertex cache well; as they were if an index is wrong.
std::vector<uint32_t> orderTriangles(std::span<const uint32_t> indices, size_t vertexCount);

} // namespace nemi::fledge
