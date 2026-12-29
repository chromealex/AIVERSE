// The host side of the operations geometry_* and strata_* (apps/editor/fledge/geometry_ops.fdg).
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;
std::string configuredGeometryScene(const Workspace& ws);
// The answer to a question "geometry..." of those operations; nothing for other questions.
std::optional<Json> geometryAnswer(Workspace& ws, const std::string& what, const Json& with);
}
