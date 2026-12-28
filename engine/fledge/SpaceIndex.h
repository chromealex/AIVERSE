#pragma once
// Boxes and points in space: trees for the kernels, the nearest points and the contacts of boxes that move. The code is
// Fledge: the package `spatial` and space_rows.fdg.
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SpaceBox {
    int64_t id;
    std::array<int64_t, 3> low, high; // both belong to the box
};

// An R-tree as space_rows.boxes describes it: ids from 0 to 2^32-1, boxes of 32 bits. Empty if one does not fit.
std::vector<int32_t> boxTree(std::span<const SpaceBox> boxes);

using SpacePoint = std::array<double, 3>;
// A kd-tree as space_rows.points describes it. Empty if a point is not finite.
std::vector<double> pointTree(std::span<const SpacePoint> points);

struct NearPoint {
    double square; // of the distance
    int32_t id;    // the place of the point, -1 for none
};
// The `count` nearest points of each question by distance, then id.
std::vector<NearPoint> nearPoints(std::span<const SpacePoint> points, std::span<const SpacePoint> questions, uint32_t count);

struct MovingBox {
    SpaceBox box;
    std::array<int64_t, 3> by; // how far it goes in the step
};
struct BoxContact {
    int64_t a, b; // a < b for two that move
    struct Time { // above / below of the step
        uint64_t above, below;
        bool negative;
        bool operator==(const Time&) const = default;
    } time;
    bool still; // b does not move
    bool operator==(const BoxContact&) const = default;
};
// All contacts within a step by time, first those of two that move, then by a and b. Nothing if an id comes twice, a box
// is not valid or a number is over 2^60.
std::optional<std::vector<BoxContact>> boxContacts(std::span<const MovingBox> moving, std::span<const SpaceBox> still);

} // namespace nemi::fledge
