# Planet demo headless when native physics is available

Implementation 69ddc79252 on codex/nemi-planet-headless-physics from 3bb66d97e1. The last integration reading was 31.3% switched and 58.3% written. This stage changes target selection only.

## Host contract

All three SimConfig constructions in apps/headless/main.cpp retain the false default for singleAuthorityPhysics from engine/sim/Simulation.h, including replay. An offline client in apps/client/GameClientMatch.cpp opts in separately. The optional target in examples/native/world_processes/planet-demo/native/CMakeLists.txt gives PlanetDemoModule.h a physics installer, but libraries/include/nemilib/world/WorldProcessesNativeModule.h checks both that installer and the host flag before calling it. With an ordinary headless host the flag always denies a request, regardless of linkage.

apps/headless/fledge/Default.cmake now accepts the same exact content and native directory pair for AUTO whether or not NEMI::physics exists. Program.cmake selects project_native.fdg, which passes no physics installer to game/process_demo and game/process_module. A host built separately with project_physics.fdg retains its authority checks. No change to clients, Studio, physics modules, native registration, explicit OFF, protected content, hot reload or other projects. This avoids the native dependency chain for this executable. It removes no shared source and makes no claim that the full engine build no longer needs those libraries.

## Verification

With pinned 7e23e18aa9, configured tests/tools/fledge_headless_targets for the exact demo with NEMI_ENABLE_PHYSICS=ON and an imported NEMI::physics target. The generated make recipe selected project_native.fdg. The link command contained program.c.o and no main.cpp, nemi_game, native installer, network, physics or Box3D libraries. The fixture has no native physics library to build, so CMake reported the now unused NEMI_ENABLE_PHYSICS variable there. The full tests/tools/fledge_headless_auto.cmake matrix passed with the same compiler, including implicit and explicit project directories in both modes, the imported target with physics off and on, protected content, hot reload, explicit OFF and mismatched project pairs.

Reused the four existing project runners on the designated build volume. They were built with optional native physics off. The new tests/tools/fledge_headless_planet.py forest_admission check passed against both C++ and Fledge for both numeric modes. A valid forest with physics false ran. A true request and a non-Boolean request both returned code 2 with matching stderr and empty stdout. The Fledge demo checks also passed for gravity, process effects, recording, replay, COW and resume.

tests/tools/fledge_headless_processes.py passed with the existing paired executables. All 120-tick logs, save bytes, bot state, restore modes and cross-loads in both directions matched.

| Case | Fixed | Float |
| --- | --- | --- |
| Demo | 57583523a734be82 | a9657310208d75d1 |
| Banks | 519e73aa751e8c3b | f17ee2557741e80c |
| Forest | 661e828c95e3ce2e | ba5283b2f2ed9c3c |
| Grass | 346b89cb0f9eb0f8 | afd88a6c14bde6a0 |

The physics-enabled comparison here covers source admission and CMake selection. No full application rebuild or physics-enabled native CLI run. During integration run the planet acceptance test on the next full physics-enabled build and keep the separately authorized host test in tests/fledge/compare/by_script/rigid/planet_forest_test.fdg.

## Physics-enabled CLI follow-up, 2026-12-30

Verification on codex/nemi-planet-headless-physics at 212490f4aa. The earlier forecast about admission now has a real native host test. No production source changes. The engine reading was 31.3% switched and 58.3% written.

Used separate CMake Release arm64 directories on the designated build volume. Set NEMI_ENABLE_PHYSICS=ON, NEMI_BUILD_HEADLESS=ON, NEMI_CONTENT_DIR to examples/native/world_processes/planet-demo and NEMI_NATIVE_DIR to that project's native directory. Repeated in deterministic and float modes. Existing build directories remained untouched.

- C++ reference 257968fad3 with NEMI_FLEDGE_HEADLESS=OFF. Reused copies of 15 unchanged static libraries per mode from the same reference after comparing target flags and architecture. Built box3d/fast, nemi_physics/fast, nemi_voxelgame_registration/fast, nemi_native_world_processes/fast and nemi_headless/fast in the new directories. Confirmed NEMI_PLANET_FOREST_PHYSICS_HOST=1 in the project flags, both physics archives on the link line and installPlanetForestPhysicsAuthority in each executable's symbol table. The linker warned about reducing common data alignment to the platform limit. An early float invocation while linking returned -9. Repeating after link completion passed.
- Fledge 7e23e18aa9 with 14 locked packages and NEMI_FLEDGE_HEADLESS=AUTO. Built only nemi_headless. Both compile recipes used the default project_native.fdg. Both link lines used program.c.o and neither contained the C++ physics archives.

Ran tests/tools/fledge_headless_planet.py including replay, COW and resume, and invoked its forest_admission check on the native reference. Both programs in both modes accepted false, refused true without authority and rejected the integer 1 as a non-Boolean with the same code and diagnostics. The same 120-tick matrix above passed with tests/tools/fledge_headless_processes.py for native physics off versus on and then native versus Fledge with physics on. All eight final checksums, intermediate checkpoints, AVS5 data, bot state, restore modes and cross-loads matched. This verifies the ordinary headless host. The separately authorized client remains outside this comparison.

### Release timings

Prepared each case with tests/tools/fledge_headless_processes.py project(). Used tools/fledge/headless_speed.py with seed 1, one worker, 120 seconds and six alternating pairs after warmup. Each pair used the same map, compared result and full checkpoint log, and timed the uninstrumented loop separately from the step samples. Values are native to Fledge medians over 2400 ticks.

| Mode | Project | Loop ms | Mean step µs | p95 µs | Checksum |
| --- | --- | ---: | ---: | ---: | --- |
| deterministic | demo | 33.00 → 25.00 | 11.79 → 8.24 | 14.00 → 11.00 | 89d8f705059f9cc4 |
| deterministic | banks | 164.50 → 126.50 | 61.40 → 46.37 | 112.50 → 104.50 | 9eb3afbb0a4d2256 |
| deterministic | forest | 104.00 → 34.00 | 40.92 → 11.63 | 63.50 → 17.00 | 39c26a8aa14ed4e3 |
| deterministic | grass | 99.00 → 30.50 | 39.74 → 10.14 | 61.00 → 15.00 | 19c56df0613c6599 |
| float | demo | 31.00 → 24.00 | 10.92 → 7.53 | 14.00 → 10.00 | 24d5f8fd1aba4654 |
| float | banks | 175.00 → 142.00 | 66.59 → 52.72 | 113.00 → 118.50 | 1455b9cc21be6ef2 |
| float | forest | 100.00 → 31.00 | 39.48 → 10.40 | 62.00 → 16.00 | cfd425d64e1b4aa8 |
| float | grass | 96.50 → 28.00 | 37.49 → 9.11 | 58.50 → 14.00 | b73f20929758ab6e |

All eight cases passed the loop and mean step checks. Speedups ranged from 1.23× to 3.45× for the loop and 1.26× to 4.12× for the mean step. The float banks p95 rose by 5.5 µs (4.9%). Repeat that tail measurement when profiling banks. The other seven p95 values improved.
