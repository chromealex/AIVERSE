# Fledge, core: kernels tested in Fledge; circles and corridors on the GPU again

The GPU versions of ways between circles and of walks on a mesh went when their C++ was deleted. They are back, without C++ hosts.

- `engine/compute/shaders/circles.fdg` and `corridor.fdg`. Their comments say what each buffer holds; `spatial::GpuKernelSet` runs them.
- `tests/fledge/kernels/circles.fdg` and `corridor.fdg` call the kernels on the CPU and compare them with the package `navigation`:
  60 scenes of circles; 1200 rays, paths with cut corners and 96 people over 8 steps. All are equal.
- `tools/fledge/kernel_tests.py` runs these tests and writes the recorded runs. `nemi_compute_gpu_{metal,vulkan,gles}` repeat them on the
  GPU and compare the buffers. How to add one: [Fledge in the engine](../fledge-in-engine.md#compute-shaders).
- The tests need the compiler and the package of fledge PR 78 (ab4be56e). They are not in CTest, because CTest has no Fledge compiler;
  what they record is, through the GPU tests.

Checks on Linux x64: `kernel_tests.py --check` passes, 10 and 12 tests. `nemi_compute_gpu_vulkan` on lavapipe and `nemi_compute_gpu_gles` on
llvmpipe (`EGL_PLATFORM=surfaceless`) pass: 22 recorded runs, 26 buffers, and all older twins. With one wrong digest the test fails, as it
should. Not run: Metal, a real GPU, WebGPU.

Next: the GPU version of the mesh from triangles (`nav_layers.fdg`), the path scheduler, ways on a sphere outside the map grid.

## The mesh from triangles (later the same day)

- `engine/compute/shaders/nav_layers.fdg` is back. `tests/fledge/kernels/nav_layers.fdg` compares it with `navigation/ground` in 40 random worlds:
  solids, floors, steps and what is left after the edges are cut away are the same, word for word. Then a box comes into each world and
  only the columns near it are computed again. Regions are compared with a search from floor to floor. Outlines, which the package does
  not have, are checked: they are closed, go around as much ground as the region has, and what is left out of them is near enough.
- That check found an old error: `simplify` stopped too early when the first piece of an outline was split, so half of the outline was cut
  across. Fixed.
- Waiting for the next pull request in fledge (after 78): `navigation/queue` in place of `PathScheduler.h`; `navigation/sphere` with a cube,
  with the kernels `line_cube` and `walk_cube`; `geometry/hull` and `geometry/parts` in place of `ConvexHull3.h` and `ConvexDecomposition.h`.

`nemi_compute_gpu_vulkan` (lavapipe) and `nemi_compute_gpu_gles` (llvmpipe) with the mesh: pass, 236 more recorded runs, same buffers.

## Navigation without C++ wrappers

- Every kernel of navigation is compared in Fledge with the packages: `grids.fdg` (fields, clusters, cheapest, free turns, jump points, from
  both ends, pulls, planners that are kept), `cells.fdg` (searches over the map and over spheres, coarser spheres), `crowds.fdg` (flocks,
  places, meetings, funnels), `graph_ways.fdg`, `spaces.fdg` (also a small dense volume), `sphere_walks.fdg` (also routes).
- Deleted: `GpuCellSearch.h`, `GpuGraphSearch.h`, `GpuGridNavigation.h`, `GpuGridPathQueries.h`, `GpuNavFunnel.h`, `GpuNavGroups.h`,
  `GpuVolumeNavigation.h`, `GpuSphereNavigation.h`, `GridPathfinding.h` of `engine/nav`, `GridWays`, `SphereWays` and the tables of `MapWays`
  in `engine/fledge`, ten GPU fixtures and the parts of the C++ tests that only called the package. `VolumeNavigation.h` stays for the bots library.
- `volume_paths` numbers cells as the package does (z first), so equal ways are chosen alike; its kernel `line` is gone (`sparse_paths` has it).
- Found by these tests: `~x` of a u32 on the CPU was negative in Fledge. Fixed in the second pull request to chromealex/fledge.
- Results (Linux container): grids 25, cells 27, crowds 22, graph_ways 12, spaces 30, sphere_walks 23 passed; `nav_search`, `nav_links`,
  `nav_groups`, `nav_composite` passed, compiled by hand with the library of this commit. NOT RUN: the records on a GPU, the whole build, Metal,
  MSVC, macOS, iOS, Android, WebAssembly.
- Next: merge after pull request 78 and the second one of chromealex/fledge.
