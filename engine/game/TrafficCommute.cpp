// How the citizens get to work and back (rules traffic.population: car / bus shares, Traffic.h). A trip is a
// chain of legs: on foot to the door; or to the bus stop, on the bus, from its stop to the door; or the drive in his
// own car. Unseen, a leg is a straight line with a speed and an arrival time. Near a hero it is the real thing:
//  - on foot he walks the shortest sidewalk route of the whole map (A*: round a river to its bridge);
//  - a driver's car stands at the kerb next to the house / the workplace; he pulls out of the parking lane, drives
//    the junction graph to his address (exitToward), pulls up at the kerb there, gets out and walks to the door;
//  - a bus rider walks to the stop near his door and waits; a bus that calls there takes him, and one that calls at
//    the stop near his destination lets him off (the buses have no lines: any of them will do).
// Fixed maths only, entity-index order, randomness from sim.rng().
#include "Traffic.h"
#include "TrafficInternal.h"
#include "Systems.h"
#include "Mech.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace nemi::game {
using namespace detail;
namespace tl = lib::mechanics;

namespace {
} // namespace

// The nearest sidewalk cell; with `mainFirst` one of the city's connected sidewalks when there is one in range (a
// door onto a park path or a fenced yard nobody could walk to).
int trSidewalkNear(const TrafficData& T, Vec2 p, int radius, bool mainFirst) { return fledge::pavementNear(T, p, radius, mainFirst); }

// Per stop the sidewalk cell people wait on; per place its bus stop and the kerb its cars stand at.
void trSetupCommute(TrafficData& T) {
    T.stopCell.assign(T.stops.size(), -1);
    for (size_t i = 0; i < T.stops.size(); ++i) T.stopCell[i] = trSidewalkNear(T, T.stops[i].kerb, 3, true);
    const TrafficPopulationRules& pr = T.rules.population;
    for (auto& pl : T.places) {
        Real best = pr.stopRange * pr.stopRange;
        for (size_t i = 0; i < T.stops.size(); ++i) {
            if (T.stopCell[i] < 0) continue;
            const Real d = (T.stops[i].kerb - pl.pos).lengthSq();
            if (d < best) { best = d; pl.stop = int32_t(i); }
        }
        const auto d = fledge::roadDoor(T, pl.pos, 8);
        pl.piece = d.road;
        if (d.road >= 0) { pl.along = d.along; pl.dir = int8_t(d.way); }   // the place's side of the road
    }
}

// ----------------------------------------------------------------- on foot

// ----------------------------------------------------------------- by bus

// ----------------------------------------------------------------- bus lines

// ----------------------------------------------------------------- by car

} // namespace nemi::game
