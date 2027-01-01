#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// Answers "net.*" for apps/editor/fledge/net_ops.fdg, nothing for another question.
std::optional<Json> netAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
