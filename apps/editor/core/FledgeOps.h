// Operations of the editor that are written in Fledge (apps/editor/fledge/ops.fdg): registers them and makes the steps that they ask for.
#pragma once
#include "Workspace.h"

namespace nemi::editor {
// "balance", "cloud", "fog", "haptics", "packages", "port", "sound" or "voice".
void registerFledgeOps(Workspace& ws, const char* group);
}
