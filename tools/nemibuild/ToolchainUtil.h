// Small helpers shared by toolchain detection and the installers (tools/nemibuild/Toolchains.h).
#pragma once
#include <string>
#include <vector>

#include "tools/nemibuild/Toolchains.h"

namespace nemi::build::tc {

std::string utf8(const fs::path& p);                          // texts of a ToolchainStatus are UTF-8
fs::path pathOf(const std::string& utf8);
bool there(const fs::path& p);
bool isFile(const fs::path& p);
std::string capture(const std::string& cmd);                  // stdout + stderr of a command
std::string shq(const fs::path& p);                           // shell quoting
fs::path exeIn(const fs::path& dir, const std::string& name, const ToolEnv& env);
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
