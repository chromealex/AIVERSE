#pragma once
// Volumes of distances to a closed mesh, negative inside, and trees over boxes for GPU kernels. The code is Fledge: mesh_field.fdg.
#include "engine/render/Math3D.h"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

inline constexpr uint32_t kMeshFieldMostSize = 128;

struct MeshField {
    render::float3 origin{};
    float spacing = 1;
    uint32_t dimension = 0;       // points along each side, at least 4
    std::vector<float> samples;   // x first
};

// Only for a mesh that is closed and whose triangles all face the same way; corners at the same place count as one. On failure
// `out` stays as it was. `most` bounds the work, `work` tells how much it was.
bool bakeMeshField(std::span<const render::float3> points, std::span<const uint32_t> corners, uint32_t dimension,
                   const render::mat4& transform, MeshField& out, std::string& error, uint64_t* work = nullptr,
                   uint64_t most = UINT64_MAX);

// Distances up to this are 0.
double meshFieldNear(float spacing);

// What the kernels read: a node of a tree over boxes. A leaf has no left.
struct BoxNode {
    std::array<float, 4> low{}, high{};
    uint32_t first = 0, count = 0, left = ~0u, right = ~0u;
};

struct MeshFieldRows {
    std::vector<BoxNode> nodes;
    std::vector<uint32_t> order;
    std::vector<float> triangles;   // 40 numbers for each
};

// The rows of the kernel mesh_distance. `out` gets the place of the volume, without samples.
bool meshFieldRows(std::span<const render::float3> points, std::span<const uint32_t> corners, uint32_t dimension,
                   const render::mat4& transform, MeshField& out, MeshFieldRows& rows, std::string& error);

// A tree over boxes, four to a leaf; `order` gets which box is where.
std::vector<BoxNode> boxNodes(std::span<const render::float3> low, std::span<const render::float3> high, std::vector<uint32_t>& order);

} // namespace nemi::fledge
