// The shape of a network of roads as rows of numbers: road_net.fdg, road_rows.fdg. engine/roads/RoadNet.h is what other
// code uses. `S` is Fixed or FloatReal.
#pragma once
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi::fledge {

// `ground` gives the height at a place of the map, or is empty. `issues` gets what is wrong with the network. The first number
// of the result means nothing.
template <class S>
std::vector<S> roadShapeRow(std::span<const S> net, std::span<const std::string> kinds, const std::function<S(BasicVec2<S>)>& ground,
                            std::vector<std::string>& issues);

// What the network covers on flat ground: for each cell 0 nothing, 1 carriageway, 2 sidewalk or shoulder, 3 junction.
template <class S>
std::vector<uint8_t> roadCells(std::span<const S> net, std::span<const std::string> kinds, int wide, int high);

} // namespace nemi::fledge
