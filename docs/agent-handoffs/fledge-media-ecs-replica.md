# ECS replication leases

Base 55507d4489 synchronized as c1ce35c783. Registration 4174052d3d.
Implementation 45e87d7f8a. Integrated progress was 31.4% switched and
59.7% written before adding this Ready entry.

## Scope

The remaining engine/net replica headers are used by the Place server and
client. EcsReplica.h manages session ownership. Its equivalent in
engine/fledge/ecs_replica.fdg binds live ecs_world generations to
replica_authority object incarnations. It exposes the server tick, lookup,
attach, bind, unbind, prune, interest, assignment, lease checks and publication.
Only stale bindings are sorted by packed key before destruction to preserve
reliable revoke order and free-id reuse. The client cache checks exact
frame sizes, unsigned ids and leases and keeps tombstones until cleared.
state returns a detached copy of the owner's payload.

Marked only EcsReplica.h Ready. apps/place still uses the original header.
Recreate bindings after restoring the authoritative world and clear the
cache on disconnect. Future work includes EcsFields, EcsEntities and
EcsRpc. No CMake, headless, transport, generated or shared server edits.

## Checks

Ran the original tests/replica/replica_ecs_tests.cpp through a small
registry main, 47 checks passed. The existing headless link omitted
the replica server symbols. The probe therefore compiled ReplicaSchema,
ReplicaServer and ReplicaClient alongside the test with the existing
perf-arm-reference Release flags and libraries. It required no engine build.

tests/fledge/compare/old_sums/ecs_replica.cpp sends private data over two
loopback peers on a virtual clock. The six reliable packets matched
tests/fledge/modules/ecs_replica_test.fdg byte for byte, including object
1, leases 2, 3 and 4 and their ordered revokes. Covered stale grants,
4096 and 4097 bytes, empty grants, malformed frames, repeated revokes,
slot reconnect, generation and incarnation reuse and prune order. The
first reconnect test accidentally assigned a viewer on admission via
the guest helper. Matching LoopWorld::add with a fresh connection and no
viewer fixed that fixture without weakening the assertion.

Pinned 7e23e18aa9, combined imports ecs_replica_test, replica_guest_test
and replica_authority_test. JIT passed 24/24 deterministic and 24/24
float including the 900-tick server digest. Interpreter passed 6/6
with --filter "ECS replica".

## Timing

For the isolated Fledge probe stage both the ECS test and replica_guest_test
with package sources. Use the first test body as main and print elapsed
after the timed loop. Build only this small program with --release.
100000 alternating good and stale tokens yielded 50000 accepts. Native
C++ Release took 1916, 1924 and 1872 microseconds. Fledge Release took
839, 830 and 835 microseconds, JIT took 1866 microseconds once.
These results cover the ownership check for one live binding. End-to-end
Place performance was not measured.
