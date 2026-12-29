#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_words.h"
#include "engine/compute/shaders/generated/field_make.h"
#include "LumaWeaveHybridSdfBvh.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfVolumeGpuRay {float originMax[4],directionEpsilon[4];};
struct alignas(16) SdfVolumeGpuHit {float distanceValue[4];uint32_t status[4];};
struct alignas(16) SdfVolumeGpuTraceParams {
 float originVoxel[4],settings[4]; // scale, error, Lipschitz, reserved
 uint32_t counts[4]; // side, ray count, word offset, page flag
 uint32_t limits[4]; // iteration budget, word capacity
};
static_assert(sizeof(SdfVolumeGpuRay)==32);
static_assert(sizeof(SdfVolumeGpuHit)==32);
static_assert(sizeof(SdfVolumeGpuTraceParams)==64);
// Reference single-brick kernel. Host validates page identity, parameters,
// sample range, conservative errors and ray budget before dispatch.
// Status: 0 unknown, 1 candidate, 2 miss, 3 budget exhausted.
}
