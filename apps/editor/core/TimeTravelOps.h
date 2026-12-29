#pragma once
// The debugger that goes back in time (engine/net/lockstep/TimeTravel.h, docs/time-travel.md) for apps/editor/fledge/time_ops.fdg: the replay in
// hand and the one compared with it, for each workspace. Files stay inside the project; nothing here changes the project or the map.
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "time..." of those operations; nothing for other questions.
std::optional<Json> timeAnswer(Workspace& ws, const std::string& what, const Json& with);
}
