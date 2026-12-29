// Questions about one road of a network that is built already (engine/fledge/road_lines.fdg). `road` is its samples, seven numbers each.
#pragma once
#include <span>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

std::vector<Real> roadAt(std::span<const Real> road, Real s);       // the sample at a distance along the road
std::vector<Real> roadNearest(std::span<const Real> road, Vec2 p);  // how far along, how far to the right
// x, z and the height above the ground of each point of the deck of a bridge or a tunnel from s0 to s1; `length` is that of the road.
std::vector<Real> roadDeck(std::span<const Real> road, Real s0, Real s1, Real length);

} // namespace nemi::fledge
