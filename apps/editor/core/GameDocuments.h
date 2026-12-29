// The open game, its documents, its folder and its builds for the operations in apps/editor/fledge/game_documents.fdg and game_projects.fdg.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "game..." of those operations; nothing for other questions.
std::optional<Json> gameAnswer(Workspace& ws, const std::string& what, const Json& with);
}
