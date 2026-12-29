// NEREID Stage 44: optional static JSON authoring of visual confluences.
// Validates references against explicit water source IDs before WorldScene
// construction; no ECS entity creation or water-state mutation.
#pragma once
#include "engine/world/NereidConfluenceScene.h"
#include "engine/world/NereidWaterManifest.h"
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace nemi::world {
struct NereidConfluenceManifest {
    std::vector<NereidConfluenceSource> sources;
};

// Manifest-only style. This is intentionally separate from the ECS snapshot
// adapter: JSON numbers are scene IDs, not generation-safe ECS Entity IDs.
// Disabled definitions are valid authoring entries but omitted from the
// active read-only scene. engine/fledge/water_files.fdg; throws JsonError.
NereidConfluenceManifest parseNereidConfluenceManifest(const Json& root,const std::vector<NereidSceneSurface>& waterBodies);
} // namespace nemi::world
