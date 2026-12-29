#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// Answers "mods.*" for apps/editor/fledge/mods_ops.fdg, nothing for another question.
std::optional<Json> modsAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
