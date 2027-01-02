# Live writes in shared and derived matches

Implementation 4e28b2c707.

Reviewed `engine/sim/Simulation.cpp` (`runSystem`, command phase), `engine/core/ECS.h`, `engine/game/GameCore.cpp`, `engine/actor/ActorModule.cpp`, `tests/game/ecs_derived.cpp` and `tests/shared_match_test.cpp` against base `f4f9415371`. Last migration reading 31.3% moved and 57.6% written.

## Scope

`game/system_access.fdg` compares the actual contents of registered columns and resources on entry and exit. It retains reusable word buffers and skips columns covered by the declaration. As in C++, a mutable resource can be covered by either a declared read or a write. A component read alone does not grant writes. Findings use the executed system name and tick, distinguish resource from component, coalesce aliases per invocation and stop at 4096. Systems lacking declarations are skipped.

`game/match_run.fdg` brackets the command batch and individual systems before the deferred world flush. The default has no audit object, allocations or column traversals for diagnostics. Audit state belongs to the host and stays out of saves, rollback and checksums. `game/actor_run.fdg` now declares the host input columns separately. Grid setup merges the existing host command declaration into its own as GameCore does. The previous implementation lost the host's CharacterControl write permission.

`game/match_audit.fdg` installs the grid probes using the existing crossing writers, observes water drifters and separates neutral resources from player components. It samples script and native state through their owners. `game/actor_audit.fdg` adds the host's dense character columns, shots, items, cars and round state. The probes retrieve current rows on every sample so restore and world replacement can change backing storage.

## Checks and boundaries

`tests/fledge/modules/match_audit_test.fdg` deliberately mutates an owner twice through a direct row and appends to GridHits with insufficient permissions. It verifies tick, source, resource read compatibility, independent neutral permissions, command attribution, undeclared system exemption, deduplication and the cap. The existing derived tests enable the check in both peers across restore and rollback. Shared tests enable it in the same scenarios as native, covering triggerlab movement, nearest hits, guard attacks and respawn, ballistic and programmed shots, grenades, blades and building collisions.

Unlike the native mutable-access hook, boundary comparison detects net changes. A write of the same value or a change reverted inside one invocation is invisible. This stage covers the registered match state, without general read discovery, structural tracing or automatic instrumentation of arbitrary project-owned types. Keep the native audit for those checks. Additional owners can register probes with `system_access.observe`.

## Verification

The pinned compiler ran the [shared matrix](fledge-sim-shared-triggerlab.md), `headless_derived_test.fdg` and `match_audit_test.fdg` together in an isolated build directory. All 51 tests passed in fixed and all 51 in float, including 42 shared, six derived and three audit tests. A common filter excluded imported engine tests. The final rerun included both explicit checks of declared actor permissions and live checks. Manifest membership, line endings, private path scan and `git diff --check` passed. No C++ or generated source changed. Follow up with the CTest runner on the integrated tree.
