#pragma once
#include "LumaWeaveHybridSdfTriangle.h"
#include <cstdint>
#include <string>
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuTriangle {float a[4],b[4],c[4];};
static_assert(sizeof(SdfGpuTriangle)==48);
// Reference kernel uses exhaustive triangles, not BVH. Host must bound work,
// validate finite brick-local inputs and supply conservative FP32 error.
inline bool validSdfGpuWork(uint32_t side,uint32_t triangles,uint64_t maxEvaluations){
 return side>=7&&side<=35&&triangles&&uint64_t(side)*side*side<=maxEvaluations/triangles;
}
}
