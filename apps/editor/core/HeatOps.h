// The host side of the operations heat_* (apps/editor/fledge/heat_ops.fdg).
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {
// The answer to a question "heat..." of those operations; nothing for other questions.
std::optional<Json> heatAnswer(const std::string& what, const Json& with);
}
