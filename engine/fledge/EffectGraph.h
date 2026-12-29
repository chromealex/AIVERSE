#pragma once
// Graphs of effects over effect_graph.fdg.
#include "engine/data/Json.h"
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

// The JSON of the effect that a graph describes. Without one, `errors` gets the reasons.
bool effectOfGraph(const Json& graph, const Json& overrides, std::string& effect, std::vector<std::string>& errors);

enum class GraphNode { None, Value, Output, Step };
GraphNode graphNode(std::string_view type);

// Whether a graph or, without `dash`, one of its inputs may have this name: 1 to 64 letters, digits and `_`, with `dash` also `-`.
bool graphName(std::string_view name, bool dash);

// Puts a value into an object at a path such as `update.0.value`. Objects on the way come into being, places in lists do not: false.
bool placeAt(Json& object, const std::string& path, const Json& value);

} // namespace nemi::fledge
