# fledge-engine — stage 16: Delaunay triangulations and exact signs

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-shapes.md.

- `engine/fledge/exact.fdg` has the exact signs (side of a plane, sphere, turn), `delaunay.fdg` the triangulations in the
  plane and in space and the search for the cell of a point. `engine/spatial/Tetrahedralization.h` and `Delaunay2.h` keep
  their classes and call it through `engine/fledge/Delaunay.h`.
- `solids.fdg` uses the same points of 64 bits.
- `delaunayFanReference`, the CPU reference of the GPU twin, stays C++, and so do the neighbours and Voronoi cells of
  `Delaunay2`.
- The package `mesh-fracture` links `nemi_fledge` now, as do the tests that use these headers.

Results (Linux container):

- 6000 point sets in space (loose, lattices, on one plane, on a sphere, very large, up to 3000 points; 2.3 million cells),
  180000 searches and 4000 sets in the plane give the same as the C++ to the bit. Time against the C++: space 1.03 to 1.07,
  search 0.95, plane 0.96 and 0.65 with 3000 points.
- `tests/fledge/delaunay.cpp`: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: 20 of 20, all `fledge_*`, `library_mesh_fracture`, `modeling_volume_fields`, `spatium_structures44` and `45`,
  `spatium_gpu_gles`.

CI: run 52187082812 (stages 1 to 7) ended with 12 of 14 jobs passed. Windows MSVC failed in `agent_work_copies` only, which is not
part of this work. The macOS and iOS job failed in its build step; its log was not available. The disk of the Mac runner is
full, so no new run is started until there is room.

NOT RUN: the whole suite, `nemi_headless` and the game library since stage 14, Studio, the Metal and Vulkan twins, and stages 8 to
16 with MSVC, on macOS, iOS and Android.

Next: other spatial structures that are built once (bounding spheres, sphere topology), joints, texture bake.
