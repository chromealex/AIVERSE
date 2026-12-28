#pragma once
#include "LumaWeaveHybridSdfBvh.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuBvhParams {
 float originVoxel[4];uint32_t counts[4];uint32_t limits[4];
};
static_assert(sizeof(SdfGpuBvhParams)==48);
// Negative output is unknown, never a signed interior distance.
// Host validates buffer extents and supplies arithmetic error bounds.
inline bool validSdfBvhWork(uint32_t side,uint32_t visits,uint64_t budget){
 return side>=7&&side<=35&&visits&&uint64_t(side)*side*side<=budget/visits;
}
}
