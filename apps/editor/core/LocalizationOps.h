// What the operations i18n_* (apps/editor/fledge/language_ops.fdg, docs/localization.md) ask the host for: "i18n.status", "i18n.pending", ...
#pragma once
#include "Workspace.h"
#include <optional>

namespace nemi::editor {
std::optional<Json> languageAnswer(Workspace& ws, const std::string& what, const Json& with);
}
