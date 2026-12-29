# STRATA in Fledge: what is drawn, debugging pictures, rows for the graphics card (2026-12-29)

- Done: `strata_frontier.fdg`, `strata_debug.fdg` (9c55813ca6), `strata_gpu_rows.fdg` (this commit). The C++ sides are in
  `engine/render/StrataPortableRender.cpp`, `StrataDebugView.cpp`, `StrataGpuScene.cpp`.
- Compared with the C++ of 13a9264a51 by `tests/fledge/strata_draw.cpp`: 12,000 rounds of drawing and 20,000 random models for the graphics card
  give the same bytes, reasons and calls of the device; every third model is spoiled. gcc, x86-64.
- Passed by hand: strata_gpu_scene, strata_gpu_culling, strata_vulkan_kernel (lavapipe).
- Seven targets that a build of d5311a3956 on a Mac could not link or compile are corrected here (umbra, ecs_transmute, motion, vivid_renderer_preview,
  ray_passes, two Metal tests of SpectraFX). Not built on a Mac since.
- Not run: real graphics cards, Metal, MSVC, the whole set of tests at this commit.
- Next: the glue that is left in `engine/render/Strata*` (disk pages, streaming, building of models), then engine/core.
