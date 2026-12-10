#pragma once
// Procedural ARCHON building & bridge authoring operations of the editor core (aiversemcp).
// Exposes building_list_styles, building_generate (presets + Blondel enterable recipes +
// unified LOD0-3 + adaptive STRATA + sub-grade footings), and bridge_generate (all 16
// constructive ARCHON schemes x 5 material systems + NEREID pier/pontoon metadata).
#include "Workspace.h"

namespace aiverse::editor {

void registerBuildingBridgeOps(Workspace& ws);
// building_module_simulate / building_module_list (BuildingModuleOps.cpp).
void registerBuildingModuleOps(Workspace& ws);

} // namespace aiverse::editor
