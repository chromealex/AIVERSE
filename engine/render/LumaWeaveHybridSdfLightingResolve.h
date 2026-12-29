#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/field_trace.h"
#include <cstdint>
#include <cmath>
#include <limits>
#include <optional>
#include <vector>
#include <algorithm>
#include <array>
#include <string>
#include "LumaWeaveHybridSdfGpuVolumeTrace.h"
namespace nemi::render::hybrid {
struct alignas(16) SdfLightingEvidence {
 float distanceNormal[4];
 uint32_t validity[4]; // visibility known, occluded, normal valid, bracket valid
};
static_assert(sizeof(SdfLightingEvidence)==32);
// Only consume completed refined hits. Unknown evidence must fall back,
// never imply visibility. Bracket evidence is usable for binary occlusion,
// not certified nearest-hit radiance or material lookup.
}
