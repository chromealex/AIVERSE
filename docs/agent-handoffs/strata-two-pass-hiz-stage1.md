# Two-pass Metal Hi-Z — 2026-12-04

Branch `codex/strata-hiz` from `386f44a1d7c0cb469432e0dd1c6017ba35fe36ea`.
Implementation and tested SHA `e6158f83c0d11934b171782fb4bb51bb367348e8`.

## Ownership and scope

- `engine/render/GpuTwoPassOcclusion.h` borrows the exact frame/submission records from `engine/render/GpuSceneDrawCommands.h`. It owns two sparse argument buffers and one pyramid, ordered on the same Metal command queue with no readback in gameplay. It reuses LumaWeave min/max levels, dispatch and retirement.
- `engine/render/Renderer3D.h`, `engine/render/Renderer3D.cpp`, `engine/render/Renderer3DModels.cpp` implement the main offscreen opaque partition, loaded-pass replay and native switch. Only successfully encoded early slots are replayed. A failed depth refresh preserves all deferred arguments. Cold, resize and frame-gap histories start with ordinary draws. Previous depth may delay, never finally reject.
- `engine/gfx/metal/GfxMetal.mm` admits 2D RG32F storage. `engine/render/GpuOwnedMemory.h` accounts for RG32F. `CMakeLists.txt` and `tests/render/metal_two_pass_hiz.mm` contain the opt-in test.
- Documentation and delivery are in `docs/strata.md`, `skills/visuals/aiverse-strata/SKILL.md`, `docs/devlog/systems.json`, `docs/agents/feature-policy.json`, `docs/features/strata-two-pass-hiz.json`, `docs/agent-handoffs/strata-two-pass-hiz-initial.md`.

## Verification

On macOS arm64 Apple M3 Ultra, clean code SHA above. Set B=$BUILD_VOLUME/AIVERSE-builds/strata-hiz, TMPDIR=$B and CLANG_MODULE_CACHE_PATH=$B/modules. The exact compiler and runtime commands are captured in `docs/evidence/strata-two-pass-hiz-metal-20261204.json`. Metal API validation enabled, real RHI indexed GPU indirect draws, depth reduction, recheck, GPU argument and color readback passed. Nine frame counts on a 33×17 target were 0, 0, 45, 0, 45, 0, 1, 0, 1. A full disocclusion and failed depth access both revealed all 45 expected pixels. Two one-pixel holes at different Y positions survived. Near-plane crossing, bias, disabled draws, duplicate same-frame begin and pooled index/base offsets were checked. Clang arm64 syntax-only passed for both modified renderer translation units. Initial fixture link needed a headless content-reader stub like the existing texture fixture. That was fixed before the recorded run.

## Integration and next checks

Enable `AIVERSE_GPU_AUTHORED_DRAWS=1 AIVERSE_GPU_TWO_PASS_HIZ=1` with GPU ICB, adaptive batching, capture and MRT off. Inspect `Renderer3D::gpuOcclusionRetestSlots()` for nonzero submissions. Draw arguments with `gpuLodAvailable` retain the original GPU buffer, including both halves of the parallel LOD fade implementation. Both agents confirmed the common record prefix, stride and branch ownership. Re-run after integration and obtain a full-scene camera motion A/B/A capture and CPU/GPU timing. The headless fixture exercises actual Metal RHI but does not create a complete Renderer3D game. No timing win is claimed. Vulkan, other Apple devices, integrated application parity, combined GPU LOD build and merged-tree quick gate remain unverified on this branch. Keep opt-in.
