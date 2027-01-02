# World Processes EVOLVE in a standalone match

Implementation 22bc45ebb8.

Branch `codex/nemi-dec29-port`, implementation base `701f41ca07`.
Engine progress at handoff is 31.3% switched and 55.7% written.

## Native comparison

`engine/fledge/game/process_evolve.fdg` follows WorldProcessesSuite.h.
After `process_map.prepare`, call `install(r,items,map_,placed)` when
EVOLVE is enabled, even if the item list is empty. The four v1 pool
archives follow EvolveArea.h, EvolvePhysisBridge.h and EvolveEcs.h.
Area records occupy 33 bytes, climate links 81, regions 37 and
pressures 73 before pool framing.

WorldProcessesMapHydration.h reads original map positions. Bind regions
before pressures, then resolve X/Z from two or three coordinates using
the placement list. Round Q16 to centimetres with ties away from zero.
Check both local offsets and final bounds with `region_places.sound`.
Legacy areas omit both offsets. `extents` derives the live rectangles
in packed entity order. Surface maps require a separate native owner.

`evolve.physis_climate` stages all writes to the pressure on each link
entity. Host-authored links read the PHYSIS atmosphere and surface
from the same weather entity. A disabled link only disables its pressure.
`climate_links.press` preserves recovery. A broken source discards the
whole batch. The next system, `evolve.succession`, still runs. It publishes
the temporary column from `evolve.advance` only after a successful pass.
There is no implicit weather coupling or extra map field.

## Verification

The initial check caught an ambiguous conversion of the never-sampled
tick. The region now uses the same unsigned sentinel literal as SOCIETY.
The direct check passed. The filtered interpreter run of
`tests/fledge/modules/process_evolve_test.fdg` passed 3/3 in fixed
and 3/3 with `--feature float`. Coverage includes the negative rectangle
from tests/world_processes_linked_test.cpp, legacy and offset areas,
forward pressure binding, rollback, save and restore, catch-up refusal,
empty opt-in, schema bytes, weather sampling and atomic failure for
missing pressures or weather. Climate staging was checked against
EvolvePhysisBridge.h and tests/fledge/crowd_sites.cpp by source review.

Next integrate the suite dispatcher and compare native and standalone
save streams on a flat map. Native builds, CTest and the complete module
gate were not run in this stage. The integrator owns landing and the SHA.
