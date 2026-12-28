// GLSL defines a game host chooses for phones, tablets and web pages, shared by GameClient and by the actor and
// voxel hosts. Call before Renderer3D::init: no lit pipeline may exist yet.
#pragma once
#include "engine/platform/Platform.h"
#include "engine/render/Renderer3D.h"
#include <cstdlib>
#include <string>

namespace aiverse::client {

// For hosts that never set a static light grid (LightSystem refuses one afterwards).
inline void applyHostShaderDefines(render::Renderer3D& renderer, gfx::Device& device) {
    std::string glslPrelude;
    // GLES / WebGL: these hosts never set a static light grid, so its GLSL stays out of every lit program
    // (LightShaders.h AIVERSE_NO_LIGHT_GRID). Galaxy S7 (Mali-T880): first map frame 66 s with it, 15 s
    // without; Galaxy J5 2017 lost the WebGL context during those builds. AIVERSE_LIGHT_GRID=1 keeps it.
    // Vulkan on a mobile GPU takes the same mobile GLSL path (Renderer3D::mobileGlslBackend): the Vulkan
    // backend applies this prelude too. Galaxy A05s Vulkan ran at a quarter of the GLES rate without it.
    const bool mobileGlsl = render::Renderer3D::mobileGlslBackend(device);
    if (mobileGlsl && std::getenv("AIVERSE_LIGHT_GRID") == nullptr) {
        glslPrelude += "#define AIVERSE_NO_LIGHT_GRID 1\n";
        renderer.lights.setStaticLightGridShaders(false);
    }
    // Touch devices on GLES: hardware PCF for the sun shadow (Shaders.h AIVERSE_HW_SHADOW), set before any
    // lit pipeline exists. Adreno 610: the manual bilinear filter cost ~6 ms a frame at 540p.
    if (platform::isTouchDevice() && mobileGlsl) {
        const char* e = std::getenv("AIVERSE_HW_SHADOW");
#if defined(__EMSCRIPTEN__)
        // WebGL: only with AIVERSE_HW_SHADOW=1. Chrome on ANGLE D3D11 draws no sun shadow with it, and
        // Chrome on Mali-G77 gets slower (8.2 against 11.2 fps in skirmish).
        const bool hw = e && *e == '1';
#else
        const bool hw = !(e && *e == '0');
#endif
        if (hw) { glslPrelude += "#define AIVERSE_HW_SHADOW 1\n"; renderer.setHardwareShadowCompare(true); }
    }
    if (!glslPrelude.empty()) device.setGlslPrelude(glslPrelude);
}

} // namespace aiverse::client
