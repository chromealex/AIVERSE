# webgpu-web: 3D textures, order of updates, GLSL text (2026-12-26)

Branch: claude/project-thread-75tbom, base origin/main 6ee31771. Owner: render (engine/gfx). Details: docs/webgpu.md,
"3D textures, compressed arrays, views and samplers". Reason: the planet scene of AIVERSE-SDK-GENESIS did not start
on WebGPU: it needs volumes and compressed arrays, and its shaders use forms of GLSL the translation did not know.

## What changed
- engine/gfx/webgpu/GfxWebGPU.cpp: Texture3D, compressed 2D arrays, texture views and samplers, buffer and texture
  updates in call order, uniform blocks up to 16 KiB, the pack's address through Module.locateFile.
- engine/gfx/vulkan/VkGlslText.cpp: sampler lists, several main() bodies. Other bodies keep their text and pack key.
- tools/webgpu/glsl_webgpu_spv.cpp: fragment inputs take the location of the vertex output of the same name.
- tools/webgpu/smoke.mjs: volume check, AIVERSE_WEBGPU_SWIFTSHADER. tests/webgpu: smoke app, corpus, glsl_text_test.cpp.

## Evidence (cloud container, headless Chromium on SwiftShader, 2026-12-26)
- `AIVERSE_WEBGPU_SWIFTSHADER=1 node tools/webgpu/smoke.mjs`: PASS x3 (webgpu, fallback, webgl2).
- `glsl_text_test`: ok (built directly with g++, not through CTest).
- Planet scene, the Alps, a tropical forest, rain over the ocean: 271 of 271 recorded programs translate to WGSL. The Alps draw with no
  WebGPU validation error and differ from WebGL 2 in 0.25 % of the pixels (by more than 12 of 255). Before: 113 of 186.
- Not run: the full CTest suite, native Vulkan with the changed GLSL text, Metal, any hardware GPU or phone,
  existing game packs, -Werror builds.

## Next
Cube textures, storage 3D textures; varying locations by name in the native Vulkan compiler.
