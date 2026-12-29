// Immutable, CPU-authored terrain LOD. Physics keeps the original TerrainPatch.
// Every tier retains every full-resolution outer edge vertex (no skirts).
#pragma once
#include "engine/world/TerraWeaveTerrainPatch.h"
#include "engine/render/Model.h"
#include <array>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {
struct TerrainPatchLodLevel {
    uint32_t stride=0,triangles=0;
    float errorMetres=0,maxPixels=0;
};
// Call after smoothing source normals/UVs and before upload. Only the exact
// full-resolution patch triangulation is accepted; existing LODs are rejected.
// Invalid source input leaves all model values unchanged.
// Made in engine/fledge/ground_levels.fdg.
std::vector<TerrainPatchLodLevel> appendTerrainPatchLods(
        render::Model& model,const TerrainPatch& patch,float targetErrorPixels=1.5f);
} // namespace nemi::terraweave
