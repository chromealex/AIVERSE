// The game wizard's agent step (WizardAgent.h).
#include "WizardAgent.h"
#include "ShellCommand.h"
#include "apps/editor/fledge/AgentWork.h"
#include "apps/editor/fledge/EditorOps.h"

#include <algorithm>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <fstream>

#if !defined(_WIN32)
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <spawn.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
extern char** environ;
#endif

namespace nemi::editor {

namespace {

Json step(const char* name, std::initializer_list<std::pair<const char*, std::string>> with) {
    Json asked = Json::object();
    for (const auto& [key, text] : with) asked.set(key, Json::string(text));
    return fledge::editorStep("agent_cli", name, asked)["result"];
}

[[maybe_unused]] std::string variable(const char* name) {
    const char* text = std::getenv(name);
    return text ? text : "";
}

// The user's login shell: GUI apps on macOS don't get the PATH where npm / brew put claude and codex.
[[maybe_unused]] std::string loginShell() {
    const auto shell = variable("SHELL");
    return shell.empty() ? "/bin/zsh" : shell;
}

// The CLI's absolute path: where it usually is, else what the user's shell says (login + interactive: .zprofile and .zshrc).
std::string findCli(const std::string& name) {
#if defined(_WIN32)
    return shellRun("where " + name + " >NUL 2>NUL") == 0 ? name : std::string();
#else
    const auto home = variable("HOME");
    const auto found = step("found", {{"name", name}, {"path", variable("PATH")}, {"home", home.empty() ? "/" : home}}).str();
    if (!found.empty()) return found;
    const auto ask = step("asked", {{"name", name}, {"shell", loginShell()}}).str();
    std::string said;
    if (FILE* p = popen(ask.c_str(), "r")) {
        char part[1024];
        while (std::fgets(part, sizeof part, p)) said += part;
        pclose(p);
    }
    return step("heard", {{"said", said}}).str();
#endif
}

} // namespace

std::string agentCliPath(const std::string& id) {
    if (id == "claude-code") return findCli("claude");
    if (id == "codex") return findCli("codex");
    return {};
}

bool agentClientCanRun(const std::string& id) { return !agentCliPath(id).empty(); }

AgentRun::~AgentRun() {
    if (running_) stop();
    if (thread_.joinable()) thread_.join();
    if (stopTimer_.joinable()) stopTimer_.join();
}

bool AgentRun::start(const std::string& clientId, const std::string& dir, const std::string& taskFile, const std::string& logFile, std::string* err,
                     const std::string& extraArgs) {
#if defined(_WIN32)
    if (err) *err = "запуск агента из редактора на Windows пока не поддержан: скопируйте задание в клиент";
    (void)clientId; (void)dir; (void)taskFile; (void)logFile; (void)extraArgs;
    return false;
#else
    if (running_) { if (err) *err = "агент уже работает"; return false; }
    if (thread_.joinable()) thread_.join();
    if (stopTimer_.joinable()) stopTimer_.join();
    std::string cmd;
    try {
        cmd = step("command", {{"client", clientId}, {"program", agentCliPath(clientId)}, {"dir", dir}, {"task", taskFile}, {"more", extraArgs}, {"shell", loginShell()}}).str();
    } catch (const std::exception& e) {
        if (err) *err = e.what();
        return false;
    }
    char shell[] = "/bin/sh", option[] = "-c";
    char* argv[] = {shell, option, const_cast<char*>(cmd.c_str()), nullptr};
    int output[2];
    if (::pipe(output) != 0) { if (err) *err = std::strerror(errno); return false; }
    if (fcntl(output[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(output[1], F_SETFD, FD_CLOEXEC) < 0) {
        if (err) *err = std::strerror(errno);
        ::close(output[0]); ::close(output[1]);
        return false;
    }
    posix_spawn_file_actions_t actions;
    posix_spawnattr_t attributes;
    int status = posix_spawn_file_actions_init(&actions);
    const bool actionsReady = status == 0;
    if (!status) status = posix_spawnattr_init(&attributes);
    const bool attributesReady = status == 0;
    if (!status) status = posix_spawnattr_setflags(&attributes, POSIX_SPAWN_SETPGROUP);
    if (!status) status = posix_spawnattr_setpgroup(&attributes, 0);
    if (!status) status = posix_spawn_file_actions_addclose(&actions, output[0]);
    if (!status) status = posix_spawn_file_actions_adddup2(&actions, output[1], STDOUT_FILENO);
    if (!status) status = posix_spawn_file_actions_adddup2(&actions, output[1], STDERR_FILENO);
    if (!status) status = posix_spawn_file_actions_addclose(&actions, output[1]);
    pid_t child = -1;
    if (!status) status = ::posix_spawn(&child, shell, &actions, &attributes, argv, environ);
    if (attributesReady) posix_spawnattr_destroy(&attributes);
    if (actionsReady) posix_spawn_file_actions_destroy(&actions);
    ::close(output[1]);
    if (status) {
        ::close(output[0]);
        if (err) *err = std::strerror(status);
        return false;
    }
    client_ = clientId;
    {
        std::lock_guard<std::mutex> lk(m_);
        childPid_ = child;
        lines_.clear(); taken_ = 0; result_.clear(); session_.clear();
    }
    tools_ = 0; rc_ = 0;
    started_ = true;
    running_ = true;
    try {
        thread_ = std::thread(&AgentRun::reader, this, output[0], logFile);
    } catch (const std::system_error& error) {
        ::close(output[0]);
        ::kill(-child, SIGKILL);
        while (waitpid(child, nullptr, 0) < 0 && errno == EINTR) {}
        childPid_ = -1; running_ = false; started_ = false;
        if (err) *err = error.what();
        return false;
    }
    return true;
#endif
}

void AgentRun::add(const std::string& line) {
    std::lock_guard<std::mutex> lk(m_);
    lines_.push_back(line);
    if (lines_.size() > 4000) { lines_.erase(lines_.begin(), lines_.begin() + 1000); taken_ = taken_ > 1000 ? taken_ - 1000 : 0; }
}

void AgentRun::reader(int output, std::string logFile) {
#if !defined(_WIN32)
    std::ofstream lf(logFile);
    FILE* p = fdopen(output, "r");
    if (!p) { ::close(output); std::lock_guard<std::mutex> lock(m_); ::kill(-childPid_, SIGKILL); }
    std::string line;
    char buf[4096];
    while (p && std::fgets(buf, sizeof buf, p)) {
        line += buf;
        if (line.back() != '\n' && !std::feof(p) && line.size() < (1u << 20)) continue;
        lf << line; lf.flush();
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        for (auto& news : fledge::agentSaid(client_, line)) {
            if (news.kind == fledge::AgentNews::Say || news.kind == fledge::AgentNews::Tool) {
                tools_ += news.kind == fledge::AgentNews::Tool;
                add(news.text);
                continue;
            }
            std::lock_guard<std::mutex> lk(m_);
            (news.kind == fledge::AgentNews::Result ? result_ : session_) = std::move(news.text);
        }
        line.clear();
    }
    if (p) fclose(p);
    bool stopped = false;
    // Keep the leader waitable until the stop timer and reader agree on ownership.
    siginfo_t info{};
    while (waitid(P_PID, childPid_, &info, WEXITED | WNOWAIT) < 0 && errno == EINTR) {}
    {
        std::lock_guard<std::mutex> lock(m_);
        stopped = stopTimer_.joinable();
        if (stopped) ::kill(-childPid_, SIGKILL);
        int status = 0;
        int waited;
        do { waited = waitpid(childPid_, &status, 0); } while (waited < 0 && errno == EINTR);
        rc_ = waited < 0 ? -1 : WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
        childPid_ = -1;
    }
    finishedCv_.notify_all();
    if (stopped) add("Stopped by user");
    else add(rc_ == 0 ? "агент закончил" : "ошибка агента: код " + std::to_string(int(rc_)));
    running_ = false;
#else
    (void)output; (void)logFile;
#endif
}

void AgentRun::stop() {
#if !defined(_WIN32)
    std::lock_guard<std::mutex> lock(m_);
    if (childPid_ <= 0 || stopTimer_.joinable()) return;
    ::kill(-childPid_, SIGTERM);
    try {
        stopTimer_ = std::thread([this] {
            std::unique_lock<std::mutex> wait(m_);
            if (!finishedCv_.wait_for(wait, std::chrono::seconds(1), [this] { return childPid_ <= 0; }))
                ::kill(-childPid_, SIGKILL);
        });
    } catch (const std::system_error&) {
        ::kill(-childPid_, SIGKILL);
    }
#endif
}

std::vector<std::string> AgentRun::takeLines() {
    std::lock_guard<std::mutex> lk(m_);
    std::vector<std::string> out(lines_.begin() + long(std::min(taken_, lines_.size())), lines_.end());
    taken_ = lines_.size();
    return out;
}

std::vector<std::string> AgentRun::lastLines(size_t n) {
    std::lock_guard<std::mutex> lk(m_);
    const size_t a = lines_.size() > n ? lines_.size() - n : 0;
    return std::vector<std::string>(lines_.begin() + long(a), lines_.end());
}

std::string AgentRun::result() { std::lock_guard<std::mutex> lk(m_); return result_; }
std::string AgentRun::sessionId() { std::lock_guard<std::mutex> lk(m_); return session_; }

} // namespace nemi::editor
