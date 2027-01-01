#pragma once
// Matches of bots, the proof that nobody gets stuck, and the usual values of the rules, for apps/editor/fledge/check_ops.fdg.
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "check..." of those operations; nothing for other questions. Files go only into a folder of the project.
std::optional<Json> checkAnswer(Workspace& ws, const std::string& what, const Json& with);
}
