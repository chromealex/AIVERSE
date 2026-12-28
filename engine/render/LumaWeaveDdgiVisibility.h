#pragma once
#include "LumaWeaveDdgiAtlas.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiVisibilityUniforms {
 uint32_t tile[4]{},batch[4]{};
 float params[4]{}; // trace distance, directional exponent
};
static_assert(sizeof(DdgiVisibilityUniforms)==48);
}
