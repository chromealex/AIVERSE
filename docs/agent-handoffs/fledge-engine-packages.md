# fledge-engine — stage 40: grids from the package, unused C++ of the library gone

Owner: engine. Branch `claude/project-thread-85kgdi`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-text.md.

- Package `grid` of Fledge (pinned in `engine/fledge/fledge.toml`) took the place of `Grid.h`, `GridFields.h`, `GridSimd.h` and
  `GridVolume.h`. C++ callers (the GPU twin, its checks, the twin bench) use `engine/fledge/Grid.h`.
- Deleted without a wrapper, as nothing in the repository called them and Fledge has them (`geometry`, `sampling`, `random`,
  `grid`): `Geometry2D.h`, `GeometryClip.h`, `Voronoi.h`, `GeometryManifold.h`, `GeometryContactCache.h`, `GeometrySweep.h`,
  `RandomSampling.h`, `RandomSequences.h`, `SpatialSampling.h`, `BlueNoise.h`, `GridWatershed.h`. These were not compared with the
  packages here. Fledge has no `Xoroshiro128Plus` and no `approximateNormalQ16` (it has `random.normal`, in floats).
- `Geometry3D.h`, `GeometryDistance.h`, `GeometryConvex.h`, `GeometryEPA.h` stay for now: the check of the GPU convex query
  compares with them.
- The twin catalog has no entries for the watershed and planar Voronoi any more: they never had a twin.

Results (Linux container):

- `tests/fledge/grid.cpp`: 400 random grids and boxes, results recorded with the C++ before. The same on x64 and in WebAssembly
  (Emscripten 6.0.13, Node).
- `nemi_compute_gpu_vulkan` on the software Vulkan driver: all twins pass, those of the grids bit for bit.
  `nemi_twin_bench_vulkan`: exit code 0.
- CTest, 6 of 6: fledge_grid, compute_policy, compute_profile, nemi_library_tests, spatium_queries45, simd_bench.
- Milliseconds before and now, 512 x 512 cells: squared distance 5.2 and 4.9, parts 6.6 and 5.5; parts of 64^3 cells 15.5 and
  11.3. **Slower**: spreading a value 16 steps, 3.0 and 57 (the C++ used SIMD). Only checks call it, not the engine. Before the
  engine uses it, the package needs a faster row.
- `shaders.py --check` is up to date with Fledge 7be49c8 (`claude/shader-gaps`).

NOT RUN: the whole suite, GLES, Metal, Studio, the engine in WebAssembly, MSVC, macOS, iOS, Android.

Next: package `noise` for `Noise.h`, `NoiseBatch.h`, `NoiseSimd.h`; then `bignum`, `spatial`, `navigation`.
