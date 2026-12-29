// cameras.json for the operations of apps/editor/fledge/lens_ops.fdg: no links, at most 1 MiB, written beside and put in place at once.
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// "lens.file", "lens.check", "lens.save" and "lens.presets".
std::optional<Json> lensAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
