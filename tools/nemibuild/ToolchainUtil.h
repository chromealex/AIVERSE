// What Toolchains.cpp, ToolchainInstall.cpp and main.cpp share about programs of this computer.
#pragma once
#include <string>

#include "tools/nemibuild/Toolchains.h"
#include "tools/nemibuild/fledge/BuildTools.h"

namespace nemi::build::tc {

std::string utf8(const fs::path& p);                          // texts of a ToolchainStatus are UTF-8
fs::path pathOf(const std::string& utf8);
fledge::ToolMachine machine(const ToolEnv& env);
std::string javaBehind(const ToolEnv& env);                   // what the found `java` is behind its links, or empty
std::string capture(const std::string& cmd);                  // stdout + stderr of a command
// cmd.exe strips the first and last quote of a command that starts with one: wrap it once more
inline std::string sysCmd(const std::string& c) {
#if defined(_WIN32)
    return "\"" + c + "\"";
#else
    return c;
#endif
}
void setEnvVar(const std::string& k, const std::string& v);

} // namespace nemi::build::tc
