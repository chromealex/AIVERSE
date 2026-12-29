// Spline roads in the editor (docs/roads.md § Editor): the map's "roadNetwork" lives in MapDoc `extra`. Operations
// road_types, road_type_set, road_network, road_add, road_node_set, road_edge_set, road_split, road_delete; the changes
// themselves are in engine/fledge/road_edit.fdg.
#pragma once
#include <string>
#include <vector>
#include "Workspace.h"
#include "../../../engine/roads/RoadNet.h"

namespace nemi::editor {

void registerRoadOps(Workspace& ws);

namespace roads {

using nemi::roads::RoadNetwork;
using nemi::roads::RoadTypeDef;

std::vector<RoadTypeDef> types(const Workspace& ws);            // rules "roadTypes" over the built-in library
RoadNetwork read(const MapDoc& doc, const std::vector<RoadTypeDef>& types);   // throws on bad data
void write(MapDoc& doc, const RoadNetwork& n);                   // no beginEdit / touched: the caller does that

} // namespace roads
} // namespace nemi::editor
