#pragma once
// The sphere of nearly equal cells and the steps between the cells of any sphere. Written in Fledge (geodesic.fdg).
// engine/spatial/SphereTopology.h is what the engine uses.
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

using SpherePoint = std::array<int32_t, 3>; // 16 bits after the point

struct Geodesic {
    std::vector<SpherePoint> centres;
    std::vector<uint32_t> first, next; // the neighbours of cell c are next[first[c]] .. next[first[c + 1]], rising
    std::vector<int64_t> areas;        // in steradians, 32 bits after the point
    std::array<SpherePoint, 20> faceCentres;
    std::array<uint32_t, 20> faceStarts;
};

// The points of an icosahedron with its edges cut into `parts`, which is 1 to 2048.
Geodesic geodesicSphere(int parts);

// For each entry of `next` the straight way from its cell to that neighbour, rounded down.
std::vector<uint32_t> sphereChords(std::span<const SpherePoint> centres, std::span<const uint32_t> first, std::span<const uint32_t> next);

// The cell under a direction of any length.
int sphereCellUnder(const Geodesic& sphere, const std::array<int64_t, 3>& direction);
// The area of each cell with 4 corners, as Geodesic::areas.
std::vector<int64_t> sphereQuadAreas(std::span<const SpherePoint> corners);

} // namespace nemi::fledge
