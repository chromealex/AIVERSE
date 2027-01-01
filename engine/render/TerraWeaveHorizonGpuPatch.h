// TerraWeave Horizon incremental GPU atlas updates.
//
// Planner is pure CPU and acts only when scene geometry is byte-for-byte
// equivalent at the data-model level. The render owner calls updateTexture()
// through the existing gfx::Device interface. All other edits fall back to
// the ordinary full model upload (no backend fork, no silent geometry drift).
#pragma once

#include "engine/world/TerraWeaveHorizon.h"
#include "engine/render/Model.h"
#include "engine/gfx/Gfx.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::terraweave {

struct HorizonAtlasUploadRect {
    uint32_t x = 0, y = 0, width = 0, height = 0;
};

struct HorizonAtlasUploadPlan {
    std::vector<HorizonAtlasUploadRect> regions;
    size_t updatedBytes = 0;
    size_t changedTiles = 0;
};

bool horizonCanReuseHorizonLayout(const HorizonBake& oldBake, const HorizonBake& nextBake);

// Old atlas-only API retains strict geometry equivalence; a separate
// terrain-vertex planner may reuse the same index/cluster layout while
// vertex heights, normals and colours change.
bool horizonCanReuseModelGeometry(const HorizonBake& oldBake, const HorizonBake& nextBake);

// Returns nullopt if geometry cannot be safely reused or updateTexture
// would upload a large fraction of the atlas / issue too many mip regenerations.
// An empty plan means the current GPU model already contains the correct data.
std::optional<HorizonAtlasUploadPlan> planHorizonAtlasUpload(
    const HorizonBake& oldBake, const HorizonBake& nextBake,
    uint32_t atlasTilePixels, size_t maxTextureUpdates=6,
    uint32_t maxUploadPercent=25, bool allowTerrainVertexChanges=false);

bool applyHorizonAtlasUpload(gfx::Device& device, render::Model& resident, const HorizonBake& updated, const HorizonAtlasUploadPlan& plan);

} // namespace nemi::terraweave
