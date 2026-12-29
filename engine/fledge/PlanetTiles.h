#pragma once
// Pieces of the ground of a planet: planet_tiles.fdg, which says how cells, corners and heights are numbered.
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

// The rows of cells of one planet in the grid of all of them.
struct PlanetRows {
    int64_t before = 0; // cells of the grid before its first one
    int32_t wide = 0, side = 0;
};
// Of a piece: its first cell on a face and how many cells it has.
struct PlanetPiece {
    int32_t face = 0, x = 0, y = 0, w = 0, h = 0;
};

// Face, x and y of each piece, rising; nothing if they are too many. `around`: the 8 cells next to each cell of the planet.
std::vector<int32_t> piecesNear(std::span<const int32_t> around, const PlanetRows& rows, int32_t most, std::span<const int32_t> cells, std::span<const int32_t> rings);
std::vector<int32_t> allPieces(int32_t side, int32_t most);

// Four corners of 6 numbers (the smallest of its own, up to three of them, how many, the height), then the cells; nothing if the heights do not meet.
std::vector<int64_t> touchedByCell(std::span<const int16_t> heights, const PlanetRows& rows, int32_t face, int32_t x, int32_t y);
// Changes the heights and gives the volume in cubic centimetres, or 0 and heights that are of no use.
template <class S> int64_t digSoil(std::span<int16_t> heights, const PlanetRows& rows, S radius, std::span<const int64_t> cells, std::span<const int32_t> corners, int32_t by, int32_t least, int32_t most, int64_t budget);

struct PieceMesh {
    std::vector<float> spots; // three numbers each
    std::vector<int32_t> corners;
};
// Cells with triangles of their own: two numbers for each cell and for one behind the last, where its places and its corners begin.
struct PieceDetails {
    std::span<const int32_t> firsts;
    std::span<const int64_t> places;
    std::span<const uint32_t> corners;
};
template <class S> bool pieceHeights(std::span<const int16_t> heights, int32_t side, const PlanetPiece& piece, S radius, std::span<int16_t> out);
// `heights` are those of the piece. Without details it takes the plain way; nothing if a triangle is not sound.
template <class S> PieceMesh pieceMesh(std::span<const int16_t> heights, int32_t side, const PlanetPiece& piece, S radius, const PieceDetails* details);

} // namespace nemi::fledge
