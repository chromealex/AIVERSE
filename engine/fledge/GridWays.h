// Ways through grids of cells with costs, by the package `navigation` of Fledge. Steps: 10 times the cost of the cell that is
// entered, 14 times for a diagonal, which cuts no corner; a cell with cost 0 is blocked. Results are the same on every machine.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// A ladder, door or teleport between two cells.
struct GridJoin {
    int64_t from = 0, to = 0, cost = 1, bothWays = 0, ticks = 1, open = 1;
};

struct GridCosts {
    uint32_t width = 0, height = 0;
    std::span<const uint8_t> cost;
    std::vector<GridJoin> joins;
};

struct GridWay {
    int64_t cost = -1; // -1: there is none
    std::vector<int32_t> cells;
    std::vector<int32_t> joins; // for each cell the join that leads to it, or -1
    bool found() const { return cost >= 0; }
};

enum class GridSearch {
    Cheapest,
    Jump,   // as Cheapest where all open cells cost the same, faster on large open grids
    Free,   // turns at any angle: cells are the turns, 10 for the width of a cell, costs of cells do not count
    Regions // fast on large grids, may be a little dearer; as Cheapest if there are joins
};

struct GridEnds {
    int32_t start = 0, goal = 0;
};

// One way for each pair. All of these throw std::invalid_argument if the grid or a join is not valid.
std::vector<GridWay> gridWays(const GridCosts& grid, GridSearch search, std::span<const GridEnds> ends);
GridWay gridWay(const GridCosts& grid, GridSearch search, int32_t start, int32_t goal);

// For each cell the cost to the nearest goal and the next cell on the way, -1 where there is none.
struct GridField {
    std::vector<int64_t> cost;
    std::vector<int32_t> next;
};
GridField gridField(const GridCosts& grid, std::span<const int32_t> goals);

// Leaves out the cells that are not needed to see from one to the next, at most `most` ahead.
std::vector<int32_t> gridPull(const GridCosts& grid, std::span<const int32_t> cells, int32_t most = INT32_MAX);

// A search that stays while the grid changes (LPA* from the start, D* Lite from the goal). Gives a way for each Ask.
struct GridChange {
    enum Kind : int32_t { Cost, Open, Move, Ask };
    Kind kind = Ask;
    int32_t what = 0, value = 0; // a cell and its cost, a join and whether it is open, the new start
};
std::vector<GridWay> gridReplan(const GridCosts& grid, GridEnds ends, bool fromStart, std::span<const GridChange> changes);

struct GridTogether {
    bool answered = false; // false: no such ways, or more to look at than the limits allow
    bool complete = false; // whether each agent has a way
    std::vector<GridWay> tracks; // the cell at each tick, -1 on a join
};
struct GridLimits {
    int64_t wait = 10; // cost of a tick without a step
    int32_t ticks = 0, looked = 1 << 20, tries = 4096;
};
// Ways of agents that never meet: one after the other, or with the least cost together (`best`, for a few agents).
GridTogether gridTogether(const GridCosts& grid, std::span<const GridEnds> agents, bool best, const GridLimits& limits = {});

struct GridMeeting {
    int32_t a = 0, b = 0, tick = -1; // -1: nobody meets
    int32_t cell = 0, to = -1; // where they meet, or where a goes to when both change places
};
GridMeeting gridMeeting(std::span<const std::vector<int32_t>> tracks);

} // namespace nemi::fledge
