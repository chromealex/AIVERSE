# Fledge, core: navigation mesh from triangles, circles, MessagePack

Rule of the owner (2026-12-28): the engine keeps no copies of algorithms. It uses the packages of Fledge and extends them by pull
requests. What it moves must be as fast as before or faster. Both are in `docs/fledge-in-engine.md`.

- **Mesh from triangles.** `engine/nav/NavGround.h` over `navigation/ground` (`engine/fledge/nav_ground.fdg`). Deleted: `NavMeshGeneration.h`,
  `GpuNavGeneration.h`, `NavField.{h,cpp}`, `nav_field.fdg`, the shader `nav_layers.fdg`, their tests and GPU fixtures. Nothing but tests
  and one splat scene used them. Changes in place are in the package, not in the C++ wrapper. The rules differ from the old generator in
  details (the package measures in metres, not on a lattice), so results are not equal to the bit; `nav_generation` has a new digest.
- **`PathScheduler.h`** is deleted: only its test used it. The map grid has `PathRequestQueue.h`.
- **Circles.** The package has no ways between circles. `circle_ways.fdg` is a port and stays here until it is in the package.
- **MessagePack.** `msgpack.fdg` in place of `MsgPack.cpp`; the class `Writer` is gone, nothing used it.

Checks on Linux x64 (gcc 13):

- Mesh, 262144 columns and 16386 triangles: 1610 ms before, 393 ms now. 16384 columns and 1026 triangles: 88 and 24 ms.
- Circles, old C++ against Fledge: 900 scenes with 6 ways each in both number modes, no difference; 2.11 s before and 1.72 s now
  (fixed), 1.20 and 0.88 s (float).
- MessagePack, old against new: 60000 values and 480000 reads with damaged data, no difference, also in the texts of errors.
- `CompositeRegions.h` moved to `tests/libraries/nav_composite_regions.h`: only tests used it.
- Engine build: `nav_circles`, `nav_composite`, `nav_generation`, `nav_links`, `nav_search`, `nav_volume`, `nav_gpu_vulkan` (lavapipe),
  `library_navmesh`, `nemi_remote_tests` and `splat_proxy_scene` pass. NOT RUN: `nav_gpu_gles`, Metal, WebAssembly, `nemi_tests` as a whole.
