#pragma once
#include "LumaWeaveHybridDirectionalRadiance.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridProbeQuery {
 float direction[4];
 uint32_t identity[4]; // revision low/high, frame, max age
 uint32_t range[4]; // candidate offset/count
};
struct alignas(16) HybridProbeCandidate {
 uint32_t index, cascade, pad0,pad1;
 float weight,visibility,pad2,pad3;
};
static_assert(sizeof(HybridProbeQuery)==48);
static_assert(sizeof(HybridProbeCandidate)==32);
// Host supplies spatial weights and independently established visibility.
// Finest valid cascade wins. Zero alpha denotes unavailable radiance.
// This is a directional approximation, not a certified irradiance integral.
}
