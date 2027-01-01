#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// Answers "campaign.*" for apps/editor/fledge/strategic_ops.fdg, nothing for another question.
std::optional<Json> campaignAnswer(Workspace& ws, const std::string& what, const Json& with);
}
