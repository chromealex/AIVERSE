// Movement lanes: for every pair of garrison buildings an A* path around
// obstacles and buildings is smoothed into a fixed-point Catmull-Rom spline and sampled into a
// polyline; parallel lanes are offset left/right of it (pulled back where they would hit an
// obstacle). Units sent between buildings are spread over the lanes round-robin and follow their
// lane strictly. Lanes regenerate when buildings or obstacles change. On planets there are lanes between buildings of
// the same body. The lines are Fledge: engine/fledge/lanes.fdg.
#include "Internal.h"
#include "engine/fledge/Call.h"
#include "engine/core/HashPrimitives.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
// What engine/fledge/lanes.fdg asks about the map: the answers go into the first three of its numbers.
struct Ways {
    enum { Door, Free, Snap, Up };
    const MapGrid& g;
    const Footprint* building = nullptr;
    Vec3 origin{};             // of the planet
    Real n[10]{};              // place, spacing, target, best


};
} // namespace

std::vector<int> connectingLanes(const World& w, Entity a, Entity b) {
    std::vector<int> out;
    // SIMD: exempt — endpoint matching selects indices for a stable, offset-ordered list.
    // GPU-TWIN: exempt — existing sparse lookup for an individual route query.
    for (size_t i = 0; i < laneNetwork(w).lanes.size(); ++i) {
        const Lane& l = laneNetwork(w).lanes[i];
        if ((l.a == a && l.b == b) || (l.a == b && l.b == a)) out.push_back(int(i));
    }
    std::stable_sort(out.begin(), out.end(), [&](int x, int y) { return std::abs(laneNetwork(w).lanes[size_t(x)].offset) < std::abs(laneNetwork(w).lanes[size_t(y)].offset); });
    return out;
}

std::vector<int> GameCore::lanesBetween(Simulation& sim, Entity a, Entity b) const {
    return connectingLanes(sim.world(), a, b);
}

} // namespace nemi::game
