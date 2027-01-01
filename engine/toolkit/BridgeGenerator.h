#pragma once
// ARCHON Bridges: bridges of sixteen schemes in five materials with collision, piers and levels of detail.
// archon/bridges/BridgeTypes.h has the schemes, materials and the spec with its reader; engine/fledge/house_bridge.fdg builds them.
#include "archon/bridges/BridgeTypes.h"

namespace nemi::lib::systems {

GeneratedBridge generateBridge(const BuildingStyle& style, const BridgeSpec& spec, Vec3 origin = {}, uint32_t yaw = 0);

// Unified semantic LOD1..LOD3 chain packed into base.structure.visualLods for BuildingGlbWriter::addSemanticLods().
void generateBridgeVisualLods(const BuildingStyle& style, const BridgeSpec& spec, GeneratedBridge& base, Vec3 origin = {}, uint32_t yaw = 0);

} // namespace nemi::lib::systems
