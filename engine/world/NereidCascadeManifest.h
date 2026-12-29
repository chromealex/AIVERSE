// NEREID optional WorldScene waterfall/cascade authoring manifest.
// Same game-independent ECS geometry can also arrive as a read-only snapshot.
#pragma once
#include "engine/world/NereidCascadeScene.h"
#include "engine/world/NereidWaterManifest.h"
#include <string>
#include <vector>

namespace nemi::world {

struct NereidCascadeManifest {
    std::vector<NereidCascadeSource> sources;
    uint32_t maxUploadsPerFrame=2;
};

// engine/fledge/water_files.fdg; throws JsonError.
NereidCascadeManifest parseNereidCascadeManifest(const Json& root);
} // namespace nemi::world
