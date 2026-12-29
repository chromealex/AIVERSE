// Which RHI backend the window starts with on Windows, Linux and Android (macOS / iOS: Metal), and on the
// web (WebGPU or WebGL2, see wantWebGPU).
//
//   game.json  "graphics": "vulkan"                                 // every platform that has it
//              "graphics": {"windows": "vulkan", "android": "gl"}   // per platform, others keep GL
//              "graphics": {"web": "webgl2"}                        // web: "webgpu" | "webgl2"
//   command line  --gfx vulkan|gl        environment  NEMI_GFX=vulkan|gl   (wins over both)
//
// GL is the default. A Vulkan request falls back to GL when the machine has no Vulkan driver.
// The rules are Fledge (engine/fledge/game_settings.fdg).
#pragma once
#include <cstdlib>
#include <string>
#include <vector>
#include "GpuSettings.h"
#include "Platform.h"
#include "engine/data/Json.h"

namespace nemi::platform {

// "webgpu" / "webgl2" only mean something on the web; other platforms treat them as GL.
bool graphicsNameValid(const std::string& name);

// Problems of a "graphics" value; empty = fine. Russian, for the editor.
std::vector<std::string> graphicsSettingsProblems(const Json& value);

// game.json "graphics" -> cfg.graphics for `platform`; keeps a value set before (command line).
void applyGraphicsSettings(AppConfig& cfg, const Json& value, const std::string& platform);

// game.json "gpu" -> cfg.gpu for `platform`; keeps a value set before (command line).
void applyGpuSettings(AppConfig& cfg, const Json& game, const std::string& platform);

// CMake NEMI_GPU_PREFERENCE: what nemibuild read from game.json. The web page needs it (its context exists
// before the content), and the Windows executable is linked with or without the driver exports.
#if defined(NEMI_GPU_LOW_POWER)
inline constexpr gfx::GpuPreference kGpuPreferenceOfBuild = gfx::GpuPreference::LowPower;
#elif defined(NEMI_GPU_SYSTEM)
inline constexpr gfx::GpuPreference kGpuPreferenceOfBuild = gfx::GpuPreference::System;
#else
inline constexpr gfx::GpuPreference kGpuPreferenceOfBuild = gfx::GpuPreference::HighPerformance;
#endif
// Every platform calls it before the device: NEMI_GPU, then cfg.gpu (--gpu, game.json), then the build.
inline gfx::GpuPreference resolveGpuPreference(const AppConfig& cfg) {
    gfx::GpuPreference p = kGpuPreferenceOfBuild;
    gfx::parseGpuPreference(cfg.gpu, p);
    if (const char* e = std::getenv("NEMI_GPU")) gfx::parseGpuPreference(e, p);
    gfx::setGpuPreference(p);
    return p;
}

// The backend to try first: NEMI_GFX, then cfg.graphics.
inline bool wantVulkan(const AppConfig& cfg) {
    if (const char* e = std::getenv("NEMI_GFX"); e && e[0]) return std::string(e) == "vulkan";
    return cfg.graphics == "vulkan";
}

// Web: game.json "graphics" -> "webgpu" asks for the WebGPU backend, "webgl2" (or "gl") keeps WebGL2.
// The page URL `?gfx=webgpu|webgl2` overrides it (PlatformWeb). Without either, builds that ship a WGSL
// pack (CMake NEMI_WEBGPU + NEMI_WEBGPU_PACK -> NEMI_WEBGPU_DEFAULT) start on WebGPU (stage W5
// of docs/webgpu.md), others on WebGL2. WebGPU falls back to WebGL2 when the browser has no adapter or
// device, when the pack is missing, and reloads on WebGL2 on a pack miss or a lost device.
#if defined(NEMI_WEBGPU_DEFAULT)
inline constexpr bool kWebGPUByDefault = true;
#else
inline constexpr bool kWebGPUByDefault = false;
#endif
bool wantWebGPU(const AppConfig& cfg, const std::string& urlOverride, bool byDefault = kWebGPUByDefault);
// WebGPU asked for by name (URL or game.json), not by the build default: then no device policy applies.
inline bool webGPUAskedExplicitly(const AppConfig& cfg, const std::string& urlOverride) {
    if (!urlOverride.empty()) return urlOverride == "webgpu";
    return cfg.graphics == "webgpu";
}
// Device policy of the default (auto) choice: GPUs where the WebGPU path measured slower than WebGL2 start on
// WebGL2. Adreno 6xx and older (Samsung A05s, Chrome 158: match 35.8 fps on WebGPU vs 59.9 on WebGL2, the
// screen pass fragment work, docs/webgpu.md "Device policy"). Adapter info strings as the browser gives them
// (GPUAdapterInfo vendor / architecture / description, lower case in Chrome). Returns the reason or "".
std::string webGPUAutoPrefersWebGL2(const std::string& vendor, const std::string& architecture, const std::string& description);

} // namespace nemi::platform
