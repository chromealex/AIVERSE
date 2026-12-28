#pragma once
// Plain shapes, changes to every vertex of a mesh, and the shape that fits tight around points. Written in Fledge
// (shapes.fdg). For building models, not for the render loop.
#include "Curves.h"

namespace nemi::fledge {

// Around the origin. Every side has `steps` times `steps` squares; `bevel` rounds the edges.
SurfaceMesh makeBox(EditPlace size, float bevel, int steps);
SurfaceMesh makeBall(float radius, int rings, int segments);
// A cylinder along y, or a cone if a radius is 0.
SurfaceMesh makeDrum(float bottom, float top, float height, int segments);

// Cuts every triangle into four, `levels` times. The result has flat shading.
SurfaceMesh divideMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, int levels);

// Takes the edges off a closed convex mesh, `amount` deep. The result has flat shading and no texture places.
SurfaceMesh chamferMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float amount);

// As render::ModelVertex, so that meshes are changed in place.
struct FullVertex {
    EditPlace position, normal;
    float u, v;
    float tangent[4]; // the last one is the hand
    uint32_t color, joints, weights;
};

// Scales, then turns around x, y and z by these angles, then moves.
void moveMesh(std::span<FullVertex> vertices, EditPlace by, EditPlace angles, EditPlace scale);

struct MeshCopies {
    EditPlace step; // from each copy to the next
    int32_t mirror; // 0: no, else one copy turned over along x, y or z: 1, 2 or 3
};

// The first `vertexCount` vertices and `indexCount` indices are the mesh; the copies fill the rest of the lists.
void repeatMesh(std::span<FullVertex> vertices, std::span<uint32_t> indices, size_t vertexCount, size_t indexCount, const MeshCopies& copies);

// Normals of length 1, weighted by area; +Y without one.
void shadeMesh(std::span<FullVertex> vertices, std::span<const uint32_t> indices);

// Gives every triangle a square of its own on the texture. `out` has a vertex for every index.
void atlasMesh(std::span<const FullVertex> vertices, std::span<const uint32_t> indices, float gap, std::span<FullVertex> out);

enum class Projection : int32_t {
    Box,   // from the side that the normal shows
    Plane, // from above
    Round, // around y
};

void projectMesh(std::span<FullVertex> vertices, Projection way, float scale);

struct FitShape {
    enum Kind : int32_t { Box, Ball, Capsule } kind; // a capsule stands along its own y
    EditPlace at, size;                              // size: of a box
    float x, y, z, w;                                // its direction, a quaternion
    float radius, half, volume;                      // half: of the way between the ends of a capsule
};

// The smallest one of a box along `axes`, a ball and a capsule that holds all points.
FitShape fitShape(std::span<const EditPlace> points, std::span<const EditPlace, 3> axes);

// What a closed surface holds. Three points make a triangle.
double volumeOf(std::span<const EditPlace> points);

} // namespace nemi::fledge
