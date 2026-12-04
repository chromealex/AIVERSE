# NEREID compute ripple packet refinement — 2026-12-04

Base 01dd559e4f31a345c4d722720f9149fbcef43be3. Branch codex/nereid-gpu-ripple-cull-dec04.

Implemented opt-in native GLES compute mask consuming CPU-selected compact atlas ranges and certified draw-local bounds. One invocation per draw, bounded 4096 rows, mask in RGBA16F exact nibbles; GLSL compact draw consumes mask through slot 8, no production readback. Only ordinary circular unfiltered Gaussian events are eligible for rejection beyond 17m radial separation. Translation-only expanded bounds, coordinate/extent guards; directional wakes, unknown geometry and optics LOD retain all. Same-frame/fence-safe six slots of 128 KiB rows + 32 KiB mask, maximum 960 KiB requested GPU bytes. No waits. Unsupported compute or mask failure retains prior rendering. Per-item mask prevents adjacent range merging while active; benchmark tradeoff explicitly pending. CPU still owns source event Top-K, complete GPU candidate selection deferred until LENS packet contracts carry complete candidate sets. No ECS/simulation mutation.

Tests: actual production compute shader/storage image sampled by diagnostic second compute pass, 65 rows including second mask row and keep-all/empty/directional/inner/outer cases; native CI added. Renderer integration and physical profiling unverified. No automatic enable, no main merge. Source edits and connector push only; no native compilation claimed.

Changed: engine/render/{NereidRippleGpuCull.h,NereidRippleAtlas.h,Renderer3D.h,Renderer3D.cpp,Shaders.h}, apps/renderbench/Bench.h, tests/render/nereid_gles_ripple_gpu_cull.cpp, CMakeLists.txt, focused CI/runner, ocean-lod documentation and this handoff.
