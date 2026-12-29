#pragma once
// The build of a game: the command, and for one platform its commands, projects and folders. Written in Fledge (command.fdg, platforms.fdg). Texts are UTF-8.
#include "BuildTools.h"

namespace nemi::fledge {

struct PlatformWork {
    ToolMachine machine;
    std::map<std::string, std::string> facts; // of the game and the command line; a yes is "1", an empty text none
    std::function<void(const std::string&)> say;
    std::function<int(const std::string&)> run; // a command line of the shell, which writes to the terminal; gives its code
    // What only the caller can do or knows, see `ask` in platforms.fdg: its name and what it is about. May not throw; pictures
    // ("picture" and "png") are asked for from several threads at once.
    std::function<std::string(const std::string& what, const std::string& a, const std::string& b)> ask;
};
// `target`: macos, ios, android, web, windows or linux. What goes wrong throws std::runtime_error.
void buildPlatform(const PlatformWork& work, const std::string& target);

// All of the command `nemibuild` for the words after its name (command.fdg); gives the code to end with. `facts` are "engine", "jobs" and
// "memory"; ask("set", name, text) tells what the line and the game say, under the names of the flags without dashes.
int buildCommand(const PlatformWork& work, const std::vector<std::string>& args);

} // namespace nemi::fledge
