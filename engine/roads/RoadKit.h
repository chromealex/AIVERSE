// Road kit of the view: procedural tiling textures (asphalt, concrete, cobbles, paving, gravel, dirt, grass) and
// materials. Fledge makes them (engine/fledge/road_paint.fdg, road_stuff.fdg); the shapes of props come from road_shapes.fdg.
#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "engine/render/Model.h"
#include "RoadNet.h"

namespace nemi::roads::roadkit {

// RGBA8 tile of `size` x `size` (seamless) for a kit material (RoadView::Mat); empty: plain colour material
render::Image texture(int mat, int size = 256);
// base colour (linear) and roughness / metallic of a kit material
render::Material material(int mat);

// The carriageway texture of a road type with its markings painted in: u runs across the whole carriageway (type
// frame: 0 at the left edge of the backward lanes, 1 at the right edge of the forward lanes, the median included),
// v along the road, one period of the dash pattern (12 metres) per texture height.
// variant bits: 1 = no right edge line, 2 = no left edge line (a branch or a bus stop bay opens that side). 4 = no lines at all, 8 = no wheel tracks, 16 = no centre line (a driveway crosses).
render::Image roadSurface(const RoadTypeDef& t, int variant);
// Verges of roads without a curb: one strip texture per surface (gravel, grass, dirt side by side, 256 x 256 each),
// u across (0: over the asphalt edge, ragged; 1: faded into the ground), v along (tiles every 6 metres).
inline constexpr int kVergeSlots = 10;       // gravel, grass, dirt verges; asphalt wearing into dirt; a wheel track; dirt road surface; plain white (wet film); a puddle; an asphalt patch; a crack
std::vector<uint32_t> vergeAtlas(int cell);

// Road paint decals: one atlas of white marks (tinted per quad) in a 4 x 4 grid, in the order of road_paint.marks. Arrows and text point to v = 0.
std::vector<uint32_t> markingAtlas(int cell);          // (4 * cell)^2 RGBA8 (r in the low byte), white + alpha

} // namespace nemi::roads::roadkit
