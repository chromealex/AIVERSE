# fledge-engine — stage 54: MACRO over frames and its rays

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-31.md.

- `macro_trace.fdg` finds the grain that a ray meets, `macro_history.fdg` mixes a pixel with the pictures before it, `macro_graph.fdg` gives both the
  place for a shader graph, `model_draw.fdg` is the part of a model that all of them use. `macro_trace_check.fdg` is only for tests.
- `MacroSurfaceRayText.h` and `MacroHistoryProgram.h` choose the variant (faces of a grain, graphs, stored or not).
- Deleted: five `PrismaMacro*Shaders.h` and `MacroSurfaceRayGpu.h`.
- `tests/render/macro_renderer_materials_metal.cpp` reads rows from the top on Vulkan too, and leaves out the part with many draws in one call
  where a uniform block is smaller than 32 instances. The old shaders failed at the same place with the same 61 pixels: a fault of the test.

Results (Linux container, Mesa in software):

- `macro_material` passes; `macro_renderer_materials_vulkan`: 28 parts pass, and all numbers of the history are those of the old code
  (one face 1348, 1407, 76; two 18, 34; triangles 50, 21; 16 faces 95; 128 faces 63; moved camera 41, 46; STRATA 42).
- `macro_renderer_materials_vulkan` passes to its end on Vulkan for the first time (110 checks). It had stopped at "actual GPU STRATA selection
  dispatch": the test asked for a cut with an error of 100 000 pixels, `StrataGpuCulling` takes at most 10 000 (since 2026-11-19, before the
  test). The two calls ask for 10 000 now and must still give the one coarse cluster.

NOT RUN: MSL on a Mac, a real GPU, WebGPU, Studio.

Next: docs/agent-handoffs/fledge-engine-kernels-33.md.
