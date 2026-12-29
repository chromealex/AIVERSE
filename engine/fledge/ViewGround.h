#pragma once
// The ground of a map as the view shows it (docs/terrain.md): triangles, fine samples, water and the pictures with a pixel for each cell.
// Written in Fledge: view_ground.fdg, view_ground_fine.fdg, view_water.fdg, view_cells.fdg. Used by engine/view/game/GameTerrain*.cpp.
#include <array>
#include <cstdint>
#include <functional>
#include <span>
#include <vector>

#include "engine/core/Fixed.h"
#include "engine/spatial/FloatVector.h"

namespace nemi::fledge {

// The cells of a map. `corner` is empty for a map of levels; `dig` is empty unless others draw the cells that can be dug.
struct GroundCells {
    int w = 0, h = 0;
    std::span<const uint8_t> flags;
    std::span<const int8_t> level;
    std::span<const int16_t> height;
    std::span<const uint8_t> dig;
    std::span<const int16_t> corner;
    float raised = 0; // height of a level
};

struct GroundArea { int32_t x0 = 0, y0 = 0, x1 = 0, y1 = 0; };

struct GroundVertex { render::float3 pos, nrm; uint32_t rgba; float morph[2]; };

// Stays until this thread asks for the next one.
struct GroundMesh {
    std::span<const GroundVertex> points;
    std::span<const uint32_t> corners;
};

struct GroundBox { render::float3 low, high; };

using GroundKinds = std::array<float, 32>; // for each kind of cell its colour, and 1 if the game has set it

// Another number whenever the triangles or the colours of the area change. Only for this run of the program.
uint64_t groundMark(const GroundCells& g, GroundArea area);
GroundMesh groundLevels(const GroundCells& g, GroundArea area, const GroundKinds& kinds, GroundBox& box);
std::vector<uint32_t> groundCornerColours(const GroundCells& g, GroundArea area, const GroundKinds& kinds);
// `tints` are those of groundCornerColours. `last`: no step is larger. `alone`: all pieces have the same step. `box` is set for a step of 1.
GroundMesh groundHeights(const GroundCells& g, GroundArea area, std::span<const uint32_t> tints, int step, bool last, bool alone, GroundBox& box);
GroundMesh groundAround(float w, float h, float far);
void groundColours(const GroundCells& g, const GroundKinds& kinds, std::span<render::float3> out);

// `k` samples for a cell.
struct GroundSamples {
    int w = 0, h = 0, k = 0;
    std::span<const float> heights;
};
struct GroundShape { int64_t seed = 1; float bevel = 0, wobble = 0, rough = 0; };

// The samples from x0, y0 to x1, y1.
void groundFineLevels(const GroundCells& g, const GroundShape& shape, int k, std::span<float> heights, GroundArea samples);
void groundFineCorners(const GroundCells& g, const GroundShape& shape, int k, std::span<float> heights, GroundArea samples);
int groundFineReach(const GroundShape& shape, int k);
void groundFineResampled(const GroundSamples& from, int k, std::span<float> to);
void groundFineRead(std::span<const int16_t> steps, std::span<float> heights);
void groundFineWrite(std::span<const float> heights, std::span<int16_t> steps);
// The first and the last column and row that differ; `mix` may be empty.
bool groundFineDiffers(std::span<const float> was, std::span<const float> now, std::span<const uint8_t> wasMix, std::span<const uint8_t> mix, int wide, GroundArea& out);
struct GroundSpan { float low = 0, high = 0; };
uint64_t groundFineMark(const GroundSamples& s, GroundArea cells, GroundSpan& span);
GroundMesh groundFineMesh(const GroundSamples& s, std::span<const render::float3> colours, GroundArea cells, int step, bool last);

// Pictures of `wide` by `high` pixels for the whole map, of which `area` is made anew.
struct GroundPictures {
    int wide = 0, high = 0;
    GroundArea area;
    std::span<uint8_t> normals, mix;
    std::span<const uint8_t> ownMix, painted, usual;
    int materials = 1;
};
void groundFinePaint(const GroundSamples& s, const GroundPictures& p);

struct GroundWater {
    int32_t mode = 0; // 0 as the map wants, 1 a sheet, 2 lakes
    float offset = 0, floods = 0;
    bool hasCorners = false, hasFine = false;
};
struct GroundLake {
    float level = 0;
    std::vector<int> water, cells;
};
bool waterIsSheet(const GroundWater& look);
bool waterHasDeep(std::span<const uint8_t> flags);
std::vector<GroundLake> waterLakes(int w, int h, std::span<const uint8_t> flags, const GroundWater& look, const std::function<float(float, float)>& ground,
                                   const std::function<float(int, int)>& corner);
struct WaterVertex { render::float3 pos, nrm; uint32_t rgba; };
struct WaterMesh {
    std::span<const WaterVertex> points;
    std::span<const uint32_t> corners;
};
// `tints`: (w + 1) * (h + 1) zeros, the same for all lakes of a map.
WaterMesh waterSurface(int w, int h, std::span<const uint8_t> flags, std::span<const int> cells, float level, std::span<uint32_t> tints);

void cellsPaint(const GroundCells& g, const GroundKinds& kinds, std::span<const int, 8> layers, int count, std::span<const uint8_t> painted, std::span<uint8_t> pixels,
                std::span<uint8_t> usual, std::span<uint8_t> mix);
struct CellRows { int32_t first = 0, last = -1; };
bool cellsChange(int w, int h, std::span<const int16_t> field, std::span<const Real> amount, std::span<const uint8_t> creep, std::span<const uint8_t> cover,
                 std::span<uint8_t> pixels, int first, int rows, CellRows& changed);
bool cellsSight(int w, int h, std::span<const uint8_t> seen, std::span<uint8_t> pixels, bool fresh, CellRows& changed);

struct SeasonGrid { float x = 0, z = 0, side = 1; int32_t w = 0, h = 0; };
struct SeasonField { double most = 1; int32_t w = 0, h = 0, step = 1; float range = 0, usual = 0; };
float seasonMean(std::span<const float> numbers);
float seasonAt(const SeasonGrid& grid, std::span<const float> numbers, float x, float z);
uint64_t seasonPattern(uint64_t from, std::span<const float> numbers, float usual, float range);
void seasonCover(int w, int h, std::span<const uint8_t> flags, const SeasonField& snow, std::span<const int32_t> snows, const SeasonField& ice,
                 std::span<const int32_t> ices, const SeasonGrid& grid, std::span<const float> pack, std::span<const float> frozen, std::span<uint8_t> out);

// All of the map as heights of 16 bits; `s` without heights: the cells tell them.
GroundSpan groundPicture(const GroundCells& g, const GroundSamples& s, int wide, int high, std::span<uint8_t> pixels);

} // namespace nemi::fledge
