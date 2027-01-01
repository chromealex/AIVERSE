#pragma once
// The native plugins of a game in a build (docs/plugins.md), for tests: nemibuild calls plugin_files.fdg from platforms.fdg.
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace nemi::fledge {

struct PluginBuild {
    bool voice = false, camera = false;          // permissions that game.json asks for
    std::map<std::string, std::string> android; // the marks of the template for Gradle, such as @PLUGIN_DEPENDENCIES@
    std::string podfile;                         // of CocoaPods, or empty
    std::vector<std::string> names, notes, warnings;
};
// Writes plugins.cmake, what it names and plugin-notices.txt into `dir`. `game`: the text of game.json, `only`: names with commas between
// them instead of those in it. What goes wrong throws std::runtime_error.
PluginBuild preparePlugins(const std::filesystem::path& engine, const std::filesystem::path& project, const std::string& game,
                           const std::string& platform, const std::string& only, const std::filesystem::path& dir);

} // namespace nemi::fledge
