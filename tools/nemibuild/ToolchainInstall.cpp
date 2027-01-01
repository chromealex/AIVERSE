// Toolchain installers (see Toolchains.h) are written in Fledge: tools/nemibuild/fledge/tool_install.fdg. Here are the command lines that
// they run: what those write goes to the terminal, or to Studio, as it comes.
#include "tools/nemibuild/Toolchains.h"
#include "tools/nemibuild/ToolchainUtil.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <future>

namespace nemi::build {
namespace {

#if defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64)
constexpr bool kArm = true;
#else
constexpr bool kArm = false;
#endif

int shell(const std::string& line) { // the text is UTF-8, as the paths in it
    std::fflush(stdout);
    int code = std::system(tc::sysCmd(tc::pathOf(line).string()).c_str());
#if !defined(_WIN32)
    if (code != -1 && WIFEXITED(code)) code = WEXITSTATUS(code);
#endif
    std::fflush(stdout);
    return code;
}

} // namespace

std::string installToolchain(const std::string& what, const ToolEnv& env, const ToolLog& log) {
    std::shared_future<int> started;
    fledge::ToolWork work;
    work.say = log;
    work.run = shell;
    work.start = [&](const std::string& line) { started = std::async(std::launch::async, shell, line).share(); };
    work.state = [&] {
        if (started.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return -1;
        const int code = started.get();
        return code < 0 ? 1 : code;
    };
    return fledge::installTools(tc::machine(env), what, tc::javaBehind(env), kArm, work);
}

} // namespace nemi::build
