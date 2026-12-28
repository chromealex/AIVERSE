#pragma once
#include "LumaWeaveHybridSdfGpuGenerate.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuPlanetParams {
 float originVoxel[4]; // planet-relative Cartesian brick origin, voxel
 float settings[4]; // base radius, minimum radius, angular slope, error
 uint32_t counts[4]; // brick side, samples, face width, reserved
};
static_assert(sizeof(SdfGpuPlanetParams)==48);
// Six contiguous square faces in SdfCubeFace order, radial offsets in metres.
// Host certifies full coverage, interpolation error, and FP32 radial precision.
}
