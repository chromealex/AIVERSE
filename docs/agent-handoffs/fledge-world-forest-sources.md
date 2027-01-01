# Standing forest capsules in planet scene plans

Implementation acd67492d9.

Base `fe86ed9673`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/PlanetForestStaticSources.h` collects rooted
plants with a collision recipe. A pending fall still has its standing shape.
`PlanetSourceIdentity.h` suppresses a source on the matching body when either
a durable moving consequence or an acknowledged delivery exists.

`engine/fledge/game/process_forest_sources.fdg` checks the same identities,
deadwood ledger and cell, accepts a harvest lookup and reuses the ARBOR
capsule calculation. A spent log has no collider. The orientation follows
`engine/core/FixedQuaternion.h` with south as forward and the surface normal
as up. The center is body-local. The descriptors keep the simulation number
type until a physics publisher needs them.

The scenes entry point reads the live forest runtime. It submits standing
body IDs to process_planet_physics.plan and keeps scenes containing only
moving bodies. No descriptor survives a rollback outside authoritative data.

## Checks

The pinned interpreter passed 4/4 fixed and 4/4 float for the forest sources
filter in `tests/fledge/modules/process_forest_sources_test.fdg`. The cases
adapt checkSpentForestPublisher from `tests/world_processes_planet_host_test.cpp`
and check mass, growth, explicit dimensions, harvest, stale bindings,
duplicate IDs and retirement. A fourth case runs the real planet-demo map
with a short-lived tree on local_slot. It observes one standing source,
one replacement after five more ticks and the standing source again after
rollback. Existing planet checkpoints passed 2/2 fixed.

The pinned revision still lacks Box3D. Live publication, handle retirement,
terrain contact checks and stepping the real scenes remain open. No native
rebuild was run and the unlinked host still rejects the physics option.
