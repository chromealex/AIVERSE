# FRACTURE planetary foundations

Implementation 1febe766b5.

Base 834a7d166b. Migration before landing stood at 31.3% switched and 55.8% written.

## Scope

Compared libraries/include/nemilib/world/FracturePlanetFoundation.h and checkPlanetFoundationLoss in tests/world_processes_gamecore_native_test.cpp.

engine/fledge/game/process_foundation.fdg accepts the fracture.Structure from process_fracture.bind. The host supplies Foundation records with an ECS member, body ID, recorded contact positions, minimum contact count and maximum gap. The foundation constructor defaults to one contact and a gap of 1/8 world unit. No new schema or independent tick system is needed.

reconcile checks shared topology with clones.one_sphere_tables, validates each contact with process_frame, and computes previous and candidate radial gaps using the previous altitude. planet_steps.footing handles penetration and redundant support. Invalid batches return none before changes to the structure. Once validation succeeds, fracture.advance propagates lost anchors and updates the existing collapse outbox. Its only refusal checks are the graph bounds checked before editing roots. On refusal those roots regain their anchors. The result gives sorted lost anchors, newly detached members and unique packed IDs for planets.reconcile_planet_ground_units. Broken and detached members retain pose even when absent from the terrain command. MORPH loads remain separate.

## Checks

fledge check passed. The four tests in tests/fledge/modules/process_foundation_test.fdg passed with filter "planet FRACTURE" separately in fixed and float. Temporary package links were removed.

The native fixture lowers all corner aliases of face 0 cell (7,7) by 16 height steps. It loses one anchor, detaches two members, leaves other supports intact on both bodies and emits two events at tick 7. A replay adds no event, paged rollback restores both pools and one redundant contact keeps the root supported. Additional cases cover raised terrain, missing or mismatched bodies, stale handles, invalid support batches, a different topology with the same dimensions, sorted output and members without collapse notes.

No new native build, collapse projection or whole bank pipeline run was performed. Next integrate reconcile into the terrain transaction and pass preserve_pose to GameCore before publishing the candidate.
