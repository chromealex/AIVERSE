// Ground of maps made from a seed, in Fledge: noise (map_noise.fdg), distances (map_ground.fdg). For the GPU twins and their tests; the maker
// of maps (map_maker.fdg) uses the same modules. Whole numbers with 16 bits after the point, the same on every machine.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::gen {
struct Fbm;
} // namespace nemi::gen

namespace nemi::fledge {

enum class MapNoise : int32_t { Value, Slope, Slope3, Layers, Layers3 };
int32_t mapNoise(MapNoise kind, int64_t x, int64_t y, int64_t z, uint32_t seed, const gen::Fbm& form);
uint32_t mapHash(int32_t x, int32_t y, int32_t z, uint32_t seed);
uint32_t mapMix(uint32_t a);
// 0 at `from`, 65536 at `to`.
int32_t mapStep(int32_t from, int32_t to, int32_t x);
int64_t mapRoot(int64_t a);
// Steps of a king from each cell to the nearest source, `most` at most.
std::vector<int32_t> mapDistances(int32_t wide, int32_t high, std::span<const uint8_t> sources, int32_t most);

} // namespace nemi::fledge
