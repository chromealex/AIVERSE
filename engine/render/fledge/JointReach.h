#pragma once
// How far the parts of a joint are from each other as it moves, and whether they go into each other. Written in Fledge (joint_reach.fdg).
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

struct ReachCounts {
    uint32_t movingPoints, otherPoints, movingTriangles, otherTriangles;
};

// The results from `first` on: for each position of the joint the points that move against the triangles that do not, then the others
// against those that do. transforms: six rows for each position, there and back. inside: 1 if the point is in the other body.
void jointReach(std::span<const std::array<float, 4>> points, std::span<const std::array<float, 4>> corners,
                std::span<const std::array<float, 4>> transforms, const ReachCounts& counts, uint32_t first, std::span<float> distances,
                std::span<uint32_t> inside);

} // namespace nemi::fledge
