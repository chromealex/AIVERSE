// TerraWeave far-forest impostor: bake a deterministic tree silhouette
// into RGBA8, then render ONE camera-facing alpha-masked quad per tree.
// CPU-only construction; upload through standard render::uploadModel.
#pragma once

#include "engine/world/TerraWeaveArbor.h"
#include "engine/render/Model.h"
#include <cstdint>
#include <memory>

namespace nemi::terraweave {

struct ArborBillboardSettings {
    uint32_t width = 128;
    uint32_t height = 256;
    uint32_t margin = 5;
};

std::unique_ptr<render::Model> makeArborBillboardModel(const TreeProfile& profile, uint64_t seed, ArborBillboardSettings settings = {});

} // namespace nemi::terraweave
