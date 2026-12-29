// The streets of a city that has a network of roads: traffic_net.fdg, for engine/game/TrafficRoads.cpp.
#pragma once
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

// `net` is a row as in engine/roads/RoadRows.h. `decks` has for each bridge or tunnel how many points its line has and then those. Gives how many pieces and
// junctions there are and then each, as traffic_net.fdg says; `pieceAt` and `junctionAt` get their number at each cell or stay -1, `sidewalk` marks cells.
// Empty: the network has no shape.
std::vector<Real> roadStreets(std::span<const Real> net, std::span<const std::string> kinds, int32_t wide, int32_t high, Real lane, int32_t parking,
                              std::span<const Real> decks, std::span<int32_t> pieceAt, std::span<int32_t> junctionAt, std::span<uint8_t> sidewalk);

} // namespace nemi::fledge
