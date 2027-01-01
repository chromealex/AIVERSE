// NEREID opt-in WorldScene JSON presentation manifest.
// This parser is not an authoritative ECS loader; native games may instead
// provide an ECS snapshot via WorldScene::setNereidSurfaces.
#pragma once
#include "engine/world/NereidWaterScene.h"
#include "engine/world/NereidContactManifest.h"
#include "engine/data/Json.h"
#include "engine/core/FixedMath.h"
#include <string>
#include <vector>
#include <algorithm>

namespace nemi::world {
struct NereidManifest {
    std::vector<NereidSceneSurface> surfaces;
    uint32_t maxUploadsPerFrame=2;
    size_t maxEstimatedUploadBytes=8u*1024u*1024u;
    float visibilityRange=0;
    bool asyncPrepare=false;
    size_t maxStagingBytes=16u*1024u*1024u;
};

// engine/fledge/water_files.fdg; throws JsonError.
NereidManifest parseNereidWaterManifest(const Json& root);
} // namespace nemi::world
