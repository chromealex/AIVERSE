#pragma once
// Water of splines in the cells of a map, and the land around it. Written in Fledge (water_bake.fdg).
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct WrittenWater {
    int water = 0, cliffs = 0;
    std::vector<int32_t> changed; // three numbers each: the cell, its letter and that of its tile before, 0 if that stays
};

// `tiles`: a letter for each cell or 0, or empty. `water` and `cliff`: letters of tiles, 0 for none.
WrittenWater writeWater(std::span<uint8_t> cells, std::span<uint8_t> tiles, std::span<const uint8_t> wet, std::span<const uint8_t> stone, uint8_t water, uint8_t cliff);
void restoreWater(std::span<uint8_t> cells, std::span<uint8_t> tiles, std::span<const int32_t> changed);

// 1 for cells under roads and `around` cells next to them; eight numbers for each part of a road: an end, two points that bend it, the other end.
std::vector<uint8_t> roadCells(std::span<const float> roads, int wide, int tall, int around);
// Pieces of land of at least eight cells, two numbers each: how many cells, and the first one.
std::vector<int32_t> landParts(std::span<const uint8_t> cells, std::span<const uint8_t> roads, int wide);

} // namespace nemi::fledge
