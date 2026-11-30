// Shell commands of the editor core without a console window.
// A GUI host on Windows (Studio) has no console, so every cmd.exe that _popen / std::system starts gets a new
// visible console (a Windows Terminal window on Windows 11): it flashes, and closing it kills the command.
// Without a console window these run the same `%COMSPEC% /c <command>` line with CREATE_NO_WINDOW; a process
// with a console window keeps the CRT calls. Elsewhere shellRun is std::system.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <string>

namespace aiverse::editor {

#if defined(_WIN32)
std::FILE* shellOpen(const std::string& command);   // _popen(command, "r"): the child's stdout; stdin and stderr are NUL
int shellClose(std::FILE* pipe);                    // _pclose: the command's exit code, -1 on error
int shellRun(const std::string& command);           // std::system: the command's exit code, -1 if it did not start
#else
inline int shellRun(const std::string& command) { return std::system(command.c_str()); }
#endif

} // namespace aiverse::editor
