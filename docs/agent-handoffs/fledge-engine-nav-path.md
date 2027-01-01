# fledge-engine — stage 13: paths over a navigation mesh

Owner: engine. Branch `feature/aiv600_fledge_engine`, target `6.0.0`. After docs/agent-handoffs/fledge-engine-silhouettes.md.

- `engine/fledge/nav_path.fdg` has the searches of `nav::Mesh` (from rectangle to rectangle, from door to door, over off-mesh
  links) and the funnel. `engine/nav/NavMesh.h` calls it through `engine/fledge/NavPath.h`. After a refresh the mesh keeps its
  rectangles and portals one after the other in memory, and Fledge reads them in place.
- `engine/fledge/real.fdg` has the numbers of the simulation, `Fixed` and the double of the float mode, behind one interface.
  This is the first ported code that the simulation runs; later ones build on it.
- `funnelCorners`, the CPU reference of `GpuNavFunnel.h`, is this funnel too.
- `nemi_game` and `nemi_actor` now link `nemi_fledge`.
- Building the mesh, `locate`, `raycast` and the corridor of an agent stay in C++. The latter two are the references of
  `GpuNavCorridor.h`.

Results (Linux container):

- 45000 random paths and 12000 routes on 300 meshes in each numeric mode: points, rectangles, portals, costs and visits are the
  same as the C++ to the bit. They take 0.86 of the time (rectangles), 0.96 (doors) and 0.87 (routes).
- `tests/fledge/nav_path.cpp`: OK with GCC and Clang (also ASan and UBSan), under Wine and in WebAssembly.
- CTest: 23 of 23, among them `nav_path_migration` (digests from before NAV), `nav_links`, `nav_composite`, `nav_corridor`,
  `library_navmesh`, `building_authored_world`, `terraweave_caverns_multinav_test` and `nav_gpu_gles` with the GPU twin of the
  funnel (Mesa). `nemi_headless` builds.

NOT RUN: the whole suite, the twins in WebGPU and Metal, Studio, and this stage with MSVC, on macOS, iOS and Android.

In CI run 52187082812 (stages 1 to 7) `agent_work_copies` failed with MSVC: two parallel downloads of a package by
`tools/pkg/nemi_pkg.py`, not code of this branch.

Next: the rest of the mesh, spatial indexes, joints, texture bake and collision fits of `libraries/modeling`.
