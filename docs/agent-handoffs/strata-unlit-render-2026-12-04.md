# Unlit model lighting, 2026-12-04

Branch codex/strata-unlit-dec04, code db3738b71361cf71fd5346aa14c65f93611857a5.
Paths: engine/render/ModelShaders.h, tests/render/sun_shadow_slope_glsl_test.cpp,
docs/agents/feature-policy.json, docs/devlog/systems.json,
docs/features/strata-unlit-render.json and docs/agent-handoffs/strata-unlit-render-initial.md.

GLSL and Metal now branch after material graph sampling and Luma capture.
The fixed-light formula is unchanged. The shared finish still applies emission,
team colour, flash, fog, tone conversion and opacity. No new shader variants,
bindings, runtime allocations, pack changes, project fields or geometry edits.
Existing STRATA visibility, shadow submission and LOD selection are unchanged.

Mac arm64: built sun_shadow_slope_glsl_test.cpp with clang++ -std=c++20
and Homebrew glslang. All 15 checks passed, including ES 300 low masked,
330 core, 450 and Vulkan cascade. Built rt_gbuffer_shader_compile.cpp with
VkShaderCompiler.cpp, glslang and SPIRV. PASS including G-buffer MRT,
HDR and LDR permutations. Extracted kModelMSL with colorShaderPrefix(true,
quality==2), AIVERSE_INST 28 and AIVERSE_Q 0, 1 and 2. All three compiled
with xcrun -sdk macosx metal -c. tools/msvc/check_string_limits.py reported
zero oversized pieces. git diff --check and draft manifest validation passed.
These compiler checks do not establish Metal, Vulkan or GLES runtime performance.

The first two Chrome attempts with matched fragment source stopped before
the comparison frame. The first showed a tab error and the second lost the
browser process. No attribution to the shader without further evidence.

The third run completed. An instrumented test page substituted only the three
GLSL hunks extracted from kModelFS before and after the change in the same
Wasm build, with the original GLB e6771ed6004ea53ee58fb7a9d5389fdab92a2a2b53fd902f560a5b2ac4b36510,
seed 3 and fixed camera 32,40,26,38,200. The browser exposed no GPU timer.
The 90 requestAnimationFrame samples after 30 warm-up frames averaged
230.02 ms (4.35 fps), versus 612.47 ms for 30 baseline samples. Same
540 x 1096 surface and 1024 square shadow map. A preliminary depth-equal
replay over the finished pass changed pixels and is not a parity check.
Next: compare independent render targets, verify a rebuilt binary on-device,
profile remaining geometry and shadows, and run the merged-tree gate.
30 fps, peak memory and default enablement remain open.
