#include "engine/roads/fledge/RoadLines.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<Real> roadAt(std::span<const Real> road, Real s) {
    const ThreadMemory memory;
    return copiedAs<Real>(pick<Real>(nemi_fdg_road_at, nemi_fdg_road_at_float)(items(road), value(s)));
}
std::vector<Real> roadNearest(std::span<const Real> road, Vec2 p) {
    const ThreadMemory memory;
    return copiedAs<Real>(pick<Real>(nemi_fdg_road_nearest, nemi_fdg_road_nearest_float)(items(road), value(p.x), value(p.y)));
}
std::vector<Real> roadDeck(std::span<const Real> road, Real s0, Real s1, Real length) {
    const ThreadMemory memory;
    return copiedAs<Real>(pick<Real>(nemi_fdg_road_deck, nemi_fdg_road_deck_float)(items(road), value(s0), value(s1), value(length)));
}

} // namespace nemi::fledge
