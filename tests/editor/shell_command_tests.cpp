// Studio's shell commands (apps/editor/core/ShellCommand.h): on Windows a GUI host has no console, and a command
// it starts must not open a console window, while exit codes, stdout and cmd.exe quoting stay as with _popen.
// On every platform shellCancel (the Build panel's Cancel, MCP build_cancel) stops the command's whole process tree.
#include "apps/editor/core/ShellCommand.h"
#include "apps/editor/core/Workspace.h"
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>

using namespace aiverse::editor;
using aiverse::Json;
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

static void sleepSeconds(int seconds) { std::this_thread::sleep_for(std::chrono::seconds(seconds)); }

// The child of a cancel test: starts a grandchild that shares its stdout, prints both process ids, then waits.
// The pipe reaches EOF only when the shell, the child and the grandchild are all gone.
static int runTree([[maybe_unused]] const char* self) {
#if defined(_WIN32)
    STARTUPINFOA startup{};
    startup.cb = sizeof startup;
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    startup.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    startup.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    std::string line = "\"" + std::string(self) + "\" --sleep";
    PROCESS_INFORMATION process{};
    if (!CreateProcessA(self, line.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process)) return 2;
    std::printf("%lu %lu\n", GetCurrentProcessId(), process.dwProcessId);
#else
    const pid_t grandchild = fork();
    if (grandchild < 0) return 2;
    if (grandchild == 0) { sleepSeconds(300); std::_Exit(0); }
    std::printf("%ld %ld\n", long(getpid()), long(grandchild));
#endif
    std::fflush(stdout);
    sleepSeconds(300);
    return 0;
}

static std::string quoted(const std::string& path) {
#if defined(_WIN32)
    return "\"" + path + "\"";
#else
    return "'" + path + "'";
#endif
}

