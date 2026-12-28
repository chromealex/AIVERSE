#pragma once
#include "LumaWeaveHybridSdfClipmap.h"
#include <string>
namespace nemi::render::hybrid {
struct alignas(16) SdfGpuClipLookupLevel {
 float originVoxel[4]; // regional origin of first brick, voxel size
 uint32_t layout[4]; // side, page offset, brick cells, reserved
};
static_assert(sizeof(SdfGpuClipLookupLevel)==32);
// Host certifies immutable page/slot ownership and expected revisions.
// Return finest valid page covering point; unknown if none.
}
