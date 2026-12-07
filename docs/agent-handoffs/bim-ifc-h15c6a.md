# BIM H15c.4g–H15c.6a handoff

Base evidence 45a32a0135cebf7cde88670b16472f8fbae7aa09; implementation through 2f7cac53efc574cbee5810c8f8136104b1af8a99. Hospital SDK main remains 98af8325222f72b517fe9f7659bd07e4854a3769. No merge to engine main.

## Implemented code (not accepted)
- BuildingLiftAuthoredPose/Collision: exact platform footprint, landing pair/aperture, conservative straight AABB passage and external solid-box support, generation-checked relative swept collision, compound groups, sparse atomic box updates. These are synthetic-layout-only helpers, not complete IFC validation.
- BuildingCirculationRuntime/Host/Scene: continuous closing reversal, phase substeps, preview before collision commit, opt-in rider publication and owner-provided physics staging/refresh, occupied restore with zero-delta collider inventory validation.
- BuildingLiftEcsBridge/EcsScene: native boarding, destination, exit and owner-provided bounds/policies; compound collider lookup and refresh; content-bound checkpoint with exact resource JSON, scene ID, ECS positions and applied revisions; bounded little-endian Archive envelope; occupied restore uses preexisting bodies and freshly allocated collider leases. No new ECS or controller registry.
- SpatialWorld.h: box classification and optional caller-owned rigid group metadata; SpatialWorld does not persist that metadata.
- BuildingWorldRuntime: authored collision readback branch in verifiedLiftBounds and publishPhysical. No authored definition, namespace allocation, attachCirculation path, graph/navigation/renderer lifecycle or registered world persistence yet. Do not claim runtime integration complete.
- CI workflow paths now include BuildingLiftEcsBridge and BuildingWorldRuntime. Path trigger alone does not ensure a target compiles the latter.

## Tests and verification
Previous verified evidence: CI 47806365828 at 2f0af92f, 15/15 distinct CTests and 19/19 Python tests (prior stage only). New authored ECS test contains callback admission, reversal, phase budget, binary malformed input and deterministic 137ms mid-trip restore with recreated compound leases (f830203f). CI 47812995143 was queued on inspection. No local builds, new successful CI, performance measurements, actual IFC/Hospital, Mac/Metal/Studio or catalog generation claimed.

## Risks and next steps
1. Inspect latest CI job logs, fix compile/test failures, add targeted geometry and physical transaction rejection tests. Avoid claiming all the previous stages are complete before verification.
2. Add explicit authored definition to existing BuildingWorldRuntime with immutable resource identity, deterministic namespace allocation, static collision de-duplication, native authoritative policy, verified shape readback and content-bound checkpoint resource registration. Do not use the generated lift command or presentation path without an authored contract. Preserve unload/recovery ownership and graph ACKs; reject unsupported lockstep/network modes explicitly.
3. Integrate actual SDK runtime, renderer and fixture, verify on actual IFC and Mac; update catalog/feature status with evidence. Triangle floor support, rotating passage, external body history, and actual PHYSIS mirror remain limitations. The existing native callbacks are trusted owner contracts; they are not client admission or physical lift safety certification.

## H15c.6b–6d

Implementation through 44f9fee33427cc142e34cf5559ddac5324b2ea99: deterministic authored collider ID planning within existing namespace lease; transitional generated shell registration (cd41f68b); native headless imported static box shell registration with no procedural generator, canonical box sorting and duplicate rejection, resource/scene content hash, and reuse of the existing load/advance/unload/reconcile lifecycle. No occupied WorldRuntime checkpoint registration or actual SDK integration. Caller supplies trusted conservative lift envelope, static boxes in world coordinates excluding lift-owned geometry, authoritative obstruction callback and graph consumers. Imported triangle/static mesh registration, exhaustive overlap/envelope verification, network, GPU and native regional navigation are not enabled. Latest native CI at cd41f68b (47814140796) pending on inspection; no new verified PASS. Need compile and actual runtime integration fixture, including load, trip, graph ACK, save/reconcile and unload, before claiming support. Hospital SDK unchanged.
