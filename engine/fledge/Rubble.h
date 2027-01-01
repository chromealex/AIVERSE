#pragma once
// What breaks and what falls, written in Fledge: rubble.fdg, bearing.fdg and splinters.fdg. engine/destruction is what other code uses; its
// headers say what the numbers in these lists are.
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {
using Ints = std::span<const int32_t>;
using Counts = std::span<const uint32_t>;

// Rubble. A body has 16 numbers, a turn 12, a fixed box 8.
struct RubbleRules {
    int32_t gravity, ground, bounce, friction, still, lifetime, bodies, boxes, topple, zero[3];
};
bool soundRubbleRules(const RubbleRules& rules);
bool soundRubbleBody(Ints body);
bool soundRubbleTurn(Ints turn);
bool soundRubbleBox(Ints box);
std::array<int32_t, 9> rubbleMatrix(int32_t x, int32_t y, int32_t z, int32_t w);
void rubbleAround(std::span<int32_t> turn, int32_t x, int32_t y, int32_t z);
void rotateRubble(std::span<int32_t> turn, int32_t x, int32_t y, int32_t z);
void fallRubble(std::span<int32_t> body, std::span<int32_t> turn, const RubbleRules& rules);
void stepRubble(std::span<int32_t> bodies, std::span<int32_t> turns, Ints boxes, const RubbleRules& rules);

// Blasts, 8 numbers for each chunk and each blast; and weight on its way to the ground.
std::vector<uint32_t> blastHits(Ints chunks, Ints blasts);
struct BearingGraph {
    Counts mass, anchor, first, beside, height;
    Ints box;
};
struct BearingLoads {
    Counts level, parent, load;
};
bool soundBearing(const BearingGraph& graph);
void bearingLoads(const BearingGraph& graph, bool shared, std::span<uint32_t> level, std::span<uint32_t> parent, std::span<uint32_t> load);
std::vector<uint32_t> bearingBending(const BearingGraph& graph, const BearingLoads& loads);
std::vector<uint32_t> bearingShares(const BearingGraph& graph, const BearingLoads& loads, std::span<uint8_t> carries);

// Pieces of a chunk, on a grid of samples and as solids. A solid is one list: how many faces, and of each face the number of its
// corners, 1 if a cut made it, its normal, its corners.
bool soundSplit(int32_t grid, Ints weights, Ints sites);
void splitChunk(int32_t grid, Ints weights, Ints sites, std::span<uint32_t> labels, std::span<uint32_t> cells, std::span<uint32_t> contacts);
std::vector<int32_t> chunkSites(uint64_t key, int32_t grid, int32_t many, Ints focus, int32_t radius);
using Solid = std::span<const double>;
std::vector<double> solidBox(Solid low, Solid high);
std::vector<double> solidFromMesh(std::span<const float> points, Counts triangles);
std::vector<double> clipSolid(Solid solid, Solid normal, double distance, bool cut);
std::vector<double> solidCells(Solid solid, Solid sites);
std::vector<double> markSolidCuts(Solid piece, Solid whole, double near);
double solidVolume(Solid solid);
// The lists have the right lengths already.
void solidMesh(Solid solid, double scale, std::span<float> points, std::span<float> normals, std::span<float> uvs, std::span<uint32_t> outside,
               std::span<uint32_t> inside);
} // namespace nemi::fledge
