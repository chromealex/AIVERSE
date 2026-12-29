#pragma once
// Layers of a map in a document that several people edit at once: squares of 32 by 32 cells as base64. Written in Fledge
// (map_tiles.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

struct GridShape {
    int w = 0, h = 0;
    int size = 1; // bytes of a cell
};
struct MapTile {
    std::string name; // "x_y", in squares
    std::string text; // empty: as the last time
};
// Without the squares that have only the byte `usual`. `before`: the bytes of the last time, with the same shape, or none.
std::vector<MapTile> mapTiles(const GridShape& shape, std::span<const uint8_t> cells, std::span<const uint8_t> before, uint8_t usual);

bool mapGridFits(int64_t w, int64_t h, int64_t size, int64_t usual); // else a document is wrong
// Puts them into `cells`, which are full of the usual byte. An empty text, or what is wrong with a square.
std::string putMapTiles(const GridShape& shape, std::span<uint8_t> cells, std::span<const MapTile> tiles);

} // namespace nemi::fledge
