// The host side of the operations liqua_* (apps/editor/fledge/liqua_ops.fdg).
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;
// The answer to a question "liqua..." of those operations; nothing for other questions.
std::optional<Json> liquaAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
