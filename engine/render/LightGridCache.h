#pragma once
#include "StaticLightGrid.h"
#include <string>
#include <string_view>
namespace nemi::render {
// Versioned little-endian snapshot (lamp_grid.fdg). The owner must rebake when source assets change.
std::string encodeLightGrid(const StaticLightGrid& g,uint64_t recipeKey);
StaticLightGrid decodeLightGrid(std::string_view bytes,uint64_t recipeKey);
}
