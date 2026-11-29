// Studio's shell commands on Windows (apps/editor/core/ShellCommand.h): a GUI host has no console, and a command
// it starts must not open a console window, while exit codes, stdout and cmd.exe quoting stay as with _popen.
#include "apps/editor/core/ShellCommand.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

using namespace aiverse::editor;
namespace fs = std::filesystem;

static void require(bool condition, const char* what) {
    // Active in Release builds too; assertions are compiled out by NDEBUG.
    if (!condition) { std::fprintf(stderr, "FAILED: %s\n", what); std::fflush(stderr); std::_Exit(1); }
}

static std::string readAll(std::FILE* pipe) {
    std::string out;
    char buffer[256];
    while (size_t n = std::fread(buffer, 1, sizeof buffer, pipe)) out.append(buffer, n);
    return out;
}

int main(int argc, char** argv) {
    // the child: report whether its console has a window
    if (argc > 1 && std::string(argv[1]) == "--console") { std::printf("%s", GetConsoleWindow() ? "window" : "hidden"); return 7; }

    FreeConsole();   // run like Studio: a GUI process without a console
    char self[MAX_PATH * 4];
    require(GetModuleFileNameA(nullptr, self, sizeof self) > 0, "own path");

    // stdout and exit code; the line is wrapped for cmd /c like the callers do
    std::FILE* pipe = shellOpen("\"\"" + std::string(self) + "\" --console\"");
    require(pipe != nullptr, "shellOpen starts the command");
    require(readAll(pipe) == "hidden", "the command's console has no window");
    require(shellClose(pipe) == 7, "shellClose returns the exit code");

    // quoting: a script and an argument with spaces
    const fs::path dir = fs::temp_directory_path() / "aiverse shell command test";
    fs::create_directories(dir);
    const fs::path script = dir / "echo arg.cmd";
    { std::ofstream(script) << "@echo %~1\r\n@exit /b 3\r\n"; }
    pipe = shellOpen("\"\"" + script.string() + "\" \"two words\" 2>&1\"");
    require(pipe != nullptr, "shellOpen starts the script");
    require(readAll(pipe) == "two words\n", "quoted argument and text-mode output");
    require(shellClose(pipe) == 3, "script exit code");

    // std::system replacement
    require(shellRun("exit 5") == 5, "shellRun returns the exit code");
    require(shellRun("\"\"" + std::string(self) + "\" --console >NUL\"") == 7, "shellRun runs a quoted program");
    require(shellRun("where aiverse-no-such-tool-xyz >NUL 2>NUL") != 0, "shellRun reports failure");

    std::error_code ec;
    fs::remove_all(dir, ec);
    std::puts("shell_command_tests: OK");
    return 0;
}
