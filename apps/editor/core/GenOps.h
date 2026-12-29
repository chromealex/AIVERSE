// The generator of maps for apps/editor/fledge/gen_ops.fdg. The generator itself is engine/game/gen; the same code runs at the start of a match.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "gen..." of those operations; nothing for other questions.
std::optional<Json> generatorAnswer(Workspace& ws, const std::string& what, const Json& with);
} // namespace nemi::editor
