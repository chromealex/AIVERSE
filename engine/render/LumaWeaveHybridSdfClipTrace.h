#pragma once
#include "LumaWeaveHybridSdfClipLookup.h"
#include "LumaWeaveHybridSdfGpuVolumeTrace.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfClipTraceParams {
 uint32_t counts[4]; // rays, levels, pages, slots
 uint32_t limits[4]; // steps, words, expected revision low/high
 float settings[4]; // Lipschitz, additional error, reserved
};
static_assert(sizeof(SdfClipTraceParams)==48);
// Requires globally certified distance bounds, uniform brick cell count,
// immutable slots and independent expected identity and revision arrays. No local-only
// distance estimates: steps may cross brick boundaries.
}
