# fledge-render — stage 9: scans as a camera sees them, their ground and light

Owner: render. Branch `claude/project-thread-nbcijd`, target `6.0.0`. After docs/agent-handoffs/fledge-render-splats-1.md.

- `engine/fledge/splat_view.fdg` puts points into the picture and sorts them, `splat_picture.fdg` draws them on the CPU, `splat_ground.fdg` has the
  solid ground, its mesh and the light. They are the reference for the shaders of the same names.
- `engine/render/splat/SplatView.cpp` hands lists over; the headers only declare. `splatProxyCell`, `splatLightLane`, `projectSplatCpu` had no callers
  outside of their headers and are parts of the loops now.
- `tests/fledge/splat_view.cpp`: random clouds, cameras, pictures, grids and lights. Old against new: 15 000 cases with five seeds, the same bits.

Left in C++ until who calls them is in Fledge: `SplatProxyScene.h`, `SplatLightBake.h` (make a `Json` and a light map), `SplatComponents.h`,
`SplatSceneDocument.h`; `SplatRenderer.h` and `GpuSplat*.h` go with the renderer passes.

Speed: docs/fledge/render.md, "Scans made of soft points".

Checked on Linux, GCC, Release: `ctest -R "splat|fledge_splat"` passes, also `splat_gpu_vulkan` and `splat_gpu_gles` (Mesa software drivers,
`EGL_PLATFORM=surfaceless`), which compare the shaders with this reference, but not `splat_ops`, which starts
the `nemimcp` binary.

NOT RUN: a real graphics card, a frame, Studio, the client, MSVC, macOS, iOS, Android, WebAssembly.

Next: the rest of MACRO and STRATA.
