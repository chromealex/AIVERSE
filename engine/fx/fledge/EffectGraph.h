#pragma once
// Graphs of effects over effect_graph.fdg.
#include "engine/data/Json.h"
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// The JSON of the effect that a graph describes. Without one, `errors` gets the reasons.
bool effectOfGraph(const Json& graph, const Json& overrides, std::string& effect, std::vector<std::string>& errors);

// Whether a graph or, without `dash`, one of its inputs may have this name: 1 to 64 letters, digits and `_`, with `dash` also `-`.
bool graphName(std::string_view name, bool dash);

// What the editor offers: "nodes" with their fields and first properties, and "newGraph" to begin with.
Json graphNodes();

// One step of the editor. `args` has what the action needs:
//   add {type}: the new node becomes the last one     deleteNode {node}
//   connect {from, to[, toPort]}                      disconnect {from, to[, toPort]}
//   setProperty {node, property, value}               by a path such as `update.0.value`
//   setTypedField {node, property, value}             a field from graphNodes(), checked
//   removeTypedField {node, property}
//   addVolume {preset}                                fire, smoke, magic, fog, explosion, trail
//   setDataInterface {node: name of the input, value} removeDataInterface {node}
// False leaves the graph as it is; `error` is empty if there is no such node, link or place.
bool editGraph(Json& graph, const std::string& action, const Json& args, std::string& error);

} // namespace nemi::fledge
