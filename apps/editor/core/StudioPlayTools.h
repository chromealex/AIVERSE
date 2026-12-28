#pragma once
#include "Workspace.h"

namespace nemi::editor {
using StudioPlayHandler = std::function<Json(const std::string&, const Json&)>;
void registerStudioPlayTools(Workspace& workspace, const StudioPlayHandler& handler = {});
} // namespace nemi::editor
