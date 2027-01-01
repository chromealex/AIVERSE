# fledge-view, stage 4: drawing of particles

Owner: view, fx, ui. Branch `claude/project-thread-fwc56w`, into the port branch, target `6.0.0`.

- `engine/fledge/fx_draw.fdg`: what is seen, order, corners of quads, meshes and trails, lights; export `nemi_fdg_fx_draw` writes into the
  memory of the caller. `engine/fx/FxRender.cpp` keeps the names and hands over to the renderer.
- Test `tests/fledge/particle_drawing.cpp`; its digest is the one of the old C++.
- `SpectraGpuVmDispatch.h` and `tests/spectrafx_vulkan_allocator.cpp` use the numbers of the program, the old enumerations are gone.

Differences and measurements: docs/fledge/view.md. 0.82 of the old time over all example effects; slower are pictures with fewer than 10
particles, about 0.1 us each.

Results on the merged tree (Linux x64, GCC, Release): `nemi_tests` 280964 checks, 0 failed; CTest of `fledge_`, effects and Spectra: all that
were built pass (see `git log` for the tree). Not built here: 18 tests of other areas; not run: OpenGL ES (no EGL), the Vulkan allocator
(skipped), WebAssembly, macOS, Windows and phones.

Next: `engine/spine`, then `Spectra*`, the keyboard, fonts and `UiRender`.
