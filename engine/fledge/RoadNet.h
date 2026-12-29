// The shape of a network of roads as rows of numbers: road_net.fdg, road_rows.fdg. engine/roads/RoadNet.h is what other
// code uses. `S` is Fixed or FloatReal.
#pragma once
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include "engine/core/Fixed.h"

namespace nemi { struct JsonRows; }

namespace nemi::fledge {

// `ground` gives the height at a place of the map, or is empty. `issues` gets what is wrong with the network. The first number
// of the result means nothing.
template <class S>
std::vector<S> roadShapeRow(std::span<const S> net, std::span<const std::string> kinds, const std::function<S(BasicVec2<S>)>& ground,
                            std::vector<std::string>& issues);

// What the network covers on flat ground: for each cell 0 nothing, 1 carriageway, 2 sidewalk or shoulder, 3 junction.
template <class S>
std::vector<uint8_t> roadCells(std::span<const S> net, std::span<const std::string> kinds, int wide, int high);

// The network after a change in the editor, and what was made: road_edit.fdg says how the rows look. `wet`: the cells of the map.
// Empty with an `error` when the change is refused.
template <class S>
std::vector<S> roadChanged(std::span<const S> net, std::span<const S> order, std::span<const std::string> kinds, std::span<const uint8_t> wet,
                           int wide, std::string& error);

// The kinds of roads in a document of rules "roadTypes" as road_types.row gives them; `texts` gets their names and words. All four throw
// std::runtime_error with what is wrong with the data.
template <class S> std::vector<S> roadTypesRow(std::string_view rules, std::vector<std::string>& texts);
template <class S> std::string roadTypesSaid(std::string_view rules); // the list for the editor, JSON

// The network of a map as road_data.read gives it, and its document again. `lanes`: forward and backward of each kind.
template <class S>
std::vector<S> roadNetworkRow(const JsonRows& network, std::span<const std::string_view> kinds, std::span<const int32_t> lanes,
                              std::vector<std::string>& texts);
template <class S> std::string roadNetworkText(std::span<const S> row, std::span<const std::string_view> texts);

} // namespace nemi::fledge
