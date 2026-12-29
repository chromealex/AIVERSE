#ifndef NEMI_ENGINE_RENDER_HYBRID_AO_RECEIVER_REGION_H_INCLUDED
#define NEMI_ENGINE_RENDER_HYBRID_AO_RECEIVER_REGION_H_INCLUDED
#pragma once
#include <array>

namespace nemi::render::hybrid {
// A horizontal column or bounded 3D box of certified RECEIVERS in render-space metres.
// The producer must prove every possible occluder in the expanded column,
// including beyond the resident receiver bounds. Never a camera frustum.
// Disabled is the legacy complete-scene contract.
struct HybridAoReceiverRegion {
 bool enabled{},boundedY{};
 std::array<float,2> yBounds{};
 std::array<float,4> bounds{}; // minX,minZ,maxX,maxZ, strict interior
 float halo{}; // producer proof only; shaders clip receivers, not geometry
 bool valid()const noexcept; // engine/fledge/ao_policy.fdg
 bool operator==(const HybridAoReceiverRegion&)const=default;
 bool contains(float x,float y,float z)const noexcept;
};
double hybridAoRegionMinHalo(float radius,float bias,float epsilon,float distanceError,float boundsPadding) noexcept;
bool validHybridAoReceiverYBounds(const float (&b)[4]) noexcept;
bool validHybridAoReceiverBounds(const float (&b)[4]) noexcept;
}

#endif // NEMI_ENGINE_RENDER_HYBRID_AO_RECEIVER_REGION_H_INCLUDED
