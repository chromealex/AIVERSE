#pragma once
#include "LumaWeaveDdgiSpatialIndex.h"
#include "LumaWeaveHybridRadianceQuery.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiSpatialLookupUniforms {
 uint32_t counts[4]{}; // queries, cells, indices, surfaces
 uint32_t identity[4]{}; // grid slot, geometry revision low/high, candidate cap
 float params[4]{}; // cell size, minimum facing
};
static_assert(sizeof(DdgiSpatialLookupUniforms)==48);
}
