# Fledge port: searches among boxes, floods and neighbours, on the CPU and on a device

Branch `claude/project-thread-85kgdi`, compiler 90dc4d3cc0. Modules, C++ sides and times: `docs/fledge/core.md`, "Boxes on the graphics device".
`NeighborDistance.h` and the choice of a SIMD backend by the caller are gone; `GpuFlatQuery::supportedOn` is `gpuKernelSupported`.

Checked with gcc 13, Linux, old C++ against Fledge:
- 13,440 random questions on the CPU: the same bits; the spheres also with `NEMI_NUMERIC_FLOAT=1`.
- 3,400 random runs on a device that writes down each call, about a third of them reaching a dispatch: the same calls. 10 runs differ on purpose: a missing or unusable list
  of neighbours of a geodesic sphere is refused now.
- `spatium_*`, `simd_*`, `liqua_test`, `liqua_ecs` tests; `spatium_gpu_*` and `nav_gpu_*` on llvmpipe with Vulkan and GLES: passed.

Not proven yet: `liqua_flip_test`, `game_orca_gpu_*`, `compute_gpu_vulkan`, `video_mocap_gpu_vulkan` failed here when linked with libraries of an older tree
(they crash in other parts whose headers changed); they pass in the older tree and have to be run in the next build of the whole.
Not run: clang, a real GPU, Metal, WebGPU, Studio, Windows, macOS, phones. Slower than before: the list in `docs/fledge/core.md`.

Next: the routes of STRATA over these trees, then caves, water scenes and the terrain runtime.
