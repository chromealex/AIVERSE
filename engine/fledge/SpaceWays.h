// Ways through spaces of cells in three dimensions, by the package `navigation` of Fledge. Steps go to the 26 cells around: 10 over
// a side, 14 over an edge, 17 over a corner, and never past a blocked cell that touches that edge or corner from the side. Only
// bricks of 8 by 8 by 8 cells that differ from the rest are stored, so a space may be a million cells wide. Results are the same on
// every machine. Each call prepares the space again: ask for many ways in one call.
#pragma once
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct SpaceCell {
    int32_t x = 0, y = 0, z = 0;
    bool operator==(const SpaceCell&) const = default;
};

// A ladder, door or teleport between two cells.
struct SpaceJoin {
    int64_t fromX = 0, fromY = 0, fromZ = 0, toX = 0, toY = 0, toZ = 0, cost = 1, bothWays = 0, open = 1, unused = 0;
};

struct SpaceCells {
    int32_t width = 0, height = 0, depth = 0; // along x, y and z
    bool filled = false;                      // whether cells of bricks that are not named are blocked
    std::vector<SpaceCell> bricks;            // each once: the cells divided by 8
    std::vector<std::array<uint32_t, 16>> blocked; // for each brick, bit x + 8 * y + 64 * z
    std::vector<SpaceJoin> joins;
};

struct SpaceWay {
    int64_t cost = -1;   // -1: there is none, the start or the goal is blocked
    bool reached = false; // false: it leads to the cell nearest to the goal that was looked at
    int64_t looked = 0;
    std::vector<SpaceCell> cells;
    std::vector<int32_t> joins; // for each cell the join that leads to it, or -1
};

enum class SpaceSearch {
    Cheapest,
    Free,        // turns at any angle: cells are the turns, 10 for the width of a cell
    Lazy,        // as Free, looks for obstacles less often
    Regions,     // fast in large spaces, a little dearer
    RegionsExact // the same, less dear and slower
};

struct SpaceEnds {
    SpaceCell start, goal;
};

inline constexpr int32_t kSpaceMost = 1 << 20;

// One way for each pair; no search looks at more than `most` cells. All of these throw std::invalid_argument if the space or a join is
// not valid.
std::vector<SpaceWay> spaceWays(const SpaceCells& space, SpaceSearch search, std::span<const SpaceEnds> ends, int32_t most = kSpaceMost);
SpaceWay spaceWay(const SpaceCells& space, SpaceSearch search, SpaceCell start, SpaceCell goal, int32_t most = kSpaceMost);

// Where a field may go: bricks at most `within` from a goal (-1: no limit), and bricks at most `wide` beside a line through `along`.
struct SpaceArea {
    int32_t within = -1;
    std::vector<SpaceCell> along;
    int32_t wide = 0;
    int32_t most = 65536; // bricks
};
struct SpaceStep {
    int64_t cost = -1;           // to the nearest goal; -1: no way
    SpaceCell next{-1, -1, -1}; // -1 at a goal and where there is no way
    int32_t join = -1;           // that leads there
    bool operator==(const SpaceStep&) const = default;
};
// The way on from each of `cells` to the nearest goal. Empty if that takes more bricks than allowed or the space is not valid.
std::vector<SpaceStep> spaceField(const SpaceCells& space, std::span<const SpaceCell> goals, const SpaceArea& area, std::span<const SpaceCell> cells);

// Leaves out the cells that are not needed to see from one to the next, at most `most` ahead. Joins stay.
SpaceWay spacePull(const SpaceCells& space, const SpaceWay& way, int32_t most = INT32_MAX);
// Whether the start of each line sees its goal; joins do not count.
std::vector<uint8_t> spaceSight(const SpaceCells& space, std::span<const SpaceEnds> lines);

// What SpaceSearch::Regions knows of a brick; the search on the GPU reads it. Bricks with nothing blocked in or beside them are left out.
struct SpaceRoom {
    SpaceCell brick;
    bool free = false;
    struct Out {
        SpaceCell to;
        uint32_t cost = 0;
    };
    std::vector<uint32_t> doors; // cells, as bits of `blocked`
    std::vector<uint32_t> first; // the first step out of each door, then their number
    std::vector<Out> outs;
    std::vector<uint32_t> costs; // from door to door, 0xffffffff: no way inside the brick
};
std::vector<SpaceRoom> spaceRooms(const SpaceCells& space);

} // namespace nemi::fledge
