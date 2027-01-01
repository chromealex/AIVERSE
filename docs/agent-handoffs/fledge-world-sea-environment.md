# Conserved planetary seas and map environment

Implementation 9651f89c1e.

Starting revision `7d9a014b68`. Latest progress before landing from
`python3 tools/fledge/progress.py` was 31.3% switched and 57.2% written.

## Native comparison

`engine/game/PlanetSeaVolume.h` now has one initialization path in
`game/planet_sea_volume.fdg`. The previous map helper could overwrite
an existing target or access a missing component. The port checks the
living entity, opt-in and WaterSphereComponent before computing a target.
It uses the same floor ceiling, nearest centimetre, direction determinant
weights, split integer products, body bounds and highest affordable
centimetre search. The existing reconcile function stages all changes
before touching any level. Both paths reject negative corner offsets.
`game/saved_parts.fdg` retains the v1 pair of unsigned 64-bit volumes.
`game/planet_setup.fdg` now delegates both setup and restored shoreline
projection to the same `game/planet_sea_grid.fdg` used for terrain edits.

`engine/game/Environment.h` defines Water, Road and Other as 0, 1 and 3.
The rules reader emitted 3 and the runtime decoded it as water, so custom
zones lost their slowdown at the start of rain. `game/environment.fdg`
now reads and writes 3. Checked defaults in rules_data and environment,
zone containment, ten samples per segment, weather and wind settings,
trample references, event ids and side fog. `game/weather_setup.fdg`
resolves active data and `game/match_run.fdg` installs the fog pass for
disabled memory or a positive start duration. The existing runtime owns
speed, wind, hash and archive, including the slot-ordered fog cells.

## Verification

`tests/fledge/modules/sea_environment_test.fdg` passed 4/4 with the pinned
`fledge test --interpret --filter "sea environment"` in fixed and 4/4
with `--feature float`. The two-body case uses the geometry and assertions
of `tests/world_processes_gamecore_native_test.cpp::checkPlanetSeaVolume`
for blocked cells, ship placement, raised and lowered terrain and exact
volume accounting. It adds a failed second body, duplicate registrations,
mismatched topologies, archive rejection and refusal of wave-bearing seas.
Environment tests cover optional state, custom zone speed, spline defaults,
rollback and save reload. The two headers are Ready for standalone callers.

The C++ comparison used source inspection. The stage left C++ and
generated files untouched and used only the interpreter. Next run the native fixture
and integrated save suite before retiring the old callers.
