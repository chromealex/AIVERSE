# Fledge, core: units that keep clear of each other, flocks, formations

`engine/fledge/crowd_rules.fdg` has ORCA, flocking and formations for both numbers of the simulation; `engine/fledge/Crowd.h` is the C++ side.

- Deleted from `engine/nav`: `Orca.h`, `Flocking.h`, `Formations.h`. Callers moved: `engine/game/Avoidance.cpp`, `MechGroups.cpp`, the bots library
  (`VolumeNav.h`), `apps/twinbench`, the GPU hosts and tests.
- The package `navigation/crowd` has the same rules for f64. It is not used here, because the simulation may take the result of the GPU kernel
  `orca.fdg` instead of the CPU, and that kernel calculates in 1/65536: both must be the same to the bit.
- `flock` gives a whole flock at once; the callback for walls is gone, give one push for each goal.
- The kernel still writes at which line it failed; `keepClear` does not say it, so the GPU test compares velocities and counts only.

Checks on Linux x64: old C++ against Fledge, 3.1 million random cases of ORCA (0 to 16 others, 59 % without an allowed velocity), flocks with equal
places and ids, all formations up to 59 members, both numeric modes: all the same. Time of one unit with 8 others at -O3: 0.66 us, before 0.75.

Later on the same day, Linux x64, tree with packs and baked light: `ctest -R '^(fledge_|nav_|spatium_)' -E gpu` 127 of 127 that were built pass;
`nemi_library_policy_mechanics_tests` passes, `nemi_game_orca_gpu_vulkan` (lavapipe) passes, `nemi_nav_gpu_vulkan` and
`nemi_spatium_gpu_vulkan` pass. NOT RUN: `nemi_nav_gpu_gles`, WebAssembly, Metal, MSVC, macOS, iOS, Android, the whole CTest.
