// nemimcp — Model Context Protocol server (stdio) for building games with Nemi.
//
// Every tool is an editor operation (see apps/editor/core/Workspace.cpp). When the editor is
// running (or can be started) the call is forwarded to it over localhost, so the user watches the
// agent work live: the camera flies to each change, it is listed in the activity feed and can be
// undone. Without an editor the same operations run here directly on the project files.
//
// The protocol, the link to the editor and the search for it are in Fledge: tools/nemibuild/fledge/mcp_server.fdg.
//
// The server only touches game projects (any folder with game.json; templates in <engine>/templates). It never edits engine code.
//
//   nemimcp [--engine DIR] [--game ID] [--port N] [--no-editor] [--editor PATH] [--focus]
//
// An editor the server starts opens without taking keyboard focus from the person at the computer
// (NEMI_NO_FOCUS=1, engine/platform/WindowPresence.h; inherited by the games it runs). --focus, or
// NEMI_NO_FOCUS=0 in the server's environment, starts it as a normal foreground app.
//
// Claude Code:   claude mcp add nemi -- /path/to/nemimcp --engine /path/to/Nemi
// Claude Desktop (claude_desktop_config.json):
//   {"mcpServers": {"nemi": {"command": "/path/to/nemimcp", "args": ["--engine", "/path/to/Nemi"]}}}
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#if !defined(_WIN32)
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
extern char** environ;
#endif

#include "apps/editor/core/Net.h"
#include "engine/platform/WindowPresence.h"
#include "apps/editor/core/Workspace.h"
#include "apps/editor/core/ProjectFile.h"
#include "tools/nemibuild/fledge/Call.h"
#include "engine/core/ApiVersion.h"
#if defined(NEMI_MCP_ASSET_HISTORY)
#include "AiGraphHistory.h"
#endif
#include "engine/platform/EngineDir.h"

#ifndef NEMI_SOURCE_DIR
#define NEMI_SOURCE_DIR "."
#endif

namespace fs = std::filesystem;
using namespace nemi;
using namespace nemi::editor;
using namespace nemi::fledge::detail;

namespace {

struct Options {
    std::string engine, game;
    int port = 0;
    bool focus = false;   // --focus: the started editor may take keyboard focus
};

// Agents start the editor while the person keeps working: no focus unless asked (an explicit
// NEMI_NO_FOCUS in the environment wins). Children inherit the process environment.
void preferNoFocus(const Options& o) {
    if (o.focus || std::getenv(platform::kNoFocusEnv)) return;
#if defined(_WIN32)
    _putenv_s(platform::kNoFocusEnv, "1");
#else
    setenv(platform::kNoFocusEnv, "1", 0);
#endif
}

bool startEditor(std::vector<std::string> args) {
#if defined(_WIN32)
    std::wstring command;
    for (const auto& arg : args) {
        const auto value = fs::path(std::u8string(arg.begin(), arg.end())).wstring();
        // These arguments are file names, option names and a port. Quotes cannot occur in Windows paths.
        if (value.find(L'"') != std::wstring::npos) return false;
        if (!command.empty()) command += L' ';
        command += L'"' + value;
        const auto last = value.find_last_not_of(L'\\');
        command.append(last == std::wstring::npos ? value.size() : value.size()-last-1, L'\\');
        command += L'"';
    }
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup, &process)) return false;
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return true;
#else
    std::vector<char*> argv;
    for (auto& arg : args) argv.push_back(arg.data());
    argv.push_back(nullptr);
    posix_spawn_file_actions_t io;
    if (posix_spawn_file_actions_init(&io)) return false;
    pid_t child;
    const bool started = !posix_spawn_file_actions_addopen(&io, 0, "/dev/null", O_RDONLY, 0) &&
        !posix_spawn_file_actions_addopen(&io, 1, "/dev/null", O_WRONLY, 0) &&
        !posix_spawn_file_actions_adddup2(&io, 1, 2) &&
        !posix_spawnp(&child, argv[0], &io, nullptr, argv.data(), environ);
    posix_spawn_file_actions_destroy(&io);
    if (started) std::thread([child] { while (waitpid(child, nullptr, 0) < 0 && errno == EINTR) {} }).detach();
    return started;
#endif
}

// What the server needs of this program while it answers one line. No exception may leave these functions.
struct Host {
    Workspace& local;                    // used when no editor is reachable
    const Options& options;
    net::LineClient editor;
    std::string heard, trouble;
    std::deque<std::string> texts;       // Fledge reads them where they are

