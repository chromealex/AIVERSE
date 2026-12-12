// Contract for the web shader warmup build option (docs/startup-loading.md "Web shader warmup", #427):
// game.json packaging.targets.web.shaderWarmup, aiversebuild --shader-warmup override, the default and errors.
#include "tools/aiversebuild/WebShaderWarmup.h"
#include <cstdio>
#include <cstdlib>
#include <string>

using aiverse::Json;
using aiverse::build::webShaderWarmupCmakeVars;
using aiverse::build::webShaderWarmupMode;

static int failures = 0;
static void expect(bool ok, const char* what) {
    if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); ++failures; }
}
static bool throws(const Json& game, const std::string& override) {
    try { (void)webShaderWarmupMode(game, override); } catch (const std::exception&) { return true; }
    return false;
}

int main() {
    const Json none = Json::parse(R"({"name":"x"})");
    const Json noWeb = Json::parse(R"({"packaging":{"targets":{"android":{}}}})");
    const Json all = Json::parse(R"({"packaging":{"targets":{"web":{"shaderWarmup":"all"}}}})");
    const Json visible = Json::parse(R"({"packaging":{"targets":{"web":{"shaderWarmup":"visible"}}}})");
    const Json bad = Json::parse(R"({"packaging":{"targets":{"web":{"shaderWarmup":"lazy"}}}})");
    const Json notString = Json::parse(R"({"packaging":{"targets":{"web":{"shaderWarmup":2}}}})");

    // Default since 4.1.0: after-first-frame.
    expect(webShaderWarmupMode(none, "") == "after-first-frame", "default without packaging is after-first-frame");
    expect(webShaderWarmupMode(noWeb, "") == "after-first-frame", "default without a web target is after-first-frame");
    expect(std::string(aiverse::build::kWebShaderWarmupDefault) == "after-first-frame", "kWebShaderWarmupDefault");
    // Project setting.
    expect(webShaderWarmupMode(all, "") == "all", "game.json all");
    expect(webShaderWarmupMode(visible, "") == "visible", "game.json visible");
    // --shader-warmup wins over game.json.
    expect(webShaderWarmupMode(all, "after-first-frame") == "after-first-frame", "override wins over game.json");
    expect(webShaderWarmupMode(none, "all") == "all", "override all over the default");
    // CMake variable.
    expect(webShaderWarmupCmakeVars(none, "") == " -DAIVERSE_WEB_SHADER_WARMUP=after-first-frame", "cmake default");
    expect(webShaderWarmupCmakeVars(all, "") == " -DAIVERSE_WEB_SHADER_WARMUP=all", "cmake all");
    // Errors.
    expect(throws(bad, ""), "unknown game.json mode throws");
    expect(throws(notString, ""), "non-string game.json mode throws");
    expect(throws(none, "lazy"), "unknown override throws");

    if (failures) { std::fprintf(stderr, "%d failure(s)\n", failures); return EXIT_FAILURE; }
    std::puts("web shader warmup settings: ok");
    return EXIT_SUCCESS;
}
