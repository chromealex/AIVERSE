#pragma once
#include "engine/data/Json.h"

#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;

// What the operations of world saves (apps/editor/fledge/world_save_ops.fdg) ask: work on a save, now or as a job, and the pair of servers.
std::optional<Json> worldSaveAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
