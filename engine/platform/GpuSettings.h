// game.json "gpu": which GPU the game asks for on machines with two of them (docs/gpu-choice.md).
//
//   "gpu": "high-performance" | "low-power" | "system"                 // every platform
//   "gpu": {"windows": "high-performance", "macos": "low-power"}      // per platform, others keep the default
//
// Shared by the platform layer, nemibuild (CMake NEMI_GPU_PREFERENCE), the editor op gpu_preference (MCP)
// and Studio's Build window. The rules are Fledge (engine/fledge/game_settings.fdg). Without the key: high-performance.
#pragma once
#include "engine/data/Json.h"
#include "engine/gfx/GpuPreference.h"
#include <string>
#include <vector>

namespace nemi::platform {

inline constexpr const char* kGpuPlatforms[] = {"windows", "linux", "macos", "web"};   // the rest has one GPU
bool gpuPlatformValid(const std::string& platform);

// Problems of a "gpu" value; empty = fine. Russian, for the editor.
std::vector<std::string> gpuSettingsProblems(const Json& value);

gfx::GpuPreference gpuPreferenceFor(const Json& game, const std::string& platform);

// The "gpu" value after setting `pref` for one platform ("" = all). Null when everything is the default, one
// string when every platform agrees.
Json withGpuPreference(const Json& game, const std::string& platform, gfx::GpuPreference pref);

} // namespace nemi::platform
