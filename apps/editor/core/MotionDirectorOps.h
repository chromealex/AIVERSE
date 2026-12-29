#pragma once
#include "Workspace.h"
#include <optional>
namespace nemi::editor {
// motion_* operations (Motion Director guided animation) that need the engine. Registered only when built with NEMI_MOTION_DIRECTOR, with
// those of apps/editor/fledge/motion_ops.fdg.
void registerMotionDirectorOps(Workspace&);
// For these: "motion.state" with a name gives the state in its file, "motion.check" with a document what is wrong with its values, and
// "motion.blank" an empty document.
std::optional<Json> motionAnswer(const Workspace&, const std::string& what, const Json& with);
}
