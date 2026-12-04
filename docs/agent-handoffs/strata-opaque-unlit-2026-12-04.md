# Opaque Unlit draw path, 2026-12-04

Code c98ff001ecff9dc351a9cb945bd32b091dc7c020.
Changed engine/render/{Renderer3DModels.cpp,ModelShaders.h},
tests/render/sun_shadow_slope_glsl_test.cpp, docs/devlog/systems.json,
docs/features/strata-unlit-render.json, docs/strata.md,
docs/evidence/strata-unlit-android-20261204.json and
docs/agent-handoffs/strata-opaque-unlit-initial.md.

Bit 22 separates both shader and pipeline variants. Only non-instanced
opaque Unlit colour draws with no fixed light or authored effects qualify.
Keep the ordinary shader for masked, dissolved, actor reveal, mixed, graph,
debug, auxiliary capture and MRT passes. The common base texture, team
tint, emission, flash, fog, tone and alpha finish remain. No new uniforms,
scene options, model data or shadow policy. No change to STRATA selection.

Mac arm64 clang++ sun_shadow_slope_glsl_test with glslang passed all
ordinary cases plus ES 300 and 450 HDR at each quality. xcrun metal -c
with AIVERSE_OPAQUE_UNLIT=1 produced three AIR files. MSVC string check OK.
Emscripten incremental Release rebuilt the affected translation unit and
relinked the runtime. Android Gradle offline arm64 release built successfully.
Instrumented variant 17.0 fps. Production engine files on GLES, original
castle pack, 1200 frames: 17.3 fps, 57.69 ms average, 63.12 ms p95.
All frames over 33 ms. Earlier paired variant 12.2 GLES / 9.2 Vulkan.
Next record production Vulkan and WebGL comparisons and run merged Mac gate.
