// Where the vertices of a drawn part are, as the shader makes them: engine/fledge/moved_vertices.fdg.
#pragma once
#include "engine/render/Model.h"
#include <span>

namespace nemi::render {
enum class VertexMoving { Still, Canopy, Spatial, Field, Parts, Posed };
enum class CheckedVertices { Parts, Card, White };

// What moves the vertices of a part besides its matrix. Only borrowed.
struct VertexMovers {
    float4 wind{};
    std::span<const uint8_t> rig, masks;     // pictures of WindRig.h
    std::span<const mat4> joints;
    std::span<const float> moves, shares;    // of the faces
    std::span<const int> faces;
    uint32_t first = 0, count = 0;           // vertices that `moves` is for
    float most = 50000000.f;                 // metres, no place is farther
};

// The places of the vertices that `sides` names. False if one of them is not there or not a place.
bool movedVertices(VertexMoving kind, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, const mat4& m, const VertexMovers& movers, std::span<float3> out);
// Makes the box lo..hi so large that it holds all vertices that `sides` names. False if one of them is not one of the part or not as wind needs it.
bool checkedVertexBox(CheckedVertices kind, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, const Primitive& part, float limit, const VertexMovers& movers,
                      float3& lo, float3& hi);
} // namespace nemi::render
