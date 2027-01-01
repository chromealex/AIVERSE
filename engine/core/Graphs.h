#pragma once
// The graphs of engine/fledge/Graphs.h (link nemi_fledge) under the names that engine and game code uses.
#include "engine/fledge/Graphs.h"
#include <algorithm>
#include <utility>

namespace nemi::lib {
using fledge::BfsResult;
using fledge::Graph;
using fledge::MultiSourcePaths;
using fledge::WeightedEdge;
using fledge::WeightedGraph;
using fledge::WeightedSeed;
using fledge::bfs;
using fledge::kInfiniteCost;
using fledge::kUnreachable;
using fledge::multiSourceDijkstra;
using fledge::topological;
using fledge::validGraph;
using fledge::weakComponents;
} // namespace nemi::lib
