// Files of the open game for the operations in Fledge (see DataOps.cpp).
#pragma once
#include "Workspace.h"
#include <filesystem>
#include <optional>

namespace nemi::editor {
// The answer to what an operation of project_ops.fdg asks; nothing for other questions.
std::optional<Json> projectAnswer(Workspace& ws, const std::string& what, const Json& with);
// Both throw for a path that leaves the folder of the game or goes through a link.
std::string readProjectText(const Workspace& ws, const std::string& rel);
// The place of a file that is still to be written, with its folder there.
std::filesystem::path newProjectFile(const Workspace& ws, const std::string& rel);
void writeProjectText(const Workspace& ws, const std::string& rel, const std::string& text);
// Writes [path, text] pairs. With a name for `lock` a file appears as a whole, and a second writer at the same time is refused.
void publishProjectTexts(const Workspace& ws, const Json& files, const std::string& lock, const Json& still = Json()); // `still`: the revision of the first file, 0 without one
void removeProjectFile(const Workspace& ws, const std::string& rel);
}
