// The host side of the operations neural_* (apps/editor/fledge/neural_ops.fdg), which the panel "Neural models" of Studio uses too.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "neural..." of those operations; nothing for other questions.
std::optional<Json> neuralAnswer(Workspace& ws, const std::string& what, const Json& with);
}
