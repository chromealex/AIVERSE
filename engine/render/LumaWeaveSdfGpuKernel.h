#pragma once
#include <array>
#include <cstdint>
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuRay { float origin[4]{},direction[4]{}; };
struct alignas(16) SdfGpuHit { float trace[4]{},normal[4]{}; };
struct alignas(16) SdfGpuTraceUniforms {
 float levels[16][4]{};
 float params[4]{}; // distance, epsilon, truncation, error
 uint32_t counts[4]{}; // ray count, level count, table mask, physical capacity
 uint32_t limits[4]{}; // steps, remaining reserved
 float rows[3][4]{};    // only for rays of the fallback queue
};
static_assert(sizeof(SdfGpuRay)==32&&sizeof(SdfGpuHit)==32&&sizeof(SdfGpuTraceUniforms)==352);
}
