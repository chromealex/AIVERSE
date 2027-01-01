# Publishing standing forest capsules

Implementation 3ffdddb26e.

Base `2ba25e7780`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/PlanetSourcePublisher.h` owns the handles
for a complete set of sources in one scene. Geometry changes need an
extra slot even when the previous collider will be retired. Creation follows
the desired order. Retirement follows source key order. Both a rejected
creation and an exception discard newly created handles.

`engine/fledge/game/process_source_publisher.fdg` consumes a Scene from
`process_forest_sources.plan`. The standing tree path can only supply
static non-sensor capsules. It converts the descriptor to body_rules
fields, checks the position through PHYSIS Q16 rounding and a surface frame,
and compares the published floats. As in the C++ static equality check,
a change in density alone preserves a handle. Collection and publication
share the retirement check in `process_forest_sources.fdg`. The application
supplies a scene identity, capacity, validation, creation and destruction.
These handles never enter ECS save data.

## Results

The pinned interpreter passed 3/3 fixed and 3/3 float for the source
publisher filter in `tests/fledge/modules/process_source_publisher_test.fdg`.
The test uses the real forest scene plan and stores descriptors in a test
ECS pool with generation checks. It exercises shape replacement, capacity,
no-op updates, failure during the second addition, wrong binding or scene,
retirement, stale handles and preservation of unrelated entities. The
first test pass exposed a failure injection still armed for the next case.
Clearing it allowed both the thrown error and zero-handle paths to run.
Existing forest sources tests passed 4/4 fixed including planet-demo.

The test exercises no physics step. The pinned Fledge revision still
lacks the Box3D package, so binding Owner to live scenes and checking
contacts and resets on those scenes remain open. This stage is scoped to
the forest path and leaves generic meshes and structure sources open.
No build or host flag change.
