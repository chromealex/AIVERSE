#pragma once
// Joins, cuts and breaks closed bodies made of triangles. Written in Fledge (solids.fdg). For building models, not for
// the render loop.
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct SolidCorner {
    float position[3];
    float normal[3];
    float uv[2];
    int32_t source; // a number of the caller for the rest of the corner; at a cut it is that of one end of the edge
};

enum class SolidOperation : int32_t { Union = 0, Subtract = 1, Intersect = 2 };

struct SolidResult {
    std::vector<SolidCorner> corners; // three a triangle
    std::string failure;              // empty: it worked
};

// The bodies have to be closed and wound the same way; three corners a triangle.
SolidResult combineSolids(std::span<const SolidCorner> first, std::span<const SolidCorner> second, SolidOperation operation);

// The part of the triangles in front of the plane where `axis` (0 to 2) is `at`: the higher side for side 1, the lower
// for -1. Corners nearer than `slack` are put on the plane. The part joins its mirror image without a crease.
std::vector<SolidCorner> cutHalf(std::span<const SolidCorner> corners, int axis, float at, float side, float slack);

struct CellPoint {
    double x, y, z;
};

struct CellSide {
    std::vector<CellPoint> points; // flat and convex, wound either way
    double area = 0;
    int neighbour = -1; // the cell behind it, -1 where the box ends
};

// Breaks a box into cells: each holds what is nearer to its site than to any other. One list of sides for each site.
std::vector<std::vector<CellSide>> breakBox(CellPoint low, CellPoint high, std::span<const CellPoint> sites);

} // namespace nemi::fledge
