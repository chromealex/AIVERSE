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
