# Planet forest physics admission and motion checkpoints

Implementation bb2f7c9e52.

Base `865a0a4798`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/WorldProcessesPlanetPhysicsHost.h` collects
active bodies in lexical order. The authority owns plant consequences only.
It admits all full-body terrains before stepping any scene, then publishes
the changed ECS resource only after every capture succeeds.

`engine/fledge/game/process_planet_physics.fdg` takes the IDs of bodies with
standing sources, adds the dynamic plant records, checks their ticks and
rates, then uses `planet_tiles.whole` with the full-body limits from
`PlanetTerrainResidency.h`. Each batch corresponds to one active scene.
The commit resolves motion by the durable keys from
`engine/world/PlanetConsequenceOwner.h` and uses the existing sorted
`process_consequences` resource, frame lookup, validity checks and archive.
The commit checks every key exactly once on a private copy and replaces
only the resource after all batches succeed.

## Evidence and remaining work

`tests/fledge/modules/process_planet_physics_test.fdg` extends the
checkConsequenceOwner archive and repeated-tick checks in
`tests/world_processes_planet_host_test.cpp` to two planets, including an
invalid second batch. The pinned interpreter passed 2/2 fixed and 2/2
float for the planet checkpoints filter and 4/4 existing process
consequences tests in fixed. The tests supply checkpoint values directly.
No native or compiled scene was run.

The pinned Fledge tree at `daf7494932` has no `packages/box3d` entry
(checked with git ls-tree) and the engine lock has no Box3D dependency.
See [package handoff](fledge-box3d-package.md). The host option still
rejects an unlinked authority. The remaining work includes collecting
static capsules, publishing live terrain and validating handles, sampling
PHYSIS, stepping real Box3D scenes, clearing scene caches on restore and
linking the single-authority host. This stage does not mark the host ready.
