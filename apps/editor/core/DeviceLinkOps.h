#pragma once
#include "Workspace.h"
namespace nemi::editor {
// MCP and Studio: validate DeviceLink profiles and decode a captured gateway upload (nemilib/devices).
void registerDeviceLinkOps(Workspace& ws);
}
