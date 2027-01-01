// Lights of a map and its block "lighting" for the Lighting window, by the rules of the operations light_* and lighting_set
// (apps/editor/fledge/light_ops.fdg).
#pragma once
#include "Workspace.h"

namespace nemi::editor {

void patchMapLighting(Json& document, const Json& patch);
void registerLightOps(Workspace& ws);
// Copies the known light fields (x, z, height, color, radius, intensity, flicker, halo, name) from
// params into a light object, keeping any other fields.
void applyLightParams(Json& light, const Json& params);

} // namespace nemi::editor
