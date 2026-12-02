// Shell commands without a console window (ShellCommand.h).
#include "ShellCommand.h"

#if defined(_WIN32)
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0600
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0600   // proc thread attribute lists (Vista+); older MinGW headers default lower
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace aiverse::editor {
namespace {

struct Child { HANDLE process; HANDLE job; };   // job: nullptr when the cmd.exe could not join one
std::mutex childrenMutex;
std::unordered_map<std::FILE*, Child> children;   // shellOpen pipes -> their cmd.exe

// The line _popen and std::system run: "%COMSPEC% /c <command>", unquoted, so callers keep their quoting.
// output == nullptr: no handles are inherited (std::system: the command redirects its own output).
// *job: the cmd.exe joins it before it runs, so everything it starts is in the job too; reset to nullptr
// (and closed) if it cannot join.
HANDLE launch(const std::string& command, HANDLE input, HANDLE output, HANDLE* job = nullptr) {
    const char* comspec = std::getenv("COMSPEC");
    if (comspec && !*comspec) comspec = nullptr;
    std::string line = std::string(comspec ? comspec : "cmd.exe") + " /c " + command;
    STARTUPINFOEXA startup{};
    startup.StartupInfo.cb = sizeof(STARTUPINFOA);
    DWORD flags = CREATE_NO_WINDOW | (job && *job ? CREATE_SUSPENDED : 0);
    std::vector<char> attributes;
    HANDLE inherited[2] = {input, output};
    if (output) {
        SIZE_T size = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &size);
        attributes.resize(size);
        startup.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
        if (!InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &size)) return nullptr;
        // only these handles reach the child: a command started at the same time on another thread (a build)
        // must not inherit this pipe and keep it open until it exits
        if (!UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherited, sizeof inherited,
                                       nullptr, nullptr)) {
            DeleteProcThreadAttributeList(startup.lpAttributeList);
            return nullptr;
        }
        startup.StartupInfo.cb = sizeof startup;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = input;
        startup.StartupInfo.hStdOutput = output;
        startup.StartupInfo.hStdError = input;
        flags |= EXTENDED_STARTUPINFO_PRESENT;
    }
    PROCESS_INFORMATION process{};
    const BOOL started = CreateProcessA(comspec, line.data(), nullptr, nullptr, output ? TRUE : FALSE, flags, nullptr, nullptr,
                                        &startup.StartupInfo, &process);
    if (startup.lpAttributeList) DeleteProcThreadAttributeList(startup.lpAttributeList);
    if (!started) return nullptr;
    if (job && *job) {
        if (!AssignProcessToJobObject(*job, process.hProcess)) { CloseHandle(*job); *job = nullptr; }   // runs, cannot be cancelled
        ResumeThread(process.hThread);
    }
    CloseHandle(process.hThread);
    return process.hProcess;
}

int finish(HANDLE process) {
    DWORD code = DWORD(-1);
    if (WaitForSingleObject(process, INFINITE) != WAIT_OBJECT_0 || !GetExitCodeProcess(process, &code)) code = DWORD(-1);
    CloseHandle(process);
    return int(code);
}

} // namespace

