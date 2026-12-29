#pragma once
// The steps that bring the files of a project to the names of this engine, and the project file. Written in Fledge (project_steps.fdg).
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::fledge {

enum class ProjectFile : int32_t { Other, Code, Lua, Document, CMake, First }; // from First on: project files, the newest ending first
ProjectFile projectFileOf(std::string_view name);
bool isSkippedFolder(std::string_view name); // results of builds and tools

struct ProjectStep {
    struct Change {
        std::string step, what;
    };
    std::vector<Change> changes;
    std::vector<std::string> errors;
    std::string text; // the new one, if `changed`
    bool changed = false;
    bool hooks = false; // has the file hooks of 4.x that are gone?
    bool asks = false;  // is the file a part of the rules? Nothing else is told before that is known.
};
enum class OfRules : int32_t { Unknown = -1, No, Yes }; // the manifest counts as rules
ProjectStep projectStep(std::string_view path, std::string_view text, bool isMap, OfRules rules);

struct ProjectManifest {
    std::string rules, title;
    std::vector<std::string> maps;
};
ProjectManifest projectManifest(std::string_view json); // throws

int projectFormatOf(std::string_view projectFile, int oldest);
std::string projectFileFor(std::string_view path, std::string_view before, int format, std::string_view engine); // throws; `path` is for messages
struct NewProjectFile {
    std::string name, text;
};
NewProjectFile newProjectFile(std::string_view title, int format, std::string_view engine);

std::vector<std::string> projectNotices(int fromFormat, std::span<const std::string> hooked);
enum class ReportState : int32_t { DryRun, Applied, Refused };
// `changes`: step, file and what, one after another.
std::string projectReport(int from, int to, std::string_view api, ReportState state, std::span<const std::string_view> changes,
                          std::span<const std::string> notices, std::span<const std::string> errors);

} // namespace nemi::fledge
