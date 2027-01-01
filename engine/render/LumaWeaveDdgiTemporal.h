#pragma once
#include "LumaWeaveDdgiAtlas.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiTemporalUniforms {
 uint32_t extent[4]{}; // width,height,reset,visibility mode
 uint32_t tile[4]{}; // stride,columns,first updated,updated count
 float params[4]{}; // hysteresis, change threshold, fast hysteresis, unknown decay
};
static_assert(sizeof(DdgiTemporalUniforms)==48);
}
