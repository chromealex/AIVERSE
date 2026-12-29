// tools/importers/port/nemi_port.py for the operations port_* (apps/editor/fledge/port_ops.fdg) and for Studio.
#pragma once
#include "Workspace.h"

namespace nemi::editor {
Json runProjectPort(const std::string& engineDir, const std::string& operation, const Json& params);
}
