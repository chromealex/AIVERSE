#pragma once
// Ways over the cells of a map, flat or on bodies in space: engine/fledge/map_steps.fdg, map_ways.fdg, map_flow.fdg.
#include "engine/core/Fixed.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

constexpr uint32_t kMapNever = 0xffffffffu;

// Directions: right, left, down, up, then right down, right up, left down, left up.
inline constexpr int kMapRight[8] = {1, -1, 0, 0, 1, 1, -1, -1};
inline constexpr int kMapDown[8] = {0, 0, 1, -1, 1, -1, 1, -1};

struct MapGround {
    int width = 0, height = 0;
    std::span<const int32_t> beside;   // 8 neighbours of each cell on bodies in space, -1 for none
    std::span<const uint8_t> open, ramp;
    std::span<const int8_t> level;
    bool byLevel = false;              // another level only over a ramp, one level at a time
};
// The possible steps of cells, bit k for direction k: of a part of a flat map (corners included), or on bodies in space
// after some cells changed (of all cells if none is given).
void mapSteps(const MapGround& ground, std::array<int, 4> area, std::span<uint8_t> steps);
void mapRoundSteps(const MapGround& ground, std::span<const int32_t> changed, std::span<uint8_t> steps);
// The distance of each cell to the next closed one, at most 3; `area` as above for a part of a flat map.
void mapRoom(int width, std::span<const int32_t> beside, std::span<const uint8_t> closed, std::span<uint8_t> room, const std::array<int, 4>* area = nullptr);

struct MapLand {
    int width = 0, height = 0;
    std::span<const uint8_t> steps, open;
    std::span<const int32_t> beside;       // as above
    // of the body in space where the way is: first row and size of its faces, edges of the cells of a face, and for all
    // cells of the map 3 numbers with the direction of the middle
    int row = 0, face = 0;
    std::span<const Real> edges, middles;
};
struct MapBody {
    int size = 0;                          // free cells that it wants around its cell
    int start = -1, goal = -1;             // cells that are never a problem
    std::span<const uint8_t> room, taken;  // nothing in `taken`: others do not matter
};
// The goal of a search. In space: its direction, then the cost for each unit of the distance through the body.
struct MapAim {
    int x = 0, y = 0;
    std::array<Real, 4> through{};
};

bool mapSees(const MapLand& land, const MapBody& body, int from, int to);
// The cells after the first one that a body needs to go straight from one to the next.
std::vector<int> mapPull(const MapLand& land, const MapBody& body, const std::vector<int>& cells, size_t window);

// Rows of cells that searches use one after another.
struct MapRows {
    std::vector<uint32_t> cost, round;
    std::vector<int32_t> before;
    uint32_t now = 0;
};

// The cheapest way, in parts: each step looks at up to `work` cells. The rows are for this search until it is over.
class MapSearch {
public:
    void begin(MapRows& rows, const MapLand& land, const MapBody& body, const MapAim& aim, int start, int goal, int most);
    bool step(const MapLand& land, const MapBody& body, const MapAim& aim, size_t work);   // true: it is over
    bool done() const { return state_.empty() || state_[0] != 0; }
    bool found() const { return !state_.empty() && state_[0] == 2; }
    size_t looked() const { return looked_; }
    std::vector<int> cells() const;        // to the goal, or to the cell that seemed nearest
private:
    MapRows* rows_ = nullptr;
    std::vector<int64_t> state_;
    size_t looked_ = 0;
};
bool mapWay(MapRows& rows, const MapLand& land, const MapBody& body, const MapAim& aim, int start, int goal, int most, std::vector<int>& cells);

// Tiles of 16*16 cells. On a flat map they follow from its size, and the rows are empty.
inline constexpr int kMapTile = 16;
struct MapTiles {
    std::vector<int32_t> of;               // the tile of each cell, -1 for none
    std::vector<int32_t> parts;            // of each tile: first column, first row, columns, rows
    std::vector<int32_t> first{0, 0};      // the first tile of each body and the number after the last tile
    static MapTiles flat(int width, int height);
    int count() const { return first.back(); }
    int tileOf(int width, int cell) const {
        return of.empty() ? cell / width / kMapTile * ((width + kMapTile - 1) / kMapTile) + cell % width / kMapTile : of[size_t(cell)];
    }
    std::array<int, 4> part(int width, int height, int tile) const;
};

