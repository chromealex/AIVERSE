# AETHER stratification with PHYSIS

Implementation df0684c2de.

Work started at baabf298d3. Migration before landing stood at 31.3% switched and 55.7% written.

## Scope

Compared libraries/include/nemilib/world/AetherPhysisStratification.h and WorldProcessesNativeModule.h with engine/world/ProcessReactions.h and tests/world_processes_gamecore_native_test.cpp (checkAetherStratification).

In engine/fledge/game, process_aether.bind now provides the same three persistent pools and map links to both installers. The ordinary installer still skips empty maps. process_stratification.install registers the pools even on an empty map, with one aether.transport system gated by GameState. It samples each active endpoint once using process_frame and process_gravity. Only an Atmosphere on that entity contributes temperature. Missing transforms, positions beyond the coordinate limit, invalid settings and cross-body connections refuse the operation before any mass or tick commits. The solver remains aether.leans with process_aether.advance_with_lean.

## Checks

The pinned compiler passed fledge check on game/process_stratification.fdg. Filtered interpreter runs passed in both fixed and float modes. Temporary package links were removed.

- tests/fledge/modules/process_stratification_test.fdg, filter "AETHER stratification", 5/5 in each mode. Native assertions reproduced include 825 smoke and 1175 toxin at the lower end, 1200 oxygen at the upper end with both endpoints at 100 degrees, zero gravity, one-way ducts, repeated ticks, missing transforms and radial gravity on six planet faces. A duct across bodies leaves both ticks at 6. Additional checks cover clamping, unrelated air, closed ducts and installation.
- tests/fledge/modules/process_aether_test.fdg, filter "process aether", 4/4 in each mode, including persistence and stale entity generations.

No fresh native build or combined map replay was run. Next verify the process_module flag selection and compare a full planetary run against the native host.
