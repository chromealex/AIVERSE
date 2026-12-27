#pragma once
#include "Workspace.h"
namespace nemi::editor {
// motion_* operations (Motion Director guided animation). Registered only when built with NEMI_MOTION_DIRECTOR.
void registerMotionDirectorOps(Workspace&);
}
