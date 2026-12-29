// The recipes that TERRAWEAVE keeps in a map, for its generators. They are checked in Fledge: apps/editor/fledge/terraweave_ops.fdg.
#pragma once
#include "apps/editor/fledge/EditorOps.h"
#include "engine/world/TerraWeaveHeightmap.h"
#include "engine/world/TerraWeaveSparseTerrainAuthoring.h"
#include <vector>

namespace nemi::editor {

struct TerraWeaveRecipe {
    terraweave::TerrainSettings terrain;
    terraweave::LegacyHeightfieldOptions origin;
};
// `checked` is what the operations give; from a map comes `terraWeaveRecipe`.
inline TerraWeaveRecipe readTerraWeaveRecipe(const Json& checked) {
    TerraWeaveRecipe r;
    r.terrain.seed = uint64_t(checked.getInt("seed"));
    r.terrain.baseHeightCm = int32_t(checked.getInt("baseHeightCm"));
    r.terrain.reliefCm = int32_t(checked.getInt("reliefCm"));
    r.terrain.basePeriodCm = int32_t(checked.getInt("basePeriodCm"));
    r.terrain.octaves = uint32_t(checked.getInt("octaves"));
    r.origin.worldOriginXcm = checked.getInt("originXcm");
    r.origin.worldOriginZcm = checked.getInt("originZcm");
    r.origin.cellSizeCm = int32_t(checked.getInt("cellSizeCm"));
    return r;
}
inline TerraWeaveRecipe terraWeaveRecipe(const Json& saved) {
    return readTerraWeaveRecipe(fledge::editorStep("terraweave parts", "recipe", saved)["result"]);
}
// enabled, spacingCm, densityPermille, maxSlopePermille and seedOffset, all of them.
inline Json terraWeaveForest(const Json& saved) { return fledge::editorStep("terraweave parts", "forest", saved)["result"]; }

struct TerraWeaveSparse {
    int32_t chunkMetres, baseHeightCm;
    terraweave::EarthworksSnapshot soil;
    std::vector<world::Cell> chunks;
};
inline TerraWeaveSparse readTerraWeaveSparse(const Json& checked) {
    TerraWeaveSparse r{int32_t(checked.getInt("chunkMetres")), int32_t(checked.getInt("baseHeightCm")), {}, {}};
    r.soil.spacingCm = int32_t(checked.getInt("spacingCm"));
    r.soil.bedrockCm = -1000000;
    r.soil.revision = uint64_t(checked.getInt("revision"));
    const auto &tiles = checked["chunks"].items(), &points = checked["heights"].items();
    for (size_t i = 0; i + 1 < tiles.size(); i += 2) r.chunks.push_back({int32_t(tiles[i].integer()), 0, int32_t(tiles[i + 1].integer())});
    for (size_t i = 0; i + 2 < points.size(); i += 3)
        r.soil.heights.push_back({{points[i].integer(), points[i + 1].integer()}, int32_t(points[i + 2].integer())});
    return r;
}
inline TerraWeaveSparse terraWeaveSparse(const Json& saved) {
    return readTerraWeaveSparse(fledge::editorStep("terraweave parts", "sparse", saved)["result"]);
}

} // namespace nemi::editor
