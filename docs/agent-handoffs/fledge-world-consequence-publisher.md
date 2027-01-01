# Planet consequence publication and PHYSIS loads

Implementation f922a91f2e.

Base `5239469c2b`. Shared progress 31.3% switched and 57.5% written.

## Native comparison

`libraries/include/nemilib/world/PlanetConsequencePublisher.h` owns the
scene projection of durable moving bodies. The forest physics host publishes
these before the standing sources. Creation and capture translate by the
planet anchor. PHYSIS subtracts the scene's own gravity before application.

`engine/fledge/game/process_consequence_publisher.fdg` reads the installed
forest runtime and a scene from process_forest_sources. publish_forest uses
one scene owner for both sets of descriptors. It preserves handles by key,
drops new additions on failure to restore sleep and releases obsolete
handles after success. The static publisher runs only after moving bodies
publish successfully. The host must clear all scene caches after failed
publication and on restore. Captures round through Q16, normalize the
quaternion and feed the existing process_planet_physics checkpoint format.

The force path uses the live PHYSIS gravity and storm-aware wind fields,
winds.load and body_rules.weather, following `engine/physics/PhysisBox3D.h`.
The engine does not integrate a second simulation.

## Evidence and limits

The default planet-demo rules do not request forest physics. The test
uses that project's real map and rules with a short-lived tree on local_slot.
The pinned interpreter passed 2/2 fixed and 2/2 float for the consequence
publisher filter in `tests/fledge/modules/process_consequence_publisher_test.fdg`.
The first float check compared 15.095 against 15.094999 because the fixture
still had default gravity. Matching the zero baseline in PlanetDemoModule.h
gave the exact expected scene gravity correction of 20 N in both modes.
At 32 m the authored fields exerted -21 N and -4.5 N along X on 2 kg.
The test also checked drag, rejected a failed sleep restoration, switched a
standing tree to a dynamic capsule, captured and committed one checkpoint,
rejected a zero quaternion and released the descriptors.

The descriptor pool is test ECS storage. No scene was stepped. Pinned
Fledge `daf7494932` still has no Box3D package, so the project installer
keeps rejecting the unlinked authority. The remaining live path needs the
actual scene owner, terrain handles, restore hooks and authoritative steps.
No native build was run.