// Both process ids of a runTree line; on Windows the processes are opened at once, so a reused id cannot fake a pass.
struct Tree {
#if defined(_WIN32)
    HANDLE process[2] = {nullptr, nullptr};
#endif
    long id[2] = {0, 0};
};
static Tree openTree(const std::string& line) {
    Tree tree;
    std::istringstream in(line);
    in >> tree.id[0] >> tree.id[1];
    require(tree.id[0] > 0 && tree.id[1] > 0, "the child printed both process ids");
#if defined(_WIN32)
    for (int i = 0; i < 2; ++i) {
        tree.process[i] = OpenProcess(SYNCHRONIZE, FALSE, DWORD(tree.id[i]));
        require(tree.process[i] != nullptr, "the child and the grandchild run");
    }
#endif
    return tree;
}
static void requireTreeGone(Tree& tree) {
#if defined(_WIN32)
    for (HANDLE& process : tree.process) {
        require(WaitForSingleObject(process, 10000) == WAIT_OBJECT_0, "cancel ends the child and the grandchild");
        CloseHandle(process);
    }
#else
    (void)tree;   // the pipe's EOF already proved it: both held its write end
#endif
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--tree") return runTree(argv[0]);
    if (argc > 1 && std::string(argv[1]) == "--sleep") { sleepSeconds(300); return 0; }
#if defined(_WIN32)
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
    const std::string treeCommand = "\"" + quoted(self) + " --tree\"";
#else
    const std::string self = fs::absolute(argv[0]).string();
    const fs::path dir = fs::temp_directory_path() / "aiverse shell command test";
    fs::create_directories(dir);
    const std::string treeCommand = quoted(self) + " --tree";
#endif

    // cancel: the whole tree ends, the pipe reaches EOF, the command reports the cancel
    {
        std::FILE* pipe = shellOpen(treeCommand);
        require(pipe != nullptr, "shellOpen starts the tree");
        char line[128] = {};
        require(std::fgets(line, sizeof line, pipe) != nullptr, "the tree reports its process ids");
        Tree tree = openTree(line);
        const auto cancelled = std::chrono::steady_clock::now();
        require(shellCancel(pipe), "shellCancel stops a running command");
        requireTreeGone(tree);
        readAll(pipe);   // returns only when every process holding the pipe has exited
        // the children sleep for minutes: an EOF this soon means cancel ended them
        require(std::chrono::steady_clock::now() - cancelled < std::chrono::seconds(10), "the whole tree ends at once");
        const int status = shellClose(pipe);
#if defined(_WIN32)
        require(status == 143, "a cancelled command exits with 143");
#else
        require(status != -1 && WIFSIGNALED(status) && WTERMSIG(status) == SIGTERM, "a cancelled command ends on SIGTERM");
#endif
        require(!shellCancel(pipe), "a closed command cannot be cancelled");
    }
#if !defined(_WIN32)
    // a second cancel escalates: a command that ignores SIGTERM ends on SIGKILL
    {
        std::FILE* pipe = shellOpen("trap '' TERM; echo ready; sleep 300");
        require(pipe != nullptr, "shellOpen starts the command that ignores SIGTERM");
        char line[32] = {};
        require(std::fgets(line, sizeof line, pipe) && std::string(line) == "ready\n", "SIGTERM is ignored from here on");
        require(shellCancel(pipe), "the first cancel sends SIGTERM");
        require(shellCancel(pipe, true), "the second cancel sends SIGKILL");
        readAll(pipe);
        const int status = shellClose(pipe);
        require(status != -1 && WIFSIGNALED(status) && WTERMSIG(status) == SIGKILL, "the command ends on SIGKILL");
    }
#endif

    // a Workspace run (Build panel, build_start): build_cancel ends it with a cancelled status, not a failure
    {
        Workspace ws;
        ws.engineDir = dir.string();   // the run's log goes to <engineDir>/logs
        require(!ws.cancelBuild(), "nothing to cancel without a run");
        ws.startCommand(quoted(self) + " --tree", "$ tree", "cancel-test");
        std::string log;
        for (int i = 0; i < 1000 && (log = ws.buildLog()).find('\n', log.find('\n') + 1) == std::string::npos; ++i)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        require(log.find('\n', log.find('\n') + 1) != std::string::npos, "the run printed its process ids");
        Tree tree = openTree(log.substr(log.find('\n') + 1));
        Json cancelled = ws.call("build_cancel", Json::object());
        require(!cancelled.has("error") && cancelled["cancelled"].boolean(), "build_cancel cancels the run");
        for (int i = 0; i < 1000 && ws.building(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
        require(!ws.building(), "the run ends after cancel");
        requireTreeGone(tree);
        log = ws.buildLog();
        const std::string end = "\n=== CANCELLED ===\n";
        require(log.size() > end.size() && log.compare(log.size() - end.size(), end.size(), end) == 0, "the log ends with CANCELLED");
        require(log.find("=== FAILED ===") == std::string::npos, "a cancelled run is not reported as failed");
        require(ws.buildResult() == 143, "a cancelled run has a non-zero exit code");
        Json status = ws.call("build_status", Json::object());
        require(status["cancelled"].boolean() && !status["running"].boolean(), "build_status reports cancelled");
        require(ws.buildLogChunk(0)["cancelled"].boolean(), "the Studio build log reports cancelled");
        require(!ws.call("build_cancel", Json::object())["cancelled"].boolean(), "nothing left to cancel");

        // a run that failed on its own keeps its exit code and FAILED; a later cancel changes nothing
        ws.startCommand("exit 3", "$ exit 3", "cancel-test");
        for (int i = 0; i < 1000 && ws.building(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(10));
        require(!ws.building(), "the failing run ends");
        require(!ws.cancelBuild(), "a finished run cannot be cancelled");
        log = ws.buildLog();
        require(log.find("=== FAILED ===") != std::string::npos && log.find("CANCELLED") == std::string::npos, "the failed run stays FAILED");
        require(ws.buildResult() == 3 && !ws.buildCancelled(), "the failed run keeps its exit code");
    }

    std::error_code ec;
    fs::remove_all(dir, ec);
    std::puts("shell_command_tests: OK");
    return 0;
}
