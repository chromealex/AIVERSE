// The host side of the operations road_* (apps/editor/fledge/road_ops.fdg, docs/roads.md § Editor): kinds of roads, what the "roadNetwork"
// of a map makes, and its changes, which engine/fledge/road_edit.fdg does.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "road..." of those operations; nothing for other questions.
std::optional<Json> roadAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
