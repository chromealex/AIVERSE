#pragma once
// Grains that stand on the heights of a picture: engine/fledge/relief_rays.fdg. The nearest of both to the eye, never the sum of two hits.
#include "MacroAnalytic.h"
#include "MacroReliefRay.h"

namespace nemi::render::macro {

enum class CompositeSurface : uint8_t { Base, Substrate, Grain };
struct CompositeReliefHit {
    CompositeSurface surface=CompositeSurface::Base;
    ReliefRayStatus substrateStatus=ReliefRayStatus::Miss;
    ReliefRayHit substrate{};
    AnalyticHit grain{};
    bool grainBudgetLimited=false;
    double rayMetres=0;
};

// A grain is as high as the ground below its middle, and lower where both would be above the greatest height of the material. If the ray needs too many cells of
// grains, it gets the ground alone; if it needs too many texels, the flat surface.
CompositeReliefHit intersectCompositeRelief(const MaterialProfile& p,const NormalHeightTile& tile,const ReliefRay& ray) noexcept;

} // namespace nemi::render::macro
