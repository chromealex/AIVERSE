#pragma once
// Stage 20P3: compact active receiver mapping rows without dropping
// ordinary/grid history or separating a point mapping from its inverse.
#include "MacroSurfaceRayPlanarSchedule.h"
#include <array>
#include <cstddef>

namespace nemi::render::macro {
inline constexpr uint32_t maxSurfaceRayTriangleLargeFaces=16;
inline constexpr size_t maxSurfaceRayTriangleLargeMappingRows=8;
inline constexpr uint32_t maxSurfaceRayTriangleCompetitorTests=18u*2u*maxSurfaceRayPlanarAdaptiveSites;
uint32_t surfaceRayTriangleLargeSiteCap(uint32_t viewCap,uint32_t faces)noexcept;
} // namespace nemi::render::macro
