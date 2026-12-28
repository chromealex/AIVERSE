# fledge-sim — stage 3: PHYSIS

Owner: engine. Branch `claude/project-thread-gwrynk`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Parts and times: docs/fledge/sim.md.

- In Fledge now: climate, wetness and seasons (`climate.fdg`), snow (`snow.fdg`, `snow_volume.fdg`), fire, floods and quakes (`disasters.fdg`), wind,
  storms, gravity and loads (`winds.fdg`), airs and weather banks (`weather.fdg`), lightning (`lightning.fdg`). The C++ of these is deleted; the
  headers of `engine/physis` gather rows from the world and call `engine/fledge/Weather.h`.
- Still C++: tornadoes (path, fire, scour, embers), tracks in snow, stress of trees, the spatial index, saving, configuration and the systems.
- `engine/cloth/Volume.{h,cpp}` was deleted here and came back in Fledge: docs/agent-handoffs/fledge-sim-volume.md.

Results (Linux container, x64, GCC):

- Old against new on whole worlds with random input, equal to the bit with both numbers of the simulation (`Fixed` and `FloatReal`): 1.2 million
  numbers for each seed. `tests/fledge/physis.cpp` keeps digests of the old C++ for both.
- CTest passes: `fledge_physis` and all tests of PHYSIS, snow and weather (60), `physis_mcp` and `weather_frame_gles3` among them.
  `weather_frame_vulkan` was skipped by itself, there is no Vulkan device.
- Cloth without the deleted files: the library, its renderer and 5 tests (`cloth_runtime`, `sleep`, `lod`, `gpu`, `render`) build and pass.
  `cloth_gpu_parity_*` was not built.

NOT RUN: the whole suite, Box3D tests, Metal, WebAssembly, MSVC, macOS, iOS, Android.

Next: tornadoes and tracks in snow, then mechanics.
