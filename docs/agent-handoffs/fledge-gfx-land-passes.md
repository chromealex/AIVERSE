# fledge-gfx — passes that draw the ground

Owner: render. Branch `claude/project-thread-js72uj`, into `claude/project-thread-85kgdi`, target `6.0.0`.

`land_passes.fdg` decides for `GeometryClipmapGpuRenderer` which variant of the shaders a pass takes, whether it may draw, which blocks it draws, whether a mask and
its seams are good, which slot is free, and the key of a still ground. `GeometryClipmapGpuRenderer.h` had 1390 lines of code and has declarations now;
`GeometryClipmapGpuRenderer.cpp` (library `nemi_models`) keeps the leases, handles and stats that C++ callers share.

Run on Linux with a device that pretends: `geometry_clipmap_gpu_contract`, and the same test with a record of every call against the C++ before. The numbers are in
`docs/fledge/render.md`. Not run: a real graphics card, the other tests that include the header (they link `nemi_models` already).

Left in C++: `GeometryClipmapLumaPublication.h`. It hands objects of C++ from one owner to another; it goes with `LumaWeavePostProcess` and `LumaMixedCasterRoster`.
Slower: 0.2 microseconds for each pass over the ground.

Next: `GiGpu*.h`, `GiMainGpuBridge.h`, `GiChunkedGeometry.h`.