// The cells of each tile from which a step leads to another tile, with the costs between them (map_ways.fdg, Doors).
struct MapDoors {
    std::vector<uint8_t> dirty;            // tiles to look at again
    bool anyDirty = true;
    std::vector<int32_t> at, data;
    explicit MapDoors(int tiles = 0) : dirty(size_t(tiles), 1), at(size_t(tiles), 0), data{0} {}
    int count(int tile) const { return data[size_t(at[size_t(tile)])]; }
    int cell(int tile, int i) const { return data[size_t(at[size_t(tile)] + 1 + i)]; }
    int beyond(int tile, int i, int k) const { return data[size_t(at[size_t(tile)] + 1 + count(tile) + i * 4 + k)]; }   // k in 0..3, -1: none
    int between(int tile, int from, int to) const { const int n = count(tile); return data[size_t(at[size_t(tile)] + 1 + 5 * n + from * n + to)]; }   // -1: no way
    // Finds the doors of the dirty tiles anew; those with 0 in `active` stay dirty. Returns the tiles that it looked at.
    std::vector<int> refresh(const MapLand& land, const MapTiles& tiles, std::span<const uint8_t> active = {});
    uint64_t digest() const;
private:
    size_t live_ = 1;
};
// Start, doors, goal. Nothing if both are in one tile or there is no way.
std::vector<int> mapRoute(const MapLand& land, const MapTiles& tiles, const MapDoors& doors, const MapAim& aim, int body, int start, int goal);

using MapSeeds = std::vector<int64_t>;     // cell << 32 | cost
// The costs of the cells of a tile, or of the whole map for -1, to the seeds inside.
std::vector<uint32_t> mapCosts(const MapLand& land, const MapTiles& tiles, int tile, const MapSeeds& seeds, int size = 0, std::span<const uint8_t> room = {});

// Costs from the doors to goals, found only as far as someone asks.
struct MapField {
    std::vector<int32_t> goals, base;      // cells; the number of the first door of each tile
    std::vector<uint32_t> cost;
    std::vector<uint8_t> done;
    std::vector<int64_t> open;
    void start(const MapLand& land, const MapTiles& tiles, const MapDoors& doors, std::vector<int32_t> goals);
    MapSeeds seeds(const MapLand& land, const MapTiles& tiles, const MapDoors& doors, int tile);   // for mapCosts
};
// The direction of the step down from a cell with some cost, -1 for none; `around`: the costs of its neighbours.
int mapDown(const MapLand& land, int cell, uint32_t cost, const std::array<uint32_t, 8>& around, int size = 0, std::span<const uint8_t> room = {});

// The steps of these searches for GpuCellSearch: the steps of node n are [first[n], first[n + 1]), each where it goes and
// its cost.
struct MapTable {
    std::vector<uint32_t> first;
    std::vector<std::array<uint32_t, 2>> steps;
    uint32_t nodes() const { return first.empty() ? 0u : uint32_t(first.size() - 1); }
};
MapTable mapCellTable(const MapLand& land, const MapBody& body);                                  // mapWay
MapTable mapTileTable(const MapLand& land, const MapTiles& tiles, int tile);                      // costs between doors
MapTable mapBackTable(const MapLand& land, const MapTiles& tiles, int tile, int size = 0, std::span<const uint8_t> room = {});   // mapCosts
MapTable mapDoorTable(const MapLand& land, const MapTiles& tiles, const MapDoors& doors);         // MapField
struct MapRouteTable {
    MapTable table;                        // the start is the node before the last, the goal the last one
    std::vector<int32_t> cells;
    std::vector<uint32_t> guess;
};
MapRouteTable mapRouteTable(const MapLand& land, const MapTiles& tiles, const MapDoors& doors, const MapAim& aim, int body, int start, int goal);

} // namespace nemi::fledge
