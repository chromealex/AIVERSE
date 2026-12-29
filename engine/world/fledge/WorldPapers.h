#pragma once
// The papers of a forest and of a horizon, written in Fledge: world_papers.fdg. TerraWeaveForestManifest.h and TerraWeaveHorizonManifest.h make the
// scenes from them.
#include "engine/data/Json.h"
#include "engine/world/TerraWeaveForestScene.h"
#include "engine/world/TerraWeaveHorizon.h"
#include "engine/world/TerraWeaveHorizonAdaptiveQuality.h"
#include "engine/world/TerraWeaveTreePresets.h"
#include <optional>
#include <utility>
#include <vector>

namespace nemi::world::papers {
struct Forest {
    terraweave::ForestSceneSettings settings;
    std::vector<terraweave::TerraWeaveForestScene::SunVsmForestCell> cells; // of a forest with an end
};
Forest readForest(const Json& manifest);
// Names and presets of the trees that have pictures of their bark and leaves; also looks whether there is a list of trees.
std::vector<std::pair<uint32_t, const terraweave::TreePreset*>> readPicturedTrees(const Json& forest, bool canRead);
std::vector<terraweave::RectCm> readClearings(const Json& list);

struct Horizon {
    terraweave::TerrainSettings terrain;
    terraweave::BiomeSettings biomes;
    terraweave::HorizonSettings settings;
};
// `forest`: null, or that of the same world, whose ground goes on.
Horizon readHorizon(const Json& horizon, const terraweave::ForestSceneSettings* forest);
struct HorizonLook {
    bool lumaForestCasters = false;
    std::optional<terraweave::HorizonPresentationQualityPreset> preset;
    std::optional<terraweave::HorizonAdaptiveQualityConfig> adaptive;
};
HorizonLook readHorizonLook(const Json& horizon);
std::optional<uint64_t> readHorizonStore(const Json& horizon, bool canRead); // which content its pictures were made for
} // namespace nemi::world::papers
