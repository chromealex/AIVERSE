# Planet structure colliders

Implementation 43f2afb19c.

Base `df79e1958f`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/PlanetSourceIdentity.h` binds a structure
to the full packed entity and requires a live FRACTURE member. The owning
planet comes from `engine/world/MorphPhysisGravity.h`. WorldTransform has
precedence over Transform. The selected frame must be valid, including the
world quaternion when present. A matching consequence hides the source.
Acknowledged collapse also hides a detached member until repair.

`engine/fledge/game/process_structure_sources.fdg` reads these owners.
`engine/fledge/game/process_source_publisher.fdg` now accepts a whole set
of structural and plant sources in a single transaction through publish_set.
The forest entry point adapts its existing plan. Identity and ordering
follow the native kind, source and species fields. Structural changes
require explicit retirement even when plant replacement is enabled.
The descriptor compares filters, restitution, dimensions and mesh contents.
Published mesh arrays are copied. The native aggregate limits of 262144
vertices and 1572864 indices apply across the complete input set.

## Checks and boundaries

The pinned interpreter passed 6/6 in fixed and 6/6 in float for the
source publisher filter in `tests/fledge/modules/process_source_publisher_test.fdg`.
Three new tests cover the lifecycle from checkConsequenceOwner in
`tests/world_processes_planet_host_test.cpp`, a mixed scene, real FRACTURE
pending, acknowledged and repaired states, world transform precedence,
generation reuse, mesh aliasing and filter changes. Existing FRACTURE
chain 1/1 and forest sources 4/4 passed in fixed.

The tests use an ECS descriptor pool to check handle transactions.
No Box3D scene, mesh contacts or compiled host were run. The next step is
to connect a live scene owner when the pinned package is available. The
forest-only physics authority still rejects structural moving bodies,
as required by WorldProcessesPlanetPhysicsHost.h.
