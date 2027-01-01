// Calls of planet_sight.fdg.
#include "PlanetSight.h"
#include "Call.h"

namespace nemi::fledge {
using detail::SmallMemory;
using detail::copiedAs;
using detail::items;
using detail::pick;
using detail::value;

std::vector<int32_t> planetSeen(const SightGlobe& g, Vec3 at, Vec3 eye, Real sight, Real up, bool hides, std::span<const uint8_t> lit, bool tiles) {
    const SmallMemory memory;
    return copiedAs<int32_t>(pick<Real>(nemi_fdg_planet_sight_seen, nemi_fdg_planet_sight_seen_float)(
        g.w, g.base, g.side, items(g.edges), items(g.corner), value(g.middle), value(g.radius), value(g.size), items(g.ways), items(g.places), items(g.walls),
        items(g.squares), items(std::span(&at.x, 3)), items(std::span(&eye.x, 3)), value(sight), value(up), hides, items(lit), tiles));
}
std::vector<int32_t> planetSightRenew(int32_t w, std::span<const uint8_t> dig, std::span<uint8_t> wasDig, Real rock, SightWalls now, SightWalls before,
                                      std::span<Real> walls, std::span<Real> squares, std::span<uint8_t> marks) {
    const SmallMemory memory;
    return copiedAs<int32_t>(pick<Real>(nemi_fdg_planet_sight_renew, nemi_fdg_planet_sight_renew_float)(
        w, items(dig), items(wasDig), value(rock), items(now.cells), items(now.highs), items(before.cells), items(before.highs), items(walls), items(squares),
        items(marks)));
}

} // namespace nemi::fledge