    static Host& of(void* c) { return *static_cast<Host*>(c); }
    fl_str give(std::string s) { return given(texts.emplace_back(std::move(s))); }
    template <class Work> fl_str attempt(Work work) {
        try {
            return give("=" + work());
        } catch (const std::exception& e) {
            return give(std::string("!") + e.what());
        }
    }
    std::string answer(const std::string& line, const std::vector<std::string>& args, const std::vector<std::string>& about, int32_t (&facts)[2]) {
        const BuildMemory memory;
        GivenTexts words(args), known(about);
        std::string made = text(nemi_build_fdg_mcp_answer(
            given(line), words, net::kDefaultPort, known, {facts, 2},
            {[](void* c) { return of(c).editor.connected(); }, this},
            {[](void* c, int32_t port) { return of(c).editor.connect(port); }, this},
            {[](void* c, fl_str s) { return of(c).editor.send(text(s)); }, this},
            {[](void* c, int32_t ms) { return of(c).editor.recv(of(c).heard, ms); }, this},
            {[](void* c) { return of(c).give(std::move(of(c).heard)); }, this},
            {[](void* c) { of(c).editor.close(); }, this},
            {[](void* c) {
                std::string token;
                return of(c).give(net::readAgentToken(of(c).options.port, token) ? token : std::string());
            }, this},
            {[](void* c, fl_str s) {
                preferNoFocus(of(c).options);
                std::vector<std::string> line{{}};
                for (const char l : text(s)) if (l) line.back() += l; else line.emplace_back();
                return startEditor(std::move(line));
            }, this},
            {[](void*, int32_t ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }, this},
            {[](void* c, fl_str s) { of(c).trouble = text(s); }, this},
            {[](void* c) { return of(c).attempt([&] { return of(c).local.toolList().dump(-1); }); }, this},
            {[](void* c, fl_str name, fl_str params) {
                Host& h = of(c);
                if (!h.trouble.empty()) std::fprintf(stderr, "nemimcp: editor link: %s\n", h.trouble.c_str());
                return h.attempt([&] { return h.local.call(text(name), Json::parse(text(params)), "agent").dump(-1); });
            }, this}));
        texts.clear();
        return made;
    }
};

} // namespace

int main(int argc, char** argv) {
    // without --engine: the source tree it was built from, or a packaged engine next to the executable
    // (Nemi/bin/nemimcp of a builds-branch zip), the same lookup as the editor and nemibuild
    const std::string engine = platform::resolveEngineDir(NEMI_SOURCE_DIR, argc > 0 ? argv[0] : nullptr);
    const std::string self = platform::hostExecutablePath(argv[0]).parent_path().string();
    const std::vector<std::string> args(argv + (argc > 0), argv + argc);
    Options opt;
    Workspace local;
    {
        const BuildMemory memory;
        GivenTexts words(args);
        const fl_arr_str o = nemi_build_fdg_mcp_options(given(engine), words, net::kDefaultPort, given(self));
        opt = {text(o.ptr[0]), text(o.ptr[1]), std::stoi(text(o.ptr[3])), text(o.ptr[5]) == "1"};
        local.buildTool = text(o.ptr[6]);
        if (o.ptr[7].len > 0) local.gameExe = text(o.ptr[7]);
    }
    std::error_code ec;
    opt.engine = fs::weakly_canonical(opt.engine, ec).string();
#if defined(NEMI_MCP_ASSET_HISTORY)
    installMcpAiGraphHistory(local);
#endif
    local.engineDir = opt.engine;
    setEditorLanguage(opt.engine + "/engine/assets/lang");
    if (!opt.game.empty()) { std::string err; local.openGame(opt.game, &err, Workspace::DescriptorPolicy::DeferUntilMigration); }

#if defined(__APPLE__)
    const char* const system = "mac";
#elif defined(_WIN32)
    const char* const system = "windows";
#else
    const char* const system = "other";
#endif
    const char* quiet = std::getenv(platform::kNoFocusEnv);
    const std::vector<std::string> about{opt.engine, local.project.dir, self, system, net::agentTokenPath(opt.port).string(), quiet ? quiet : "",
                                         engineVersion(), kApiVersionString};
    Host host{local, opt, {}, {}, {}, {}};
    int32_t facts[2]{};
    for (std::string line; std::getline(std::cin, line);) {
        const std::string answer = host.answer(line, args, about, facts);
        if (!answer.empty()) std::cout << answer << "\n" << std::flush;
    }
    return 0;
}
