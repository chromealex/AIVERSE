#pragma once
// Programs that a build needs and where they are on this computer. Written in Fledge (toolchains.fdg, tool_install.fdg); tools/nemibuild/Toolchains.h is what
// the rest of the code uses. Texts are UTF-8.
#include <functional>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace nemi::fledge {

struct ToolMachine {
    std::string host, home;                // macos, linux or windows
    std::map<std::string, std::string> vars; // before those of the process
    bool inherit = true;                   // the variables of the process count
    bool probe = true;                     // programs may be run
    std::vector<std::string> systemDirs;
};
struct ToolNeed {
    std::string id, name;
    bool required = true, found = false, automatic = false;
    std::string path, version, detail, install, size, manual;
};
struct ToolStatus {
    std::string document, table; // JSON; what people read
    bool supported = true;
    std::string note;
    std::vector<ToolNeed> needs;
    std::vector<std::string> bins; // go before PATH
    std::vector<std::pair<std::string, std::string>> env;
};

std::string ownToolFolder(const ToolMachine& m);
std::string findTool(const ToolMachine& m, const std::string& name); // or an empty text
// `java`: what the found `java` is behind its links, or empty.
ToolStatus checkTools(const ToolMachine& m, const std::string& target, const std::string& java);

// What an installation asks of its caller, in the thread that installs.
struct ToolWork {
    std::function<void(const std::string&)> say;
    std::function<int(const std::string&)> run;    // a command line of the shell, which writes to the terminal; gives its code
    std::function<void(const std::string&)> start; // the same without waiting
    std::function<int()> state;                    // of the one that was started: its code, or -1 while it runs
};
// `what` is a target or the id of one need. An empty text or what went wrong.
std::string installTools(const ToolMachine& m, const std::string& what, const std::string& java, bool arm, const ToolWork& work);

int javaVersion(const std::string& release); // of the file `release` of a JDK

} // namespace nemi::fledge
