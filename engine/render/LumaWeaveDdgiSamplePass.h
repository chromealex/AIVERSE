#pragma once
#include "LumaWeaveDdgiVisibility.h"
#include "LumaWeaveHybridRadianceQuery.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiSampleUniforms {
 uint32_t dims[4]{},irrTile[4]{},visTile[4]{},identity[4]{};
 float originSpacing[4]{},params[4]{};
};
static_assert(sizeof(DdgiSampleUniforms)==96);
}
