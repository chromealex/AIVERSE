// Web graphics backend of a project (apps/editor/fledge/BuildSettings.h, docs/webgpu.md W7).
#include "apps/editor/fledge/BuildSettings.h"
#include "engine/data/Json.h"
#include <filesystem>
#include <fstream>
#include <iostream>
using nemi::Json;
using namespace nemi::fledge;
namespace fs = std::filesystem;

int main() {
    const fs::path dir = fs::temp_directory_path() / "nemi_web_graphics_test";
    fs::remove_all(dir);
    fs::create_directories(dir);
    const std::string none = "{}";
    if (webGraphicsMode(none) != "auto" || webGraphicsMode(R"({"graphics":"vulkan"})") != "auto") return 1;
    if (webGraphicsMode(R"({"graphics":{"web":"webgl2"}})") != "webgl2") return 2;
    // auto without a pack: WebGL2 only, no WebGPU code.
    WebGraphicsPlan p = webGraphicsPlan(none, dir);
    if (p.webgpu || !p.pack.empty() || p.cmakeVars() != " -DNEMI_WEBGPU=OFF -DNEMI_WEBGPU_PACK=") return 3;
    // webgpu without a pack: backend compiled, page falls back until a pack exists.
    p = webGraphicsPlan(R"({"graphics":{"web":"webgpu"}})", dir);
    if (!p.webgpu || !p.pack.empty()) return 4;
    // auto with a pack: WebGPU by default, the pack ships.
    fs::create_directories(dir / "webgpu");
    { std::ofstream(dir / kWebGpuPackPath, std::ios::binary) << "AIVERSE-WGSL 2\n"; }   // binary: 15 bytes on Windows too
    p = webGraphicsPlan(none, dir);
    if (!p.webgpu || p.pack != dir / kWebGpuPackPath || p.packBytes != 15) return 5;
    if (p.cmakeVars().find(" -DNEMI_WEBGPU=ON -DNEMI_WEBGPU_PACK=\"") != 0) return 6;
    // webgl2 wins over a pack.
    if (webGraphicsPlan(R"({"graphics":{"web":"webgl2"}})", dir).webgpu) return 7;
    // Editing: a string backend becomes per-platform entries; auto removes the web entry.
    const Json g = Json::parse(withWebGraphicsMode(R"({"graphics":"vulkan"})", "webgpu"));
    if (g["web"].str() != "webgpu" || g["linux"].str() != "vulkan" || g["android"].str() != "vulkan" || g.has("macos")) return 8;
    const std::string game = R"({"graphics":{"windows":"vulkan","web":"webgl2"}})";
    const Json back = Json::parse(withWebGraphicsMode(game, "auto"));
    if (back.has("web") || back["windows"].str() != "vulkan") return 9;
    if (Json::parse(withWebGraphicsMode(none, "auto")).size() != 0) return 10;
    fs::remove_all(dir);
    std::cout << "PASS web graphics settings\n";
    return 0;
}
