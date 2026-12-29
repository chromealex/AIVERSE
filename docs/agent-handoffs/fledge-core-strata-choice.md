# Handoff: STRATA: choosing clusters on the device

2026-12-29, landed in `claude/project-thread-85kgdi`: 729ba35f7d. Written after the stage, from its commits, `docs/fledge/core.md` and the full test run.

## Done

- `strata_cull.fdg`, `strata_mask.fdg`, `strata_scene_tree.fdg` replace the C++ of `StrataGpuCulling`, the prefilter and the two owners of snapshots. Connected.

## Results

- 1.8 million random operations in 1,500 runs with refused uploads, dispatches and buffers: every buffer, upload, kernel, number and receipt as with the C++.
- One difference on purpose: the kernels of a mask are made once for all three storages.
- One choice with all calls of a test device, C++ / Fledge: 13 / 16 us.
- Full run on Linux x64 at 37ee8644ff (whole set: 1514 of 1543 passed). Passed here: `strata_gpu_culling`, `strata_gpu_scene`, `strata_vulkan_compile`, `strata_vulkan_kernel`.

## Not run, open

- Metal.
- Real graphics cards.

## Next

- See `fledge-core-strata-modules.md`.
