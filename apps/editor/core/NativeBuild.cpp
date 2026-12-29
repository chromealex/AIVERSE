// The host of apps/editor/fledge/native_build.fdg: real paths of folders, the modules in this program and the calls of git.
#include "NativeBuild.h"
#include "ShellCommand.h"
#include "apps/editor/fledge/EditorOps.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <thread>

#include "engine/game/Native.h"

namespace fs = std::filesystem;

namespace nemi::editor {

namespace {
using Facts = std::initializer_list<std::pair<const char*, Json>>;

Json step(const char* name, Facts facts) {
    Json params = Json::object();
    for (const auto& [key, value] : facts) params.set(key, value);
    return fledge::editorStep("native_build", name, params)["result"];
}
Json str(const std::string& s) { return Json::string(s); }
Json list(const std::vector<std::string>& all) {
    Json out = Json::array();
    for (const auto& s : all) out.push(str(s));
    return out;
}
std::vector<std::string> texts(const Json& all) {
    std::vector<std::string> out;
    for (const auto& s : all.items()) out.push_back(s.str());
    return out;
}
// "" if all is well; `why` gets it too.
bool fine(const Json& problem, std::string* why) {
    if (why) *why = problem.str();
    return problem.str().empty();
}

fs::path normal(const std::string& p) {
    std::error_code ec;
    fs::path a = fs::weakly_canonical(fs::absolute(p, ec), ec);
    return (ec ? fs::absolute(p) : a).lexically_normal();
}

} // namespace

std::string nativeHost() {
#if defined(_WIN32)
    return "windows";
#elif defined(__APPLE__)
    return "macos";
#else
    return "linux";
#endif
}

std::vector<std::string> requiredNativeModules(const Json& rules) { return texts(step("required", {{"rules", rules}})); }

std::vector<std::string> compiledNativeIds() {
    std::vector<std::string> ids;
    for (auto& d : game::compiledNativeModules()) ids.push_back(d.id);
    return ids;
}

std::vector<std::string> missingNativeModules(const Json& rules, const std::vector<std::string>& compiled) {
    return texts(step("missing", {{"rules", rules}, {"compiled", list(compiled)}}));
}

std::string projectBuildsTempDir(const std::string& projectDir) {
    return (fs::path(projectDir) / "Builds" / ".temp").lexically_normal().string();
}

std::string nativeBuildDir(const std::string& projectDir, const std::string& host) {
    return (fs::path(projectBuildsTempDir(projectDir)) / ("editor-" + host)).lexically_normal().string();
}

NativeBuildPlan planNativeBuild(const std::string& engineDir, const std::string& projectDir, const std::string& host,
                                const std::string& cmake, const std::string& ninja, bool cacheExists, int jobs) {
    NativeBuildPlan p;
    p.host = host;
    p.engineDir = engineDir;
    p.projectDir = projectDir;
    p.buildDir = nativeBuildDir(projectDir, host);
    p.cmake = cmake.empty() ? "cmake" : cmake;
    const char* generator = std::getenv("CMAKE_GENERATOR");
    const Json plan = step("plan", {{"host", str(host)}, {"engine", str(engineDir)}, {"project", str(projectDir)}, {"build", str(p.buildDir)}, {"ninja", str(ninja)},
                                    {"configured", Json::fromBool(cacheExists)}, {"jobs", Json::number(int64_t(jobs))}, {"generator", str(generator ? generator : "")}});
    const auto path = [&](const char* key) { return fs::path(plan.getStr(key)).make_preferred().string(); };
    p.configureArgs = texts(plan["configure"]);
    p.buildArgs = texts(plan["make"]);
    p.launchTarget = path("launch");
    p.editorBinary = path("editor");
    p.headlessBinary = path("headless");
    p.clientBinary = path("client");
    return p;
}

std::string nativeBuildCommand(const NativeBuildPlan& p) {
    return step("command", {{"host", str(p.host)}, {"cmake", str(p.cmake)}, {"configure", list(p.configureArgs)}, {"make", list(p.buildArgs)}}).str();
}

int nativeBuildJobs() {
    if (const char* e = std::getenv("NEMI_NATIVE_BUILD_JOBS"); e && std::atoi(e) > 0) return std::atoi(e);
    return std::max(1, int(std::thread::hardware_concurrency() / 2));
}

std::string nativeBuildDirProblem(const std::string& engineDir, const std::string& buildDir) {
    return step("folder", {{"engine", str(normal(engineDir).string())}, {"build", str(normal(buildDir).string())}}).str();
}

bool dropForeignCMakeCache(const std::string& buildDir, const std::string& engineDir, std::string* oldSource) {
    const std::string source = step("engine of", {{"build", str(buildDir)}}).str();
    if (source.empty()) return false;
    std::error_code ec;
    if (normal(source) == normal(engineDir) || fs::equivalent(source, engineDir, ec)) return false;
    fs::remove(fs::path(buildDir) / "CMakeCache.txt", ec);
    fs::remove_all(fs::path(buildDir) / "CMakeFiles", ec);
    if (oldSource) *oldSource = source;
    return true;
}

std::string nativeBuildGitProblem(const std::string& buildDir) {
    // the folder may not be there yet: git is asked from the nearest one that is
    const fs::path build = normal(buildDir);
    fs::path dir = build;
    std::error_code ec;
    while (!dir.empty() && !fs::exists(dir, ec) && dir != dir.parent_path()) dir = dir.parent_path();
    const auto lines = texts(step("git", {{"host", str(nativeHost())}, {"dir", str(dir.string())}, {"file", str((build / "CMakeCache.txt").string())}}));
    if (shellRun(lines[0]) != 0 || shellRun(lines[1]) == 0) return {};   // no git, not in a work tree, or left out as it should be
    return "git не игнорирует папку сборки " + build.string() + " (добавьте Builds/ в .gitignore)";
}

bool nativeBuildUpToDate(const std::string& binary, const std::string& projectDir, const std::string& engineExe, std::string* why) {
    return fine(step("stale", {{"program", str(binary)}, {"project", str(projectDir)}, {"engine", str(engineExe)}}), why);
}

std::vector<std::string> nativeBuildModules(const std::string& buildDir) { return texts(step("modules", {{"build", str(buildDir)}})); }

bool nativeBuildHasModules(const std::string& buildDir, const std::vector<std::string>& required, std::string* why) {
    return fine(step("lack", {{"build", str(buildDir)}, {"required", list(required)}}), why);
}

NativeOpenAction nativeOpenAction(bool modulesMissing, bool buildReady, bool nativeChild) {
    if (!modulesMissing) return NativeOpenAction::None;
    return buildReady && !nativeChild ? NativeOpenAction::Switch : NativeOpenAction::Offer;
}

std::string nativeRestartCommand(const std::string& host, const std::string& launchTarget, const std::string& projectArg) {
    return step("restart", {{"host", str(host)}, {"launch", str(launchTarget)}, {"project", str(projectArg)}}).str();
}

bool isProjectBuildExe(const std::string& exe) { return step("is built", {{"program", str(fs::path(exe).lexically_normal().string())}}).boolean(); }

} // namespace nemi::editor
