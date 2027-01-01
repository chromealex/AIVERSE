// Calls of planet_plants.fdg.
#include "engine/view/game/GamePlanetFlora.h"
#include "engine/core/HashPrimitives.h"
#include "engine/fledge/Call.h"

namespace nemi::game {
void PlanetFlora::plant(const PlanetBody& body, const PlanetSurface& ground, int number) {
    const fledge::OrbGround g = ground.drawnGround();
    const uint64_t seed = fnv1a64(body.id);
    const OrbWoods woods{seed, seed ^ (uint64_t(number) << 48), body.floraDensity, body.floraScale, body.seaLevel};
    const fledge::detail::ThreadMemory memory;
    const fl_arr_OrbPlant all = nemi_fdg_orb_plants(g.cells, g.k, g.radius, fledge::detail::items(g.heights), fledge::detail::items(ground.corners()),
                                                    fledge::detail::items(ground.flags()), woods);
    for (const OrbPlant& p : std::span(all.ptr, size_t(all.len)))
        instances_.push_back({number, p.kind, {p.local.x, p.local.y, p.local.z}, {p.up.x, p.up.y, p.up.z}, p.turn, p.size});
}
} // namespace nemi::game
