# fledge-engine — merge of the shader stages 39 to 42, the repairs of the sea in Fledge

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. Merged: `feature/aiv600_fledge_engine` at `7a102854f0`.

`6.0.0` had six repairs of the spectral sea in the GLSL of `NereidSea.h`, and `feature/aiv600_fledge_engine` had moved that GLSL to Fledge without
them. They are in `sea_lens.fdg` and `sea_surface.fdg` now: `land_before`, the high rock in `tells`, the rings by series near the eye, the sheet of
the ground from 80 m on, no surf where the bed falls within a pixel, no run of a wave up a wall, dry sand above the waves behind a bank. The
derivatives they need are taken for every pixel, before one ends. The part on the CPU (`evenOut`) came in unchanged.

`nereid_sea_renderer` keeps the tests of both sides; `shade` uses the host `sea_even`.

Results (Linux container, Vulkan of Mesa in software, Release):

- PASSED: `nereid_sea_renderer`, the rock (1 of 972 points beside it, 1 at its foot, 1 on its wall) and the sheltered beach (0 of 800 columns)
  with it; `ecs_nereid_spectral_sea`; `nemi_compute_gpu_vulkan`; `shaders.py --check`, `generate.py --check`.

NOT RUN: GLES, Metal, a real GPU, WebGPU, MSVC, Studio, the whole suite.

Next: the headers of `engine/spatial` and `engine/nav` that the packages replace.
