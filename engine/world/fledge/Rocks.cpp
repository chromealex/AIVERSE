#include "engine/world/fledge/Rocks.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveRocks.h"
#include <exception>

namespace nemi::fledge {
using namespace terraweave;

uint32_t rockKind(int64_t cellX, int64_t cellZ, uint64_t seed, uint32_t kinds) {
    return uint32_t(nemi_fdg_rock_kind(cellX, cellZ, seed, int32_t(kinds)));
}

// What the functions of the caller throw waits here until the Fledge call is over.
struct RockSearch {
    const RockHeightSource& height;
    const RockPlacementFilter& accept;
    std::vector<RockInstance> out;
    std::exception_ptr thrown;
};

static int32_t groundOf(void* user, int64_t x, int64_t z) {
    auto& search = *static_cast<RockSearch*>(user);
    if (search.thrown) return INT32_MIN;
    try {
        return search.height(x, z).value_or(INT32_MIN);
    } catch (...) {
        search.thrown = std::current_exception();
        return INT32_MIN;
    }
}
static void keep(void* user, RockSpot s) {
    auto& search = *static_cast<RockSearch*>(user);
    if (search.thrown) return;
    const RockInstance at{s.key, uint32_t(s.kind), uint32_t(s.turn), s.x, s.z, s.ground, s.radius, uint32_t(s.burial)};
    try {
        if (!search.accept || search.accept(at)) search.out.push_back(at);
    } catch (...) {
        search.thrown = std::current_exception();
    }
}

std::vector<RockInstance> scatteredRocks(const RectCm& b, const RockScatterSettings& s, const RockHeightSource& height, const RockPlacementFilter& accept) {
    const detail::ThreadMemory memory;
    RockSearch search{height, accept, {}, {}};
    nemi_fdg_rocks(b.minX, b.minZ, b.maxX, b.maxZ,
        {.seed = s.seed, .spacing = s.spacingCm, .thin = s.radiusMinCm, .thick = s.radiusMaxCm, .density = int32_t(s.densityPermille), .kinds = int32_t(s.variants),
         .steep = int32_t(s.maxSlopePermille), .burial = int32_t(s.burialPermille)},
        {groundOf, &search}, {keep, &search});
    if (search.thrown) std::rethrow_exception(search.thrown);
    return std::move(search.out);
}
} // namespace nemi::fledge
