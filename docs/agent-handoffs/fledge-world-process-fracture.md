# World Processes map support graph

Implementation 6cbc04574c.

Started at 4ec90e33c0 and checked with process_map from 718b20e8fe. Current migration figures are 31.3% switched and 55.7% written.

## Scope

engine/fledge/game/process_fracture.fdg connects the map plan to the existing fracture.Structure on the match world. install ignores maps without FractureMember and FractureBond. A host that needs the typed graph for an active group can call bind instead. The installer expects process_map.prepare to have normalized fields and resolved generation-stamped links.

Compared the map lifecycle against WorldProcessesAuthoring.h, WorldProcessesLinkedAuthoring.h and WorldProcessesMapHydration.h in libraries/include/nemilib/world. Enabled bonds require two distinct live member endpoints. Disabled bonds can omit links. Input order within each pool is preserved. The adapter rejects conflicting registrations and validates the whole group before inserting any components. It currently expects referenced members to be in this map group. A separately installed host graph would need to be supplied by its typed owner.

engine/world/FractureEcs.h and engine/world/fledge/Fracture.cpp register fracture.support and use supports.loose and supports.loosen. The Fledge adapter calls fracture.advance and fracture.parts for the same tick, support cache and v1 fracture.member, fracture.bond and fracture.collapse records. Only a host that requests delivery explicitly adds collapse records. No PHYSIS stress, physics bodies, debris publication, acknowledgment or repair are triggered by map setup.

## Checks

tests/fledge/modules/process_fracture_test.fdg passed 6/6 in each numeric mode via fledge test --filter "FRACTURE" at the package root. The temporary test link was removed. fledge check passed for the implementation.

The tests follow tests/ecs_fracture_structure_test.cpp and tests/world_processes_linked_test.cpp. A severed support disconnects two members, events use ordered identities and deterministic keys, and a repaired member rejects old acknowledgments. The fixture compares checksums after archive load and after replaying from a shared snapshot, breaks an anchor and reuses an entity index with a new generation. Checks also cover empty installation, invalid links, duplicate owners, malformed saved bonds and notes, raw v1 widths and endpoint byte order. The original planet-demo map resolves one enabled bond between the station and receiver, with no collapse records or unrelated registrations.

No new C++ build or full simulation comparison ran for this stage. Next compare the combined world_processes module and system order on a native project once the other suite owners are connected.
