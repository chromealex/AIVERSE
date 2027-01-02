# Actor authority snapshots and traffic accounting

Base ab51321c5f. Implementation 35d936eca0. Compiler 7e23e18aa9. Shared progress was 31.4% switched and 58.4% written. Media registration and Ready review belong to the integrator.

## Scope

Compared engine/net/authority/Session.cpp snapshotRecords (106–117), recordsSnapshot (118–148) and Server::broadcast (422–463), plus Session.h SnapshotStats. engine/fledge/game/actor_wire.fdg now converts an already selected Snapshot into ordered delta records with snapshot_records. World views and received snapshots share field writers, object ordering, private locomotion and grid codecs. The snapshot path preserves the prior recipient selection. It does not filter distance or hide characters again. Like the native map, the last object with a given masked key wins. The reader retains stricter record key checks.

engine/fledge/game/actor_authority.fdg exposes server.stats with unsigned packets, bytes, full_bytes and full_packets. _send_snapshot counts a nonempty delta with its nine-byte header before any channel limit or coalescing. A duplicate tick contributes nothing. full_size uses the record bytes plus five bytes per key, including any grid records, exactly as the native transport estimate. This calculation needs no second serialization. Channel limits and persistence publication gates remain in place.

## Comparison

tests/fledge/modules/actor_snapshot_records_test.fdg uses the native actor_matches.txt movement fixture and the existing deterministic C++ hashes for the 256-byte local movement and 63-byte projectile grid records. It checks all identifiers, offsets and bytes against the original live view, sparse poses, a reversed 512-object grid, masked key collisions, damaged objects, repeated publication and a rejected oversized envelope. The loopback test measures actual packet sizes and the reference full payloads over 24 ticks. Its compression thresholds come from tests/actor/tests.cpp stress. Other cases follow traversalSnapshots and tests/shared_match_test.cpp overTheNetwork.

The pinned JIT ran the new four tests and all 17 actor_wire cases in classic, grid, modes, objects and views. All 21 passed in each of deterministic and float modes. No external traffic or generated code. Comparison used native source and previously captured reference data. No C++ builds or full 100-client stress run in this stage. Rerun the integrated native actor and shared-match tests before retiring native callers such as apps/actor/client.cpp.
