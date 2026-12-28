#pragma once
#include "LumaWeaveHybridSdfGpuGenerate.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuHeightParams {
 float originVoxel[4]; // brick origin xyz, voxel size
 float grid[4]; // terrain x,z origin, step, conservative slope
 uint32_t counts[4]; // brick side, samples, terrain width, terrain height
 float error[4]; // conservative numerical + source error, remaining reserved
};
static_assert(sizeof(SdfGpuHeightParams)==64);
// Host validates buffer lengths, finite FP32 inputs, slope/error bounds,
// regional coverage and dispatch dimensions. Output is interval, not exact SDF.
}
