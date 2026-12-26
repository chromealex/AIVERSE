// game.json "gpu": which GPU the game asks for on machines with two of them (docs/gpu-choice.md).
//
//   "gpu": "high-performance" | "low-power" | "system"                 // every platform
//   "gpu": {"windows": "high-performance", "macos": "low-power"}      // per platform, others keep the default
//
// Shared by the platform layer, aiversebuild (CMake AIVERSE_GPU_PREFERENCE), the editor op gpu_preference (MCP)
// and Studio's Build window. Without the key: high-performance.
#pragma once
#include "engine/data/Json.h"
#include "engine/gfx/GpuPreference.h"
#include <string>
#include <vector>

namespace aiverse::platform {

inline constexpr const char* kGpuPlatforms[] = {"windows", "linux", "macos", "web"};   // the rest has one GPU
inline bool gpuPlatformValid(const std::string& p) {
    for (const char* k : kGpuPlatforms) if (p == k) return true;
    return false;
}

// Problems of a "gpu" value; empty = fine. Russian, for the editor.
inline std::vector<std::string> gpuSettingsProblems(const Json& v) {
    std::vector<std::string> out;
    if (v.isNull()) return out;
    auto check = [&](const Json& one, const std::string& where) {
        gfx::GpuPreference p{};
        if (!one.isString() || !gfx::parseGpuPreference(one.str(), p))
            out.push_back(where + "gpu: нужно \"high-performance\", \"low-power\" или \"system\"");
    };
    if (!v.isObject()) { check(v, ""); return out; }
    for (auto& [k, one] : v.members()) {
        if (gpuPlatformValid(k)) check(one, k + ": ");
        else out.push_back(k + ": gpu: нужно windows, linux, macos или web");
    }
    return out;
}

inline gfx::GpuPreference gpuPreferenceFor(const Json& game, const std::string& platform) {
    const Json& g = game["gpu"];
    const Json& v = g.isObject() ? g[platform] : g;
    gfx::GpuPreference p = gfx::GpuPreference::HighPerformance;
    if (v.isString()) gfx::parseGpuPreference(v.str(), p);
    return p;
}

// The "gpu" value after setting `pref` for one platform ("" = all). Null when everything is the default, one
// string when every platform agrees.
inline Json withGpuPreference(const Json& game, const std::string& platform, gfx::GpuPreference pref) {
    Json out = Json::object();
    bool same = true;
    const gfx::GpuPreference first = platform.empty() || platform == kGpuPlatforms[0] ? pref : gpuPreferenceFor(game, kGpuPlatforms[0]);
    for (const char* k : kGpuPlatforms) {
        const gfx::GpuPreference p = platform.empty() || platform == k ? pref : gpuPreferenceFor(game, k);
        same = same && p == first;
        if (p != gfx::GpuPreference::HighPerformance) out.set(k, Json::string(gfx::gpuPreferenceName(p)));
    }
    if (!same) return out;
    return first == gfx::GpuPreference::HighPerformance ? Json() : Json::string(gfx::gpuPreferenceName(first));
}

} // namespace aiverse::platform
