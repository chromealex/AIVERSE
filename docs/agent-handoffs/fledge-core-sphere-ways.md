# Fledge, core: ways over a sphere

The searches over the cells of a planet come from the package `navigation` of Fledge (`navigation/sphere`, `navigation/sphere_route`).
`engine/fledge/sphere_ways.fdg` passes costs, links and ways as rows of numbers, `engine/fledge/SphereWays.h` is the C++ side.

- Deleted from `engine/nav`: `SphereNavigation.h`, `SphereNavigationLod.h`, `SphereRoute.h`, `GpuSphereNavigationLod.h`, `GpuSphereRoute.h`. Nothing
  outside of tests and GPU twins used them; the four SDK and package repositories do not name them either.
- Gone without a replacement: the same searches on a cube-sphere (the package has only geodesic cells; planets of the game map are searched by
  `game::MapGrid`, which stays) with their kernels `line_cube` and `walk_cube`, HPA* over clusters (use `coarseFirst`), fields inside a corridor.
  Following a route is in the package (`sphere_route.follow`) and has no C++ function.
- `fledge::sphereSteps`, `sphereBounds` and `sphereLevels` are for the kernels. They use names of the package that start with `_`: look at them when
  the package changes.
- Each call prepares the sphere again: ask for many ways in one call.

Checks on Linux x64: old C++ against Fledge on random spheres of frequency 2 to 45 with links, 5.3 million values (ways, costs, cells looked at,
fields, next cells, walks, straightened ways, bounds, tables of steps): all the same. Costs and cells of coarser spheres: the same. Round routes, 318:
two differ in the cells they touch, lengths by at most 0.0014 of the radius (the old code calculated with 1/65536, the package with doubles).

Later on the same day, Linux x64, tree with packs and baked light: `ctest -R '^(fledge_|nav_|spatium_)' -E gpu` 127 of 127 that were built pass;
`nemi_library_policy_mechanics_tests` passes, `nemi_game_orca_gpu_vulkan` (lavapipe) passes, `nemi_nav_gpu_vulkan` and
`nemi_spatium_gpu_vulkan` pass. NOT RUN: `nemi_nav_gpu_gles`, WebAssembly, Metal, MSVC, macOS, iOS, Android, the whole CTest.
