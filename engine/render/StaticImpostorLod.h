// Generic far LOD for static models: two crossed alpha-masked cards with a
// baked front (+Z) and side (+X) silhouette of the finest mesh. Built on the
// CPU at import time, appended as the last ModelLod of the base mesh, so it
// is an ordinary mesh: instancing, shadows and LOD cross-fade keep working.
// The pictures are made in engine/fledge/model_cards.fdg.
// Opt-in per asset: "<model>.batching.json" {"impostor": {"maxPixels": 20}}.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/ImpostorMaskBounds.h"
#include <string>

namespace nemi::render {

struct StaticImpostorSettings {
    float maxPixels = 20.f; // switch to cards below this projected size
    int tile = 256;         // texels per card (height); width follows aspect
    ImpostorFit fit = ImpostorFit::Auto;
};

// Returns false (model unchanged) when the asset is not a single rigid node
// whose mesh already has an authored or generated LOD chain.
bool appendStaticImpostorLod(Model& m, StaticImpostorSettings s = {}, std::string* why = nullptr);

} // namespace nemi::render
