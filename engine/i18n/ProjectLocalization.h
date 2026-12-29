// The languages of a game or of the engine as one unit, for the program nemi_i18n and the operations i18n_* of the editor: tables, new
// languages, characters that no font of the interface has, texts that are much wider than their source. The rules are in Fledge
// (engine/fledge/project_texts.fdg, language_answers.fdg, i18n_tool.fdg); here files are read and written.
// GPU-TWIN: exempt — tool-side file and string handling.
#pragma once
#include "../data/Json.h"

#include <filesystem>
#include <string>
#include <vector>

namespace nemi::i18n {

// Answers "i18n.status", "i18n.pending" and the like; `with` has "scope": "engine" for engine/assets/lang instead of the game.
// Throws std::runtime_error that names the file which cannot be read.
Json projectAnswer(const std::string& what, const Json& with, const std::filesystem::path& project, const std::filesystem::path& engineAssets);

struct ToolRun {
    int code = 0;
    std::string out, notes; // for the standard and the error output
};
ToolRun runTool(const std::vector<std::string>& args, const std::filesystem::path& engineAssets);

} // namespace nemi::i18n
