#pragma once
// Changes to the triangles of a mesh: joins vertices, finds what is next to what, gives a surface thickness, pulls faces
// out. Written in Fledge (mesh_edit.fdg). For building models, not for the render loop.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct EditPlace {
    float x, y, z;
};

struct WeldResult {
    std::vector<uint32_t> kept;    // the vertices that stay
    std::vector<uint32_t> indices; // into `kept`; triangles without an area are gone
};

// Joins the vertices in one cell of a grid with this step.
WeldResult weldMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float step);
// The same for fewer triangles: the cells begin at whole numbers of steps.
WeldResult coarsenMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, float step);

// Vertices nearer than about a hundredth of a millimetre are one point.
struct MeshNet {
    std::vector<uint32_t> first;     // the first vertex of each point
    std::vector<uint32_t> point;     // of each vertex
    std::vector<uint32_t> offsets;   // the neighbours of point p are neighbors[offsets[p] .. offsets[p + 1])
    std::vector<uint32_t> neighbors; // in rising order
    std::vector<uint8_t> border;     // 1: the point is on an edge of one triangle only
    std::vector<EditPlace> normals;  // of length 1, weighted by area; +Y without one
};

MeshNet connectMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices);

// Which triangles to take: those that face along `axis`, those with their middle in the box, or both.
struct FaceChoice {
    EditPlace axis;
    float cosine;           // of the widest angle to `axis`
    int32_t facing, inside; // 1: use this rule
    EditPlace low, high;
};

// 1 for each triangle to take.
std::vector<uint32_t> chooseFaces(std::span<const EditPlace> places, std::span<const uint32_t> indices, const FaceChoice& choice);

struct EditedVertex {
    EditPlace position, normal;
    int32_t source; // the vertex that gives everything else; -1: none
};

struct EditedMesh {
    std::vector<EditedVertex> vertices;
    std::vector<uint32_t> indices;
    std::string failure; // empty: it worked
};

// Adds a second surface `thickness` below the first, turned over, and closes the gap along open edges.
EditedMesh solidifyMesh(std::span<const EditPlace> places, std::span<const EditPlace> normals, std::span<const uint32_t> indices, float thickness);

struct FacePull {
    EditPlace along; // used if `fixed` is 1, else every region moves along its own normal
    float distance, scale;
    int32_t fixed;
};

// Moves each connected region of the chosen triangles and joins its border to where it was by walls.
EditedMesh extrudeFaces(std::span<const EditPlace> places, std::span<const EditPlace> normals, std::span<const uint32_t> indices,
                        std::span<const uint32_t> chosen, const FacePull& pull);

// Smooth subdivision (Loop): cuts every triangle into four, `levels` times, and moves the points towards a smooth
// surface. The result has no normals yet.
EditedMesh subdivideMesh(std::span<const EditPlace> places, std::span<const uint32_t> indices, int levels);

} // namespace nemi::fledge
