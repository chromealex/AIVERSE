#pragma once
#include "LumaWeaveHybridCompactAtlas.h"
#include <optional>
namespace nemi::render::hybrid {
struct DepthScratchPlan {
 uint32_t width[2]{},height[2]{};
 uint64_t bytes{};
};
// Level zero can be packed directly from the original depth source.
// Remaining levels alternate between two non-aliasing scratch images.
std::optional<DepthScratchPlan> planDepthScratch(const CompactAtlas& atlas,uint64_t budget);
}
