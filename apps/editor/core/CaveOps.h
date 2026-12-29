#pragma once
#include "engine/data/Json.h"

#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;

// What the operations of caves (apps/editor/fledge/cave_ops.fdg) ask of the open map: its document, its surface, whether a document is good.
std::optional<Json> caveAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
