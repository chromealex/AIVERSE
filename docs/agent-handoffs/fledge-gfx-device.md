# fledge-gfx — stage 6: a graphics device for code in Fledge

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

Code in Fledge can use a graphics device: `engine/fledge/gpu.fdg`, `gpu_draw.fdg`, `gpu_rays.fdg` and `gpu_trace.fdg` have all 121
operations of `gfx::Device`. C++ hands a device over with `gfx::DeviceDoor` (`engine/fledge/DeviceDoor.h`); how is in `docs/fledge/gfx.md`.
The first user is the radix sort, `engine/fledge/gpu_sort.fdg`: `engine/spatial/GpuRadixSort.h` keeps its class and calls it.

`engine/fledge/gpu.c` is a part of `generated/nemi_fdg.c` (`WITH_C` in `tools/fledge/generate.py`), so scripts that compile that one file
need no change.

Run on Linux x64, GCC 13, Release: `fledge_gpu_door` (every operation, and a picture on lavapipe), `splat_gpu_vulkan`, `spatium_gpu_vulkan`,
`splat_gpu_gles`, `spatium_gpu_gles` and `simd_neighbor` pass. The sort gives the same bits as before.
Not run: macOS with Metal, Windows, web, real GPUs.

Slower than C++ for now: four calls of a device take 17.7 ns, 6.7 before, because they go through `DeviceDoor`. When the backends take their
commands from Fledge without C++ between them, that way goes.

Next: texture streaming on top of `gpu_draw.fdg`. It waits for a Fledge whose libraries may keep objects.
