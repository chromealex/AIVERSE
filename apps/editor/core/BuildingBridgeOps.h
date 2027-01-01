// The host side of the operations building_* and bridge_generate (apps/editor/fledge/building_ops.fdg).
#pragma once
#include "Workspace.h"
#include <optional>
#include <string>

namespace nemi::editor {
// The answer to a question "building..." of those operations; nothing for other questions.
std::optional<Json> buildingAnswer(Workspace& ws, const std::string& what, const Json& with);
std::optional<Json> buildingModuleAnswer(Workspace& ws, const std::string& what, const Json& with); // BuildingModuleOps.cpp

// A file of engine/assets/<folder>.
Json buildingFile(const Workspace& ws, const char* folder, const std::string& name);
}
