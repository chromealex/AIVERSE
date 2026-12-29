#pragma once
#include "Workspace.h"

namespace nemi::editor {

// What the operations of apps/editor/fledge/mechanic_ops.fdg ask of the mechanics of the engine and of the composer.
std::optional<Json> mechanicAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
