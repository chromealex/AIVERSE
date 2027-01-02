# Planetary EVOLVE regions in standalone Fledge

Implementation 1484bfb060.

Branch `codex/nemi-dec29-port`, starting revision `d298a10f31`.
Engine progress at handoff is 31.3% switched and 55.8% written.

## Native comparison

`engine/fledge/game/process_evolve.fdg` follows
WorldProcessesNativeModule.h::hydrateGameCoreSurfaceArea and
EvolveSurfaceRegions.h. The existing installer selects exactly one v1
area schema. An active Surface selects `evolve.surface_area`. Its
61-byte record holds the authored Transform position, signed body index
and the existing 33-byte local area. Offsets stay local in centimetres.
The placement uses `game/process_frame.frame` to validate the body.
Flat maps retain the earlier map-position binding and `evolve.area`.
The ecological state, pressure and climate systems remain shared.

`surface_index` snapshots enabled bounds in packed entity order per
body. Rebuild it after rollback and edits to area membership or bounds.
`query` returns the matching live, valid, enabled region IDs. Region
state is read from the ECS at query time. The chart uses
`region_places.offset`, `inside` and `ground_way`, including the
antipodal cut. Forest ecology projection is a separate consumer.

## Checks

The direct check passed. The filtered interpreter tests in
`tests/fledge/modules/process_evolve_surface_test.fdg` passed 2/2
in fixed and 2/2 with `--feature float`. The plane regression
`process_evolve_test.fdg` passed 3/3 in both modes. The seam test
uses the two radius-64 bodies and face-0 edge cell (7,3) from
checkPlanetEvolveRegions in tests/world_processes_gamecore_native_test.cpp.
The placement test adapts checkPlanetEvolveHydration to that smaller
two-body grid and verifies map placement, schema exclusivity, an invalid
body in a record, a changed local offset, save checksum and rollback.
The initial extra rollback assertion failed in both modes because a
direct test edit bypassed the match write barrier. Calling
`run.before_write` before the out-of-tick edit restored the snapshot.

Native comparison was by source review. No C++ build or full CTest
run in this stage. The integrator owns dispatcher enablement, landing
and final SHA. Next compare a planetary save across both executables.
