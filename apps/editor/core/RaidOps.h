// Extraction raids (docs/raid.md) for the operations of apps/editor/fledge/raid_ops.fdg.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// "raid.on", "raid.known" and "raid.check" with {"raid": block of the map}, "raid.run" with {"seed", "seconds", "lines"}.
std::optional<Json> raidAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
