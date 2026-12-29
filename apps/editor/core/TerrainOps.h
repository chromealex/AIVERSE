// Terrain sculpting and materials in the editor core (shared by the Terrain window and MCP agents):
// heightfield corners (raise / lower / smooth / flatten / noise / set), the optional per-cell material
// layer of the terrain renderer (map key terrainMaterial), and 16-bit PNG heightmap import / export.
// The first sculpt on a map without corners creates them from the surface the player sees now
// (cliff levels, ramps, fine heights), so sculpting never jumps. Corners are presentation unless the
// rules say terrain.model "heightfield" (docs/terrain.md); these ops never touch other gameplay layers.
#pragma once
#include <optional>
#include <string>
#include <vector>
#include "Workspace.h"
#include "apps/editor/fledge/Relief.h"

namespace nemi::game {
struct MapGrid;
}

namespace nemi::editor {

// The answer to a question "ground..." of the operations in apps/editor/fledge/terrain_ops.fdg; nothing for other questions.
std::optional<Json> groundAnswer(Workspace& ws, const std::string& what, const Json& with);
Json mapRelief(const MapData& d); // "corners": it has heights for corners, "scale" of its finer ground, "flat": one flat map
game::MapGrid gridOfMap(const MapData& d);

enum class Sculpt { Raise, Lower, Smooth, Flatten, Noise, Set, Erode, Stamp };
bool parseSculpt(const std::string& s, Sculpt& out);
const char* sculptName(Sculpt s);
fledge::Brush brushOf(Sculpt s);

// Creates corners from the current visual surface when the map has none. levelHeight: rules.levelHeight.
void ensureCorners(MapDoc& doc, float levelHeight);
// Heights in 1/16 metre from a grayscale PNG, W x H samples: `offset` metres for 0, `scale` more for the most.
std::vector<int16_t> readHeightPng(const std::string& file, int W, int H, float scale, float offset);
// The answer to "ground.sculpt": the cells that changed, whether the layer is new, and steps of the finer ground to a cell.
Json sculpted(const fledge::Touched& cells, bool created, int scale);

// ---- the finer ground (TerrainDetailOps.cpp)
// Creates the map's detail heightmap (k samples per cell) from the surface drawn now; false = already there.
bool ensureDetail(Workspace& ws, int scale);
void syncCorners(MapData& d, const fledge::Touched& area); // on maps with heights for corners these follow the finer ground
Json sculptDetail(Workspace& ws, const Json& with);
Json paintDetailMaterial(Workspace& ws, const Json& with);
Json detailOf(Workspace& ws, const Json& with);
Json groundCover(const Json& cover);
// Visual vs simulated ground on walkable cells: largest difference and cells above the threshold.
struct DetailDeviation { float maxDev = 0; int cellsOver = 0, x = -1, y = -1; };
DetailDeviation detailDeviation(const Workspace& ws, float threshold);
DetailDeviation detailDeviation(const MapData& d, const game::Rules& rules, float threshold);

} // namespace nemi::editor
