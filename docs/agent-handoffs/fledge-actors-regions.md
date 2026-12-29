# fledge-actors — stages 7 to 9: who owns what in the regions of the world

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`. Times: docs/fledge/actors.md.

- `region_book.fdg`: rows of all that has an id that lasts, changes by revision, transactions, taking out what is long gone, reading of saves.
  `RegionEntityLedger` keeps its functions; `liveIds()` and `records()` are lists in order now, not a set and a map.
- `region_owners.fdg`: the look over all owners at the end of a tick. `ActorRegionOwnership.cpp` gathers the facts from the World and gives new things
  their ids; `engine/mechanics/world/RegionOwners.h` says what goes in and out.
- `region_rest.fdg` (stage 9): regions that sleep and wake, the lists behind `PersistentEntityReferences`, who belongs to a car. C++ still looks whether a
  thing may rest and moves the components.
- Region files of `engine/mechanics/world` belong to this thread since 2026-12-29 (coordinator).

Checked on Linux, gcc, Release, on the tree of d52455340: both tests give the digests of the C++; `region_entity_ledger_test`, `region_cold_store_test`,
`region_ecs_bridge_test`, `vehicle_region_group_test` and the five region tests of actors pass.

NOT RUN: a full build and the tests of the merged tree (main port thread), `region_gamecore_integration_test`, Metal, WebAssembly, MSVC, macOS,
iOS, Android, Studio, `check_feature.py`.

Next: rules of a match (`ActorModule.cpp`). What is left of the region files holds components and waits for the World itself: `RegionColdStore.h`,
`RegionLifecycleRuntime.h`, `RegionDirtyQueue.h`, `RegionMoveRequests.h`, `ActorRegionAdmission.cpp`.
