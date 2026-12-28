#pragma once
// Finds the floors where an agent can stand and the steps between them from triangles: the Fledge package `navigation/ground`
// (nav_ground.fdg). engine/nav/NavGround.h makes a navigation mesh of them. y is up; all values must be finite.
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::fledge {

struct GroundPoint {
    double x = 0, y = 0, z = 0;
};
struct GroundTriangle {
    GroundPoint a, b, c; // either way round
    int32_t area = 0;    // up to 62, or -1: nobody walks there
};
struct GroundBox {
    GroundPoint low, high;
    int32_t area = -1; // what the floors in it become, -1 blocks them; later boxes win
};
struct GroundSettings { // for a person of 1.8 metres
    GroundPoint low, high;        // the corners of the world
    double cell = 0.25;           // the side of a column: about half the radius of the agent, up to all of it
    double step = 0.125;          // the unit of heights: about half of `climb`
    double tall = 2, climb = 0.5; // the room above the floor, the highest step
    double radius = 0.5;          // how far from walls and edges the centre stays
    double slope = 1;             // the steepest floor: how far up for each unit forward
};

struct GroundFloor {
    double height;
    int32_t area;
    int32_t east, north; // bit i: a step leads to floor i of the column at x + 1, at z + 1
};
struct GroundFloors {
    int32_t width = 0, depth = 0;
    std::vector<int32_t> first; // of each column z * width + x, and the end
    std::vector<GroundFloor> floors;
};
// Nothing if a setting or an area is not valid.
std::optional<GroundFloors> groundFloors(const GroundSettings& settings, std::span<const GroundTriangle> triangles, std::span<const GroundBox> boxes = {});

} // namespace nemi::fledge
