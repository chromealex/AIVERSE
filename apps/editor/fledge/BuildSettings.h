#pragma once
// What `packaging` and `graphics` of game.json ask of a build (docs/build-size.md, docs/webgpu.md, docs/resource-pack.md). Written in
// Fledge (build_settings.fdg). `game` is the text of game.json, `target` a name of packaging.targets; a setting that makes no sense
// throws std::runtime_error.
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace nemi::fledge {

bool smallBuild(const std::string& game, const std::string& target, const std::string& config); // packaging.optimizeSize
std::string androidAbiFilters(const std::string& game, const std::string& config);              // 'arm64-v8a', 'x86_64'

std::string webExceptions(const std::string& game);                               // off, wasm
std::string webShaderWarmup(const std::string& game, const std::string& asked);   // all, visible, after-first-frame; `asked` wins

inline constexpr const char* kWebGpuPackPath = "webgpu/shaders.wgslpack";
std::string webGraphicsMode(const std::string& game); // auto, webgpu, webgl2
std::string withWebGraphicsMode(const std::string& game, const std::string& mode); // JSON for "graphics"
struct WebGraphicsPlan {
    std::string mode;
    bool webgpu = false;        // the backend is built; without a pack the page still uses WebGL2
    std::filesystem::path pack; // that ships; empty: none
    uintmax_t packBytes = 0;    // of the pack in the project
    std::string note;           // for the log
    std::string cmakeVars() const;
};
WebGraphicsPlan webGraphicsPlan(const std::string& game, const std::filesystem::path& project);

// The network security config of Android that trusts the local CA of the Agent Bridge.
std::string bridgeNetworkSecurityXml(bool release);

struct SplitWords { // the command line; what is empty or -1 is not said
    std::string chunk, base, total;
    int32_t split = -1, fill = -1;
};
struct PackSplit {
    std::string key; // the same for the same settings
    uint64_t chunk = 0, base = 0, total = 0;
    bool fill = false;
    std::vector<std::string> first, order, sources;
};
bool splitsPack(const std::string& game, const std::string& target, const SplitWords& words);
// `splash`: pictures of the loading screen. `needed`: other files that the first map needs.
PackSplit packSplit(const std::string& game, const std::string& target, const SplitWords& words,
                    const std::vector<std::string>& splash, const std::vector<std::string>& needed);

} // namespace nemi::fledge
