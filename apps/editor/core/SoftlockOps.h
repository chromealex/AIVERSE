#pragma once
// The "cannot get stuck" check of the open map (docs/softlock-check.md), shared by map_softlock_check and playtest_run.
#include <filesystem>
#include "engine/data/Json.h"

namespace aiverse::editor {
class Workspace;
// Writes softlock.json and one frame per finding under `folder` (project-relative name `folderName`) and returns the report
// with the frames' project-relative paths. Never changes game data.
Json softlockCheckOpenMap(Workspace& ws, const Json& params, const std::filesystem::path& folder, const std::string& folderName);
}
