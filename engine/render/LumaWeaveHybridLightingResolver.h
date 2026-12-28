#pragma once
#include "LumaWeaveHybridSdfLightingResolve.h"
namespace nemi::render::hybrid {
// All inputs refer to the same ray, world, view and frame.
// Radiance is linear HDR, alpha is confidence in [0,1].
struct alignas(16) HybridLightingInput {
 float screenRadiance[4],cacheRadiance[4],environmentRadiance[4];
 uint32_t screenVisibility[4]; // known, occluded, nearest radiance certified, reserved
};
struct alignas(16) HybridLightingOutput {
 float radiance[4];
 uint32_t visibility[4]; // known, occluded, radiance source, conflict
};
static_assert(sizeof(HybridLightingInput)==64);
static_assert(sizeof(HybridLightingOutput)==32);
}
