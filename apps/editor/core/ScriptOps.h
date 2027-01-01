#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// Answers "scripts.*" for apps/editor/fledge/script_ops.fdg, nothing for another question.
std::optional<Json> scriptAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
