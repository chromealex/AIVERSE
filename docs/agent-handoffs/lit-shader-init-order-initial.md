# Windows: some builds no longer start without the main lit shader

Branch `fix/lit-shader-init-order`, base `main` at cec3f65ba5. Code commit 4a7a488786.

## Problem

Some MSVC Release builds cannot start the 3D renderer: `fragment shader: ERROR: 0:49: unexpected token`. The `lit`
fragment source then holds a few garbage bytes instead of the shader. `kLitFSStorage` (the text) and `kLitFS` (a pointer
into it) were two inline variables with dynamic initializers. In such a build the pointer is taken before the text is
built, so it points into the string object itself. A given binary either always fails or never does.

## Change

`kLitFS` and `kLitMSL` own their text in a static local of their own initializer, so there is no second initializer to
order. `modelMslText()` in `ModelShaders.h` already works this way. The shader text is unchanged.

## Evidence

Windows MSVC Release, `sun_vsm_renderer_casters_vulkan`, rebuilt each time: without the fix the renderer did not start in
4 of 5 builds; with it, it started in 4 of 4, and the full test passes. `shader_source_storage`, `sun_vsm_sampling` and
`sun_shadow_slope_glsl` pass on Windows, Linux gcc and clang, and MinGW.

## Not run

macOS and Metal, the Mac quick gate, iOS, Android, the full CTest.

## Next step

Review; squash into main. `SpectraVolumeGpuShaders.h` and `SpectraVolumeRenderShaders.h` use the same two-variable pattern;
no failure was seen there and they are not changed here.
