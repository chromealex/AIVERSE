// Project file `<Title>.nemi` at the root of a project folder: the file the user double-clicks
// to open the project in the editor (like Unity's / Godot's project files). game.json stays the
// runtime manifest (client, nemibuild, packs read it); the project file only marks the folder as a
// project and carries editor-side facts. Projects made before 6.0 carry the same file
// as `<Title>.aiverse`, the oldest ones as `<Title>.rtsproj`: it is still found, opened and rewritten in place (never renamed or duplicated).
// Format (JSON, comments allowed, identical for every extension):
//
//   {"format": 5, "name": "My RTS", "engine": "5.0.0", "manifest": "game.json", "created": "2026-10-28"}
//
// "format" is the API major the project is written for (engine/core/ApiVersion.h): 5 for 5.x. Files of 4.x and
// earlier carry 1 (or no "format"); `nemibuild --migrate` (tools/migrate/ProjectMigrate.h) brings them to 5.
//
// Unknown keys are kept when the editor rewrites the file. nemibuild never packs any of them.
#pragma once
#include <string>

#include "engine/core/ApiVersion.h"

namespace nemi::editor {

inline constexpr const char* kProjectExt = ".nemi";        // new projects
// read and kept for projects made before 6.0, newest first
inline constexpr const char* kLegacyProjectExts[] = {".aiverse", ".rtsproj"};
inline constexpr int kProjectFormat = nemi::kApiVersionMajor;   // new and migrated projects
inline constexpr int kLegacyProjectFormat = 1;                       // 4.x and earlier project files

struct ProjectFile {
    int format = kProjectFormat;
    std::string name;
    std::string engine;                  // engine version that created / last migrated the project
    std::string manifest = "game.json";  // runtime manifest, relative to the project folder
    std::string created;                 // YYYY-MM-DD (UTC)
};

std::string engineVersion();             // "0.2.0" (CMake project version)
bool isProjectFilePath(const std::string& path);         // extension .nemi or a legacy one (any case)
bool isLegacyProjectFilePath(const std::string& path);   // extension .aiverse or .rtsproj (any case)

// `<dir>/<name>.nemi` (first one by name), else a legacy .aiverse, else .rtsproj, or "" when the
// folder has neither.
std::string findProjectFile(const std::string& dir);
bool readProjectFile(const std::string& path, ProjectFile& out, std::string* err);
bool writeProjectFile(const std::string& path, const ProjectFile& pf, std::string* err);
// File name for a project title: "Моя стратегия" -> "Моя стратегия.nemi".
std::string projectFileName(const std::string& title);

// Anything the user may hand over as "a project": a .nemi / .aiverse / .rtsproj file, a project folder, or its
// game.json. Returns the absolute project folder (with the manifest inside), or "" + a readable error.
std::string resolveProjectDir(const std::string& path, std::string* err);

// Makes sure the project folder has a project file (migration of projects made before it existed):
// writes `<name from game.json>.nemi` when there is no project file of any extension. Returns its path ("" if it can't be written,
// e.g. a read-only folder); `created` tells whether a new file was written.
std::string ensureProjectFile(const std::string& dir, bool* created = nullptr);

} // namespace nemi::editor
