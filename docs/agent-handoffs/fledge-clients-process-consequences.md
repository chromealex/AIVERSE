# Planet consequence intents

Implementation f4225c7090.

Base `072060e7b2` on `codex/nemi-dec29-port`. The last integration
measurement with `python3 tools/fledge/progress.py` was 31.3% switched
and 55.9% written.

Compared `engine/world/PlanetConsequenceOwner.h` and
`engine/core/FixedQuaternion.h` with `engine/fledge/game/process_consequences.fdg`.
The v1 resource preserves the native key order, shape, dimensions,
material, vectors, quaternion, wake bit and motion tick. Records are
strictly ordered with a 4096 limit. With body ID terra a single record
occupies 192 bytes, plus a four-byte count and one presence byte.

`EvolvePlanetNaturalFalls.h` uses the stored receipt, even if a caller
presents different geometry for the same key. `deliver` calls
`process_roots.commit` and publishes the body list only upon success.
`planet_sites.trunk` supplies the basis for the capsule. `resolve`
and `derive` follow `PlanetArborCollision.h` for shrinking wood.
The caller in the forest falls stage owns the eligibility and retirement
checks from `PlanetForestPendingDelivery.h`.

Pinned `fledge check` passed. `fledge test --interpret --filter "process consequences"`
with `tests/fledge/modules/process_consequences_test.fdg` passed 4/4
in fixed mode and 4/4 with `--feature float`. The scenarios follow
`checkPlanetArborCollision` and `checkPlanetNaturalFalls` in
`tests/world_processes_gamecore_native_test.cpp`. They cover all four
basis conversion branches, replay of invalid and duplicate requests,
native archive offsets, byte-for-byte restoration, and ARBOR dimensions
at full and quarter mass.

Next exercise delivery and retirement at the scheduled forest barrier.
The native physics publisher and motion checkpoints are separate work.
No full builds, native runs or complete module suite in this stage.
