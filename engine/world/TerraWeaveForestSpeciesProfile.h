// Shared CPU-only authored ARBOR profile and seed. No render dependency.
#pragma once
#include "engine/data/Json.h"
#include "engine/world/TerraWeaveTreePresets.h"
namespace nemi::world {
struct ForestSpeciesProfile {
    terraweave::TreeProfile profile;
    uint64_t seed=0;
    const terraweave::TreePreset* preset=nullptr;
};
// Throws JsonError. The reader is engine/fledge/world_papers.fdg.
ForestSpeciesProfile parseForestSpeciesProfile(const Json& def);
// The same with how the forest of a world plants it.
struct PlantedForestSpecies {
    ForestSpeciesProfile kind;
    uint32_t weight=1, biomeMask=0;
    int32_t maxSlopePermille=800;
};
PlantedForestSpecies parsePlantedForestSpecies(const Json& def,bool planted=true);
} // namespace nemi::world
