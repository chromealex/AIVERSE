#pragma once
// Derived snow appearance, independent of the authoritative mass/physics.
// In Fledge: engine/fledge/snow_cover.fdg, engine/render/fledge/SnowCover.cpp.
// Six bounded terrain material buckets (0..5 centimetres); the optical
// conversion caps thickness at 5 cm. Never change substrate height here.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {
inline constexpr uint8_t snowTerrainMaxBucket=5;
uint8_t snowTriangleBucket(uint16_t a,uint16_t b,uint16_t c)noexcept;
// Exactly the collision grid diagonal/order: (a,c,b), (a,d,c).
bool snowTerrainBuckets(std::span<const uint16_t> depth,uint32_t resolution,std::vector<uint8_t>& out);
// Keeps an extra conservative 0.25 m for the existing vertex wind bound.
bool snowBuriesGrass(float maximumVerticalMetres,int32_t depthCm,bool windSway)noexcept;
} // namespace nemi::terraweave
