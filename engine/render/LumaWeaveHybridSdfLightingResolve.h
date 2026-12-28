#pragma once
#include "LumaWeaveHybridSdfTraceSurfacePipeline.h"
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
