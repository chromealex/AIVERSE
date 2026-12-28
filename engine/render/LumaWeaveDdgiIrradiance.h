#pragma once
#include "LumaWeaveDdgiAtlas.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiIrradianceUniforms {
 uint32_t layout[4]{}; // resolution,stride,columns,probe count
 uint32_t batch[4]{}; // first,updated,rays per probe,reserved
};
static_assert(sizeof(DdgiIrradianceUniforms)==32);
}
