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

std::mutex childrenMutex;
std::unordered_map<std::FILE*, HANDLE> children;   // shellOpen pipes -> their cmd.exe

// The line _popen and std::system run: "%COMSPEC% /c <command>", unquoted, so callers keep their quoting.
// output == nullptr: no handles are inherited (std::system: the command redirects its own output).
HANDLE launch(const std::string& command, HANDLE input, HANDLE output) {
    const char* comspec = std::getenv("COMSPEC");
    if (comspec && !*comspec) comspec = nullptr;
    std::string line = std::string(comspec ? comspec : "cmd.exe") + " /c " + command;
    STARTUPINFOEXA startup{};
    startup.StartupInfo.cb = sizeof(STARTUPINFOA);
    DWORD flags = CREATE_NO_WINDOW;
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
    HANDLE process = null == INVALID_HANDLE_VALUE ? nullptr : launch(command, null, write);
    CloseHandle(write);   // the child holds the only write end: reads end when it exits
    if (null != INVALID_HANDLE_VALUE) CloseHandle(null);
    if (!process) { CloseHandle(read); return nullptr; }
    const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(read), _O_RDONLY | _O_TEXT);
    std::FILE* pipe = fd < 0 ? nullptr : _fdopen(fd, "r");
    if (!pipe) {
        if (fd < 0) CloseHandle(read); else _close(fd);
        finish(process);
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(childrenMutex);
    children[pipe] = process;
    return pipe;
}

int shellClose(std::FILE* pipe) {
    HANDLE process = nullptr;
    {
        std::lock_guard<std::mutex> lock(childrenMutex);
        auto it = children.find(pipe);
        if (it != children.end()) { process = it->second; children.erase(it); }
    }
    if (!process) return _pclose(pipe);
    std::fclose(pipe);
    return finish(process);
}

int shellRun(const std::string& command) {
    if (GetConsoleWindow()) return std::system(command.c_str());
    HANDLE process = launch(command, nullptr, nullptr);
    return process ? finish(process) : -1;
}

} // namespace aiverse::editor
#endif
