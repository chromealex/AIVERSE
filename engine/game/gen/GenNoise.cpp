// The noise is in engine/fledge/map_noise.fdg.
#include "GenNoise.h"
#include "engine/core/HashPrimitives.h"
#include "engine/game/fledge/MapMake.h"

namespace nemi::gen {
using fledge::MapNoise;

uint32_t hash32(uint32_t a) { return fledge::mapMix(a); }
uint64_t mix64(uint64_t z) { return splitMix64(z); }
uint32_t hashCoords(int32_t x, int32_t y, int32_t z, uint32_t seed) { return fledge::mapHash(x, y, z, seed); }

int32_t valueNoise2(int64_t x, int64_t y, uint32_t seed) { return fledge::mapNoise(MapNoise::Value, x, y, 0, seed, {}); }
int32_t gradNoise2(int64_t x, int64_t y, uint32_t seed) { return fledge::mapNoise(MapNoise::Slope, x, y, 0, seed, {}); }
int32_t gradNoise3(int64_t x, int64_t y, int64_t z, uint32_t seed) { return fledge::mapNoise(MapNoise::Slope3, x, y, z, seed, {}); }
int32_t fbm2(int64_t x, int64_t y, uint32_t seed, const Fbm& p) { return fledge::mapNoise(MapNoise::Layers, x, y, 0, seed, p); }
int32_t fbm3(int64_t x, int64_t y, int64_t z, uint32_t seed, const Fbm& p) { return fledge::mapNoise(MapNoise::Layers3, x, y, z, seed, p); }

int32_t smoothstepQ(int32_t e0, int32_t e1, int32_t x) { return fledge::mapStep(e0, e1, x); }
int64_t isqrt(int64_t v) { return fledge::mapRoot(v); }

} // namespace nemi::gen
