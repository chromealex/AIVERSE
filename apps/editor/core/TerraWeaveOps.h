// What the operations of TERRAWEAVE (apps/editor/fledge/terraweave_ops.fdg) ask the generators and the open map.
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {

class Workspace;
std::optional<Json> terraWeaveAnswer(Workspace& ws, const std::string& what, const Json& with);

} // namespace nemi::editor
