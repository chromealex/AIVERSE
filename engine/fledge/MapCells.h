// The cells of a map of the game (map_cells.fdg) for engine/game/MapGrid.cpp: who can be on them and how much room is around each.
#pragma once
#include "engine/core/Fixed.h"
#include <array>
#include <cstdint>
#include <span>

namespace nemi::fledge {

struct MapCells {
    int32_t w = 0;
    std::span<const uint8_t> flags;       // kCellGround...
    std::span<const uint16_t> blocked;    // how many things stand on each
    std::span<const uint16_t> slope = {}; // or nothing where the ground has no heights
};
// Bodies as the layers of units; `steep` is the most that this one climbs, with `rock` even those in the air need open ground or water.
struct MapWalker {
    int32_t body = 1, steep = 0;
    bool rock = false;
};
using MapArea = std::array<int32_t, 4>;   // x0, y0, x1, y1 with the last ones

// Marks where a body can be and where ramps are, in a part of the map that is inside of it and in the cells of a list.
void mapLook(const MapCells& map, MapWalker who, MapArea part, std::span<const int32_t> cells, std::span<uint8_t> open, std::span<uint8_t> ramp);
// The distance of each cell to the next one where nobody can walk, at most 3: on planets, where `beside` has the eight neighbours of each, and in a part of
// a flat map.
void mapRoom(const MapCells& map, int32_t steep, std::span<const int32_t> beside, std::span<uint8_t> room);
void mapRoom(const MapCells& map, int32_t steep, MapArea part, std::span<uint8_t> room);
// How steep cells are in 1/256 and how many steps of the height `step` they are up, 0 to 9; corners are in 1/16.
void mapHeights(int32_t w, int32_t h, std::span<const int16_t> corner, Real step, std::span<uint16_t> slope, std::span<int8_t> level);

} // namespace nemi::fledge
