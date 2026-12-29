#pragma once
// Pieces of a world as they are loaded, written in Fledge: world_tiles.fdg. For engine/world/WorldScene.cpp.
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/render/Model.h"
#include "engine/world/TerraWeave.h"
#include <span>
#include <utility>
#include <vector>

namespace nemi::fledge {
bool goodAreas(std::span<const terraweave::RectCm> areas); // all of them in the world and not empty
std::vector<terraweave::RectCm> tidyAreas(std::span<const terraweave::RectCm> areas); // by rows, each one once
std::vector<terraweave::RectCm> tileArea(world::Cell cell, int32_t sideM); // none or one
std::vector<terraweave::RectCm> coveredGround(std::span<const world::Bounds> boxes, int64_t xCm, int64_t zCm); // under boxes of the piece at x, z
std::vector<int32_t> heightsCm(std::span<const Real> heights);
std::vector<int64_t> tileCornersCm(int32_t sideM, uint32_t count);
void groundMesh(std::span<render::ModelVertex> triangles, float scale, float u, float v); // normals and texture places of triangles that have their places
render::mat4 placedModel(render::float3 place, render::float3 degrees, render::float3 scale);
bool staysOnTile(const render::mat4& at, render::float3 low, render::float3 high, float side, float overhang);
// Whether a region, m, touches pieces and all of these are there. The pieces are in the order of x.
bool regionThere(std::span<const std::pair<world::Cell, bool>> pieces, int32_t sideM, double x0, double z0, double x1, double z1);
} // namespace nemi::fledge
