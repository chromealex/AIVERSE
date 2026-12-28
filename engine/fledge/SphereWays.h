// Ways over a sphere of hexagons and twelve pentagons (spatial::GeodesicSphere), such as a planet, by the package `navigation` of
// Fledge. A step costs its length times the cost of the cell that is entered; the radius is 65536. A cell with cost 0 is blocked. Ways
// are the same on every machine. Fledge code uses the package itself.
#pragma once
#include "GridWays.h"
#include <array>
#include <utility>

namespace nemi::fledge {

// 10 * frequency * frequency + 2 cells.
struct SphereCosts {
    int32_t frequency = 0;
    std::vector<uint8_t> cost;
    std::vector<GridJoin> joins;
};

struct SphereWay : GridWay {
    bool reached = false; // false: it leads only to the nearest cell to the goal that the search looked at
    int64_t looked = 0;
};

// One way for each pair. `coarseFirst` searches on a coarser sphere first: faster far away, may be dearer. All of these throw
// std::invalid_argument if the sphere or a join is not valid.
std::vector<SphereWay> sphereWays(const SphereCosts& sphere, std::span<const GridEnds> ends, bool coarseFirst = false, int32_t most = INT32_MAX);

GridField sphereField(const SphereCosts& sphere, std::span<const int32_t> goals);

// Along the shortest arc between two cells, until something blocks it.
struct SphereWalk {
    bool clear = false;
    int32_t stop = -1;
    int64_t cost = 0;
    int32_t entered = 0;
};
std::vector<SphereWalk> sphereWalks(const SphereCosts& sphere, std::span<const GridEnds> ends);

// Leaves out the cells that are not needed to walk straight from one to the next, at most `most` ahead.
GridWay spherePull(const SphereCosts& sphere, const GridWay& way, int32_t most);

using SphereVector = std::array<double, 3>;

struct SpherePiece {
    enum Kind { Arc, Turn, Join };
    Kind kind = Arc;
    int32_t join = -1;
    SphereVector a{}, b{}, c{}, axis{};
    double weight = 0, from = 0, to = 0, start = 0, length = 0;
};
struct SpherePlace {
    SphereVector place{}, heading{};
    int32_t piece = 0;
    bool end = false;
};
// A way with round turns: the radius is 1 here. `places` are those at `distances` from the start.
struct SphereRoute {
    double length = 0;
    std::vector<int32_t> cells;
    std::vector<double> radii; // of the turn at each cell of the way
    std::vector<SpherePiece> pieces;
    std::vector<SpherePlace> places;
};
SphereRoute sphereRoute(const SphereCosts& sphere, const GridWay& way, double radius, std::span<const double> distances = {});

// Coarser spheres, each for the one before: its cells and for each cell of `sphere` the cell above it.
struct SphereLevel {
    SphereCosts costs;
    std::vector<uint32_t> above;
};
std::vector<SphereLevel> sphereLevels(const SphereCosts& sphere);

// What the kernels of the GPU read. `level`: 0 for the sphere itself, or a coarser one.
enum class SphereSteps { Ground, All, Back }; // to the neighbours; with the joins; those from the cell they lead to
// Where the steps of each cell start, then {cell, cost} for each.
std::vector<uint32_t> sphereSteps(const SphereCosts& sphere, SphereSteps which, int32_t level = 0);
// For each goal and each cell the least that the rest of the way can cost.
std::vector<uint32_t> sphereBounds(const SphereCosts& sphere, std::span<const int32_t> goals, int32_t level = 0);

} // namespace nemi::fledge
