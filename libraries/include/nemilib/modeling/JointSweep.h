// Modeling library: per-point work of the joint sweep (Joints.h jointSweep), the CPU reference of GpuJointSweep.h.
//
// Inputs: points (moving points first, then the other parts' points; bind-pose world space), triangles (moving first,
// then the others), and per sample a 3x4 forward transform (moving part, bind -> posed) with its inverse. One work item
// per (sample, point): a moving point is posed with the forward transform and tested against the other triangles; an
// other point is brought into the moving part's bind frame with the inverse and tested against the moving triangles.
// Result per item: the distance to the nearest triangle and whether a fixed ray from the point crosses an odd number of
// triangles (inside a closed surface). Written in Fledge (engine/fledge/joint_reach.fdg).
#pragma once
#include "engine/render/fledge/JointReach.h"
#include <array>
#include <cstdint>
#include <vector>

namespace nemi::modeling {

struct JointSweepInput {
    std::vector<std::array<float, 4>> points;      // xyz, 0
    std::vector<std::array<float, 4>> triangles;   // 3 per triangle: a, b, c (xyz, 0)
    std::vector<std::array<float, 4>> transforms;  // 6 per sample: forward rows 0..2, inverse rows 0..2 (3x4, row-major)
    uint32_t movingPoints = 0, otherPoints = 0, movingTriangles = 0, otherTriangles = 0, samples = 0;
    uint32_t items() const { return samples * (movingPoints + otherPoints); }
    fledge::ReachCounts counts() const { return {movingPoints, otherPoints, movingTriangles, otherTriangles}; }
};

// Fixed ray direction for the inside test, the same as in joint_reach.fdg.
inline constexpr float kJointSweepRay[3] = {0.52867f, 0.61421f, 0.58585f};

// One work item: item = sample * (movingPoints + otherPoints) + point.
inline void jointSweepItem(const JointSweepInput& in, uint32_t item, float& distance, uint32_t& inside) {
    fledge::jointReach(in.points, in.triangles, in.transforms, in.counts(), item, {&distance, 1}, {&inside, 1});
}
inline void jointSweepAll(const JointSweepInput& in, std::vector<float>& distance, std::vector<uint32_t>& inside) {
    distance.assign(in.items(), 0.f);
    inside.assign(in.items(), 0u);
    fledge::jointReach(in.points, in.triangles, in.transforms, in.counts(), 0, distance, inside);
}

} // namespace nemi::modeling
