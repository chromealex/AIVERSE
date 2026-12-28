# Fledge, core: following a way on a navigation mesh

Deleted from `engine/nav`: `PathCorridor.h`, `Steering.h`, `GpuNavCorridor.h`, their test and the kernels `rays`, `cut_corners` and `steer`
(`corridor.fdg`). `NavMesh.h` lost the functions that only they used (`raycast`, `moveAlongSurface`, `surfaceY`, `rectBounds`,
`corridorPoints`, `reversePortal`), Fledge the exports `nemi_fdg_nav_pull*`.

Nothing in this repository used them outside of tests. The Fledge packages `navigation/corridor` and `navigation/crowd` do the same for code in Fledge;
they have no GPU kernels.

Later on the same day, Linux x64, tree with packs and baked light: `ctest -R '^(fledge_|nav_|spatium_)' -E gpu` 127 of 127 that were built pass;
`nemi_library_policy_mechanics_tests` passes, `nemi_game_orca_gpu_vulkan` (lavapipe) passes, `nemi_nav_gpu_vulkan` and
`nemi_spatium_gpu_vulkan` pass. NOT RUN: `nemi_nav_gpu_gles`, WebAssembly, Metal, MSVC, macOS, iOS, Android, the whole CTest.
