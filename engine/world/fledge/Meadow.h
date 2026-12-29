// What Meadow.cpp and engine/render/fledge/GrassPatch.cpp give of a meadow to Fledge.
#pragma once
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveGrassSpecies.h"

namespace nemi::terraweave {
MeadowRules meadowRules(const GrassMeadow& m);
std::vector<int32_t> meadowNumbers(const GrassMeadow& m); // 28 for each kind, in the order of `_NAMES` in meadow.fdg
}
