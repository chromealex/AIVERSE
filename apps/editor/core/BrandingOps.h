// The host side of branding_*, icons_preview and splash_preview (apps/editor/fledge/branding_ops.fdg).
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
// The answer to a question "branding..." of those operations; nothing for other questions.
std::optional<Json> brandingAnswer(Workspace& ws, const std::string& what, const Json& with);
std::string base64Encode(const std::string& bytes);
}
