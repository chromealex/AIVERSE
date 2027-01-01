#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
void registerXrInspectors(); // the components of headsets and AR in the inspector
// Answers "xr.*" for apps/editor/fledge/xr_ops.fdg, nothing for another question.
std::optional<Json> xrAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
