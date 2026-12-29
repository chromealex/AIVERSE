# Planet forest ecology

Implementation d7e5c966f0.

Base `9020d3fdb0` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.8% written.

Compared `engine/world/TerraWeaveForestEcology.h`, `engine/world/fledge/Forest.cpp`,
`libraries/include/nemilib/world/EvolvePlanetForestEcology.h` and
`WorldProcessesPlanetForestPipeline.h` with `engine/fledge/game/process_ecology.fdg`.

* Install after placement. The ECS resource ID is `terraweave.forest_ecology`
  with schema 1. Its payload starts with a 41-byte header including count.
  Version 1 uses 54 bytes per plant, version 2 extends that with 21 bytes
  of lineage. The first call establishes the time origin.
* Call `advance` with the current surface, ecology, land, root delivery,
  optional deadwood, forest policy, tick, climate sampler and harvest lookup.
  Supply `process_climate.sample` for the projected sites. Use the returned
  state, land, delivery and wood together in the staged pipeline. A failed
  step returns none without publishing a partial update.
* The pipeline defaults are 256 evaluations and eight births per slice.
  `forest.step` still owns growth and inheritance. `planet_sites` owns
  chord shading and seed direction, while `process_water.shore` filters
  submerged sites. Grass death releases the binding and population slot.
  Other deaths seed the deadwood ledger once.

Pinned `fledge check` passed. `fledge test --interpret --filter "process ecology"`
on `tests/fledge/modules/process_ecology_test.fdg` passed 4/4 in fixed
and 4/4 with `--feature float`. The two-body and grass setups follow
`checkPlanetForestEcology` in `tests/world_processes_gamecore_native_test.cpp`.
The tests also cover archive offsets, damaged records, replay of the same
input, shade, staged log creation and authority revision overflow. A syntax
error in the first draft and two integer widths were fixed before testing.

Next integrate the ordered pipeline and compare the scheduled native
fixture including later decay and natural falls. No builds, full suite
or native executions were run during this stage.
