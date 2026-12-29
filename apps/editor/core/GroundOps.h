// The host side of the operations ground_* (apps/editor/fledge/ground_ops.fdg).
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;
// The answer to a question "ground..." of those operations; nothing for other questions.
std::optional<Json> softGroundAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
