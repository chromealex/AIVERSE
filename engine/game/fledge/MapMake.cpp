#include "engine/game/fledge/MapMake.h"
#include "engine/fledge/Call.h"
#include "engine/game/gen/GenNoise.h"

namespace nemi::fledge {
using detail::items;
using detail::ThreadMemory;

namespace {
::NoiseForm form(const gen::Fbm& f) {
    return {.octaves = f.octaves, .gain = f.gain, .ridged = f.ridged, .warp = f.warp, .blocky = f.value};
}
} // namespace

int32_t mapNoise(MapNoise kind, int64_t x, int64_t y, int64_t z, uint32_t seed, const gen::Fbm& f) {
    return nemi_fdg_map_noise(int32_t(kind), x, y, z, seed, form(f));
}
uint32_t mapHash(int32_t x, int32_t y, int32_t z, uint32_t seed) { return uint32_t(nemi_fdg_map_hash(x, y, z, seed)); }
uint32_t mapMix(uint32_t a) { return uint32_t(nemi_fdg_map_mix(a)); }
int32_t mapStep(int32_t from, int32_t to, int32_t x) { return nemi_fdg_map_step(from, to, x); }
int64_t mapRoot(int64_t a) { return nemi_fdg_map_root(a); }

std::vector<int32_t> mapDistances(int32_t wide, int32_t high, std::span<const uint8_t> sources, int32_t most) {
    const ThreadMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_map_distances(wide, high, items(sources), most));
}

} // namespace nemi::fledge
