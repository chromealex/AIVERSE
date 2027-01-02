# Planetary IMPRINT

Implementation df8d4379fa.

Base ca1eb1fd53. Migration before landing stood at 31.3% switched and 55.8% written.

## Scope

Compared libraries/include/nemilib/world/ImprintSurfaceTrails.h and WorldProcessesNativeModule.h with checkPlanetImprint in tests/world_processes_gamecore_native_test.cpp.

engine/fledge/game/process_imprint_surface.fdg installs imprint.surface_trails before imprint.diffusion and registers imprint.surface_history v1. Its 41-byte value stores the source index and generation, three Real coordinates, body, processed tick and initialized flag. process_imprint.fdg shares map hydration, four original schemas and diffusion between the two producers. The planar installer retains the same CROWD sampling and XZ motion order.

Each planetary tick resolves the active Surface from GameState. Transform, Unit flags and Transit determine which trackers can reach represented ground. process_frame supplies canonical cell IDs and same-body ground distance. trails.follow resolves overlapping cells and validates the whole batch. trails.leave deposits at the accepted destination only. No spatial cache or parallel movement authority is persisted.

## Checks

fledge check passed on game/process_imprint_surface.fdg. Interpreter tests passed in both fixed and float modes, with temporary package links removed.

- tests/fledge/modules/process_imprint_surface_test.fdg, filter "planet IMPRINT", 4/4 in each mode. The native seam fixture leaves 50 footprint and 10 scent in the lower packed destination, reproduces that result after a paged rollback, skips cross-body motion, resets in transit, falls back to the enabled duplicate and loses history on uncovered ground. Additional cases cover authored priority, spacing, changed sources, stale generations, off-map flags, same-tick replay, invalid saves, v1 restoration, empty maps and system order.
- tests/fledge/modules/process_imprint_test.fdg, filter "IMPRINT", 5/5 in each mode, including planar CROWD, replay and save/load.

The initial test used the component archive at the registry boundary. The test now uses game/archive for registry round trips and archive for individual rows. No new C++ build or full project replay was run. Next verify native module selection on a planetary map with live movement.
