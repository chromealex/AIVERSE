# fledge-engine — stage 53: MACRO on the screen

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-kernels-30.md.

- `engine/compute/shaders/macro_screen.fdg` has five kernels: `evaluate` (grains at the samples of a pixel), `resolve` (their sum), `capture` (a tile of a
  picture as samples), `compose` (the tile into the picture of the scene), `feather` (its soft edges).
- `MacroGpuScreen.cpp` makes them with one function instead of five.
- Deleted: `MacroScreenResolveShaders.h`, `MacroTile{Capture,Composition,Feather}Shaders.h`.

Results (Linux container, Mesa in software): `macro_gpu_screen`, `nemi_macro_gpu_screen_vulkan` (every kernel against the CPU twin),
`macro_renderer_vulkan` and `macro_renderer_gallery_vulkan` pass.

NOT RUN: MSL on a Mac, a real GPU, WebGPU, Studio.

Next: docs/agent-handoffs/fledge-engine-kernels-32.md.
