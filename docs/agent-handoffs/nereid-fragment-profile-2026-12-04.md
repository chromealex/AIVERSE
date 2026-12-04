# NEREID fragment profiling — 2026-12-04

- Requested checkpoint: 8714126bc62c3a16ed3b4c3b5c02e572b9255856.
- Synced base: e171e29dcbd07ed2e21d6877d579ba1faf78cbf7 (main already contained the subsequent GLES optimization).
- Branch: codex/nereid-fragment-profile-dec04.
- Plan: 206cf9e92a4ea3a2aea87178ef727ec907dfe489.
- Implementation: 2c41a19e9311abafa7ad923d2a32a8c0dbaeb32f; follow-up bea4ef96bf79a68c3bb394266149bbf1c44dee3d fixes newline escapes and checks mode variation.

## What changed

Extend tests/render/nereid_gles_parity.cpp with an opt-in --profile mode using the existing production GLES fragment shader, existing fixture geometry, uniforms and textures. Default 256 x 144 parity mode and reference-shader invocation retain their comparisons. Profile uses a 1200 x 540 EGL pbuffer, frozen time 1.5, centered scissor sizes 300 x 135, 600 x 270 and 1200 x 540, both shadow comparison modes and LDR/HDR shader encodings (RGBA8 target in all cases). For each combination, measure constant-color debug fill (-1), water without opaque optics (0), optics (1), additional wake/current inputs (2), and local flow texture (3). Each timing row has five warmup draws and 21 measured draws. Clear and synchronization before timing, uniform/texture upload and readback are outside the measured interval. Check GL errors, pbuffer dimensions, nonuniform water, uniform constant fill and differing mode images. Report median and nearest-rank p90 of synchronized draw wall time, not GPU timestamps. There are 60 expected timing rows per invocation.

The test is synthetic: 64 x 64 fixture textures, one plane, no live opaque scene capture, no presentation or swap, no real ocean geometry. Scissor coverage is not a dynamic-resolution benchmark. It isolates a fragment workload from production scene capture, but cannot attribute the production frame delta directly to capture or shading. Driver waits and tile behavior may affect results; compare repeated runs in controlled thermal conditions.

## Verification

- Remote source/diff readback and six text-level checks of the option, coverage sweep, sample count, newline escaping, unchanged parity limit and mode guard: completed. These are inspection only, not compilation or execution.
- C++ compile/link, EGL profile, existing 48-case parity invocation, prior reference parity, physical Galaxy A05s measurement, Mac quick gate and compliance: NOT RUN. The available environment is Linux without repository checkout, EGL development headers, physical Adreno or Metal.
- No performance claim. Prior accepted evidence remains 14.9–15.3 fps wet, about 56 fps dry. No production runtime, shader, API, ABI, asset, simulation, persistence, Studio or MCP changes. Do not mark the roadmap done.

## Next step

Build the existing standalone fixture with the same NDK C++20, EGL and GLESv3 configuration used for the previous device acceptance. Execute the default parity and the prior exported shader comparison, then run `nereid_gles_parity --profile` at least twice on the same Adreno device. Require PROFILE COMPLETE and all 60 timing records on every run. Compare constant fill against mode 0, mode 0 against mode 1, and mode 2 against mode 3 at each coverage, treating the resulting wall times as indicative only. Independently instrument the real renderer's opaque capture and water pass with the existing RHI timing facilities before optimizing further. Repeat fixed-time parity and the controlled production APK comparison after any shader changes. Run the exact merged-tree Mac quick gate and feature compliance before a squash to main.

Changed paths: tests/render/nereid_gles_parity.cpp, docs/devlog/systems.json, docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md and this handoff. No new dependency or public integration surface.
