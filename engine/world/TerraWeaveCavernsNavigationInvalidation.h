#pragma once
// Stage41: coordinate projection of immutable cave dirty bounds into each
// registered solver's cache. Used by grid A*, HPA* clusters, flow fields,
// hybrid, custom graph backends and existing native nav::Mesh tile invalidation.
#include "engine/world/TerraWeaveCavernsNavigationAdapters.h"
#include "engine/world/TerraWeaveCavernsNavigationPublication.h"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace nemi::terraweave::caverns {
struct CaveGraphDirtyRange {
    CaveGraphCell min{},max{}; // INCLUSIVE
};
std::optional<CaveGraphDirtyRange> caveGraphDirtyRange(CaveDirtyBounds b,const CaveGraphGrid& grid,int32_t haloCells=1);
struct CaveClusterDirtyRange {
    CaveGraphCell min{},max{}; // inclusive 3D HPA cluster positions
};
std::optional<CaveClusterDirtyRange> caveHpaDirtyClusters(CaveDirtyBounds b,const CaveGraphGrid& grid,uint32_t clusterCells=16,int32_t haloCells=1);
// Existing native nav::Mesh is a 2.5D multi-span projection. It handles
// every underground level in its columns and refreshes only touched tiles.
// This function marks a conservative one-column ring; the owner's next
// refresh(source) uses the same published cave SDF provider.
bool markCaveNativeNavDirty(nav::Mesh& mesh,const CaveNavConfig& cfg,CaveDirtyBounds bounds,int32_t haloColumns=1);
} // namespace nemi::terraweave::caverns
