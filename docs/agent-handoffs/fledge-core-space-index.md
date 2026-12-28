# Fledge, core: trees of boxes and points

`engine/fledge/space_rows.fdg` gives trees of the package `spatial` as rows for kernels and has the contacts of boxes that move in a straight line, with
exact times. C++ side: `engine/fledge/SpaceIndex.h`.

- Deleted from `engine/spatial`: `KdTree.h`, `RTree.h`, `GpuRTree.h`, `SpatialTree.h`, `GpuLooseOctree.h`, `SweptBroadphase.h`. Only tests and GPU
  kernels used them. Code in Fledge takes `spatial/kd`, `spatial/rtree`, `spatial/moving` or `spatial/bvh`.
- The loose octree and the R-tree had one kernel; it is `GpuBoxTree.h` now. `GpuKdTreeKnn.h` and `GpuSweptContacts.h` stay.
- The library orders the fields of a struct by size: C++ structs that take a result must do so too.

Checks on Linux x64: old C++ against Fledge, 145150 nearest points and 23927 contacts and questions to the tree: all the same. A kd-tree of points that
are not whole numbers can have another shape than before (the axis is chosen in f64); the answers do not depend on it.

Later on the same day, Linux x64, tree with packs and baked light: `ctest -R '^(fledge_|nav_|spatium_)' -E gpu` 127 of 127 that were built pass;
`nemi_library_policy_mechanics_tests` passes, `nemi_game_orca_gpu_vulkan` (lavapipe) passes, `nemi_nav_gpu_vulkan` and
`nemi_spatium_gpu_vulkan` pass. NOT RUN: `nemi_nav_gpu_gles`, WebAssembly, Metal, MSVC, macOS, iOS, Android, the whole CTest.