std::FILE* shellOpen(const std::string& command) {
    if (GetConsoleWindow()) return _popen(command.c_str(), "r");   // the child shares our console, as before
    SECURITY_ATTRIBUTES inherit{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE};
    HANDLE read = nullptr, write = nullptr;
    if (!CreatePipe(&read, &write, &inherit, 0)) return nullptr;
    SetHandleInformation(read, HANDLE_FLAG_INHERIT, 0);
    HANDLE null = CreateFileA("NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0, nullptr);
    // no KILL_ON_JOB_CLOSE: what the command leaves running (a Gradle daemon) outlives shellClose as before
    HANDLE job = CreateJobObjectA(nullptr, nullptr);
    HANDLE process = null == INVALID_HANDLE_VALUE ? nullptr : launch(command, null, write, &job);
    CloseHandle(write);   // the child holds the only write end: reads end when it exits
    if (null != INVALID_HANDLE_VALUE) CloseHandle(null);
    if (!process) { CloseHandle(read); if (job) CloseHandle(job); return nullptr; }
    const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(read), _O_RDONLY | _O_TEXT);
    std::FILE* pipe = fd < 0 ? nullptr : _fdopen(fd, "r");
    if (!pipe) {
        if (fd < 0) CloseHandle(read); else _close(fd);
        finish(process);
        if (job) CloseHandle(job);
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(childrenMutex);
    children[pipe] = {process, job};
    return pipe;
}

int shellClose(std::FILE* pipe) {
    Child child{};
    {
        std::lock_guard<std::mutex> lock(childrenMutex);
        auto it = children.find(pipe);
        if (it != children.end()) { child = it->second; children.erase(it); }
    }
    if (!child.process) return _pclose(pipe);
    std::fclose(pipe);
    const int code = finish(child.process);
    if (child.job) CloseHandle(child.job);
    return code;
}

bool shellCancel(std::FILE* pipe, bool) {   // TerminateJobObject already kills: force changes nothing
    std::lock_guard<std::mutex> lock(childrenMutex);   // shellClose cannot close the job meanwhile
    auto it = children.find(pipe);
    return it != children.end() && it->second.job && TerminateJobObject(it->second.job, 143);
}

int shellRun(const std::string& command) {
    if (GetConsoleWindow()) return std::system(command.c_str());
    HANDLE process = launch(command, nullptr, nullptr);
    return process ? finish(process) : -1;
}

} // namespace aiverse::editor
#else
#include <cerrno>
#include <fcntl.h>
#include <mutex>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
#include <unordered_map>

extern char** environ;

namespace aiverse::editor {
namespace {
std::mutex childrenMutex;
std::unordered_map<std::FILE*, pid_t> children;   // shellOpen pipes -> their /bin/sh, the leader of its process group
} // namespace

std::FILE* shellOpen(const std::string& command) {
    int fds[2];
    // like popen, no other command started meanwhile inherits this pipe; dup2 onto stdout drops the flag in the child
#if defined(__linux__)
    if (pipe2(fds, O_CLOEXEC) != 0) return nullptr;
#else
    // no pipe2 on macOS: a fork on another thread between pipe and fcntl can still inherit the pipe
    if (pipe(fds) != 0) return nullptr;
    fcntl(fds[0], F_SETFD, FD_CLOEXEC);
    fcntl(fds[1], F_SETFD, FD_CLOEXEC);
#endif
    posix_spawn_file_actions_t actions;
    posix_spawn_file_actions_init(&actions);
    posix_spawn_file_actions_adddup2(&actions, fds[1], STDOUT_FILENO);
    // a background process group reading the terminal would stop on SIGTTIN; Windows gives NUL as well
    posix_spawn_file_actions_addopen(&actions, STDIN_FILENO, "/dev/null", O_RDONLY, 0);
    posix_spawnattr_t attributes;
    posix_spawnattr_init(&attributes);
    posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETPGROUP);
    posix_spawnattr_setpgroup(&attributes, 0);   // its own group: shellCancel signals the whole tree
    const char* argv[] = {"sh", "-c", command.c_str(), nullptr};
    pid_t pid = -1;
    const int error = posix_spawn(&pid, "/bin/sh", &actions, &attributes, const_cast<char* const*>(argv), environ);
    posix_spawnattr_destroy(&attributes);
    posix_spawn_file_actions_destroy(&actions);
    close(fds[1]);
    if (error != 0) { close(fds[0]); return nullptr; }
    std::FILE* pipe = fdopen(fds[0], "r");
    if (!pipe) {
        close(fds[0]);
        int status = 0;
        while (waitpid(pid, &status, 0) == -1 && errno == EINTR) {}
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(childrenMutex);
    children[pipe] = pid;
    return pipe;
}

int shellClose(std::FILE* pipe) {
    pid_t pid = -1;
    {
        std::lock_guard<std::mutex> lock(childrenMutex);
        auto it = children.find(pipe);
        if (it == children.end()) return -1;
        pid = it->second;
        children.erase(it);
    }
    std::fclose(pipe);
    int status = 0;
    while (waitpid(pid, &status, 0) == -1)
        if (errno != EINTR) return -1;
    return status;
}

bool shellCancel(std::FILE* pipe, bool force) {
    std::lock_guard<std::mutex> lock(childrenMutex);   // shellClose cannot reap the group leader meanwhile
    auto it = children.find(pipe);
    // SIGTERM lets the build clean up; force (a second Cancel) is SIGKILL for a process that ignores SIGTERM
    return it != children.end() && kill(-it->second, force ? SIGKILL : SIGTERM) == 0;
}

} // namespace aiverse::editor
#endif
