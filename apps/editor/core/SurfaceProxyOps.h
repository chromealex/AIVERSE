// The host side of the operations geometry_proxy_* (apps/editor/fledge/proxy_ops.fdg).
#pragma once
#include "engine/data/Json.h"
#include <optional>
#include <string>

namespace nemi::editor {
class Workspace;
// The answer to a question "proxy..." of those operations; nothing for other questions.
std::optional<Json> proxyAnswer(const Workspace& ws, const std::string& what, const Json& with);
}
