#pragma once
#include "LumaWeaveHybridRadianceCache.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridDirectionalProbe {
 HybridRadianceProbe lobes[6];
};
struct alignas(16) HybridProbeUpdate {
 float radianceWeight[4],direction[4];
 uint32_t identity[4]; // revision low/high, frame, reserved
};
static_assert(sizeof(HybridDirectionalProbe)==192);
static_assert(sizeof(HybridProbeUpdate)==48);
// One invocation owns one probe. Updates are pre-binned into disjoint
// contiguous ranges by host; no atomic float accumulation required.
// Six cosine-weighted directional means, not spherical harmonics or a
// complete irradiance estimator. Host initializes probes and validates
// finite positive max weight, range payload and revision consistency.
}
