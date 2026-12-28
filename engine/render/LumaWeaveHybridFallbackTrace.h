#pragma once
#include <cstdint>
namespace nemi::render::hybrid {
struct alignas(16) FallbackTraceUniforms {
 float levels[16][4]{};
 float params[4]{}; // limit, epsilon, truncation, error
 uint32_t counts[4]{}; // queue capacity, levels, page mask, brick capacity
 uint32_t limits[4]{}; // steps
 float rows[3][4]{}; // camera-to-grid rigid transform
};
static_assert(sizeof(FallbackTraceUniforms)==352);
}
