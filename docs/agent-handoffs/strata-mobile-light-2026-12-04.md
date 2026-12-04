# Mobile lighting, 2026-12-04

Implementation 32394a90a7b1694433dc00c8a526f9dd7311f33d on codex/strata-mobile-light-dec04.
engine/render/{Renderer3D.cpp,Renderer3D.h,Renderer3DModels.cpp,Shaders.h,LightShaders.h}
and engine/view/game/GameTerrainRender.{cpp,h} select a separate shader only
for mobile Low single shadow comparison on GLES3 without a static light grid
or a tap override. The general terrain pipeline is retained for other views.
No reduction in model, textures, shadow taps, target size or material quality.
No asset or uniform migration. Metal/Vulkan retain their general path.
tests/render/sun_shadow_slope_glsl_test.cpp passed glslang on arm64 macOS
including all six new GLSL ES variants, hardware and software comparison.
MSVC string limits and git diff --check passed. Android arm64 release built.
Galaxy A05s GLES3, 1200x540, original Loarre GLB and scene pack, 900-frame
camera flight then hold. Android PerfLog excludes its initial five-second
window (24.1 fps here). Next 1200 frames 32.3 fps, p95 34.85 ms, 158 frames
over 33.33 ms. All four STRATA windows cooked, zero failures or fallbacks.
This is not a sustained minimum. Next check paired pixels, repeat the launch,
incorporate Metal AO fix and run the complete integration gate.
