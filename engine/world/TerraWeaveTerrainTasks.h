// What the owner of a large ground (TerraWeaveTerrainRuntime.h) has to do when it changes or the eye moves. In Fledge:
// engine/fledge/ground_tasks.fdg, engine/world/fledge/TerrainTasks.cpp.
#pragma once
#include "engine/mechanics/world/SpatialWorld.h"
#include "engine/render/SunShadowProjection.h"
#include "engine/render/TerraWeaveTerrainPatchRender.h"
#include "engine/world/TerraWeaveVegetationSoil.h"
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <utility>
#include <vector>

namespace nemi::terraweave {
using TerrainTileRevisions = std::map<world::Cell, uint64_t>;

// Which tiles one of the rectangles touches. With `edges` a common edge is enough. With `stepCm` a tile counts as far as the lattice reaches that it is
// made of.
std::vector<world::Cell> touchedTerrainTiles(std::span<const world::Cell> tiles, int32_t tileMetres, int32_t stepCm, std::span<const RectCm> rects, bool edges);
// The patches in an area, those next to its middle first, `most` at most.
std::vector<GrassPatch> nearestGrassPatches(const std::vector<GrassPatch>& patches, const RectCm& area, size_t most);
// Tiles that wait to be built, and those kept apart as nobody needs them now, after `needed` changed.
void replanTerrainQueue(const std::set<world::Cell>& needed, std::span<const world::Cell> resident, uint64_t revision, TerrainTileRevisions& pending,
                        TerrainTileRevisions& deferred);
struct SnowTileReservation {
    world::Cell cell;
    uint32_t firstId = 0;
    uint64_t triangles = 0;                               // it will have; not asked for tiles that nobody needs
    std::optional<std::pair<uint32_t, uint32_t>> current; // first ID and number of now
    bool legal = true, needed = true;
};
// Throws if tiles with fine snow cannot have the IDs that are kept for them: `each` IDs for a tile, first those that are needed.
void checkSnowReservations(std::span<const SnowTileReservation> tiles, uint32_t each, const world::SpatialWorld& spatial);
// The lowest and the highest height a tile is made of; nothing if that takes more than `remaining`, which gets smaller.
std::optional<std::pair<int32_t, int32_t>> terrainTileHeights(world::Cell cell, int32_t tileMetres, int32_t stepCm, size_t& remaining,
                                                              const std::function<int32_t(int64_t, int64_t)>& heightAt);
render::SunVsmWorldBounds terrainTileBounds(world::Cell cell, int32_t tileMetres, std::pair<int32_t, int32_t> heights, TerrainPatchRenderOriginCm origin);
// Adds changes of tiles that are gone; the same rectangle of a tile stays one.
void keepTerrainChanges(std::vector<TerrainPatchDirtyRegion>& kept, std::span<const TerrainPatchDirtyRegion> more);
} // namespace nemi::terraweave
