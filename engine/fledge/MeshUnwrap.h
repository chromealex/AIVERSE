#pragma once
// Lays the surface of meshes flat without overlap, for light maps and baked textures. Written in Fledge (its package
// unwrap, nemi_fdg.fdg); it follows xatlas, but the result does not depend on the platform. For import and
// baking, not for the render loop.
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct UnwrapInput {
    std::span<const uint32_t> indices; // three a triangle, all less than vertexCount
    const float* positions = nullptr;  // x, y, z of the first vertex
    const float* normals = nullptr;    // or null; charts keep to the edges where they differ
    size_t vertexCount = 0;
    size_t stride = 12;                // bytes from one vertex to the next, of positions and normals
};

struct UnwrapOptions {
    float texelsPerUnit = 0; // 0: as many as fit in `resolution`
    int resolution = 0;      // the side of the sheet in texels; 0: as large as needed
    int padding = 0;         // free texels around each chart
    int iterations = 1;      // how often the charts are grown anew from better places
};

struct UnwrapVertex {
    uint32_t source; // the vertex of the input; where the surface was cut, one becomes several
    int32_t chart;   // -1: only of triangles without an area, which get no place
    int32_t sheet;   // -1: as well
    float x, y;      // in texels
};

struct UnwrapPart {
    std::vector<UnwrapVertex> vertices;
    std::vector<uint32_t> indices; // the same triangles in the same order
};

struct UnwrapResult {
    int width = 0, height = 0;     // of a sheet, in texels
    std::vector<UnwrapPart> parts; // one for each input, all on the same sheets; empty after a failure
    std::string failure;           // empty: it worked
};

UnwrapResult unwrapMeshes(std::span<const UnwrapInput> meshes, const UnwrapOptions& options);

} // namespace nemi::fledge
