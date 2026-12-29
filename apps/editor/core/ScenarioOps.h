#pragma once
#include "Workspace.h"
#include "SimTools.h"
#include <optional>

namespace nemi::editor {
// Answers "scenario.*" for apps/editor/fledge/scenario_ops.fdg, nothing for another question.
std::optional<Json> scenarioAnswer(const Workspace& ws, const std::string& what, const Json& with);
// Event log entry / trigger log shared with match_run: {"t", "event", "player", "a", "b", "value", "x", "z"}.
Json eventJson(const SimRefs& refs, const SimEvent& ev);
}
