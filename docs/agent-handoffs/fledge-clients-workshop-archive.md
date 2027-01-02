# Historical workshop physics records

Implementation a25dd3bce9.

Base `c6da281444`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 55.6% written.

The six original fixtures under `tests/libraries/fixtures/mechanics520`
come from revision `3c3272df40`. Compared their layout with
`tests/libraries/mechanics520_persistence.inc` and
`engine/fledge/game/persistent_ecs.fdg`. The test helper
`tests/fledge/modules/workshop_chunks.fdg` verifies format 10 or 15,
the seed, tick rate, selected tick, the 32 ordered v1 records and the
eight bytes left for the final checksum. It reads the fixtures directly.

Use `read(tick)` and `select(rows, ids)` to compare a simulated registry
with its subset. `roundtrip(parts, tick)` loads the selected bytes into
the production registry and compares its output byte by byte. `world()`
creates the live entity handles needed for an isolated registry. `placed()`
and `bindings(m)` provide the six placement handles and authored map data.

Pinned `fledge test --interpret --filter "workshop physics reads"` on
`tests/fledge/modules/workshop_archive_test.fdg` passed once in fixed
mode and once with `--feature float` (1 passed, 150 filtered each).
In each mode ticks 8, 13 and 31 supplied Polaris grip and magnet,
Resonance drive and resonator, Umbra hold and projection. All 36 records
round-tripped. The test also checks the active grip, the 160 Hz drive
with level 7/16, the shadow hold, and the later pole reversal.

The scope is the selected ECS records. The full save checksum, remaining
commands and continuation through tick 160 require the combined module.
Run the normal workshop archive and project suites after the build pause.

The separate `workshop_rules_test.fdg` imports the same helper and calls
`read`, `select` and `roundtrip`. Its first check found an unrelated
`config` name clash in `workshop_module.fdg`. After the integration
owner renamed that argument to `cfg`, the pinned `fledge check` passed.
