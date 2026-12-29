// Shared render recipe built on the CPU-only species schema.
#pragma once
#include "engine/world/TerraWeaveForestSpeciesProfile.h"
#include "engine/render/TerraWeaveBotanicalForest.h"
namespace nemi::world {
struct ForestSpeciesRecipe {
    terraweave::TreeProfile profile;
    uint64_t seed=0;
    terraweave::ArborMeshSettings mesh{8,true};
    const terraweave::TreePreset* preset=nullptr;
};
inline ForestSpeciesRecipe forestSpeciesRecipe(const ForestSpeciesProfile& source){
    return {source.profile,source.seed,source.preset?terraweave::botanicalArborMeshSettings(*source.preset):terraweave::ArborMeshSettings{8,true},source.preset};
}
inline ForestSpeciesRecipe parseForestSpeciesRecipe(const Json& def){return forestSpeciesRecipe(parseForestSpeciesProfile(def));}
} // namespace nemi::world
