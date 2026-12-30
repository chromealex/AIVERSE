# Protocol 6 classic actor snapshots

Implementation 8231ed37cb.

Compared with `engine/net/authority/Session.cpp`, `Wire.h` and `tests/actor/tests.cpp` at `9d688ab34a`. Last reported migration 31.3% moved and 57.5% written.

## Integration

`actor_wire.encode_snapshot` and `decode_snapshot` follow the classic full snapshot layout. Classic packets carry ordered vectors preserving repeated projectile ids and character slots in increasing order. The sparse traversal extension consists of pairs of bytes. Grid objects and private locomotion state travel only in delta records. The common actor readers validate object counts, coordinates, weapons, loot, vehicles, character fields, race and last standing, and the recipient of each pose.

`actor_authority` dispatches both message kinds through one tick, slot and acknowledgement check. The classic decoder keeps the local character slice for prediction. A full packet is never inserted into delta history. The authority continues to emit deltas as in the original server. This stage leaves the native networking consumers, persistence, commander and failover paths in place.

## Comparison

A temporary probe on the build volume linked the original authority with the settings of `nemi_shared_match_test`. Seed 1, two seats, deathmatch at 60 ticks and 20 snapshots per second. Player one received the tick 6 snapshot over loopback. The second fixture appends projectiles with ids 99, 5 and 5, loot 4 and vehicle 6, plus a grapple pose for slot two. The last fixture keeps the object vectors, clears traversal and repeats the first character with slots 1 through 200.

| Native fixed packet | Bytes | FNV-1a 64 |
| --- | ---: | ---: |
| Ordinary | 646 | 12923381227803788543 |
| Objects and pose | 1102 | 11305479785365693308 |
| 200 characters | 55352 | 2956932259134523022 |

`actor_wire_classic_test.fdg` checks the native lengths and fixed hashes, re-encodes each decoded packet, rejects every truncation of the plain packet and checks malformed poses, counts and object fields. A loopback replica exercises rejection of regressing or excessive acknowledgements and a changed slot, then replays a pending movement on a new full packet and accepts the subsequent acknowledgement.

Initial checks caught an unsupported optional fallback and byte vector comparison. The implementation now checks the optional explicitly and the test compares each byte. A concurrent change to the twin hook was incomplete during the first check. The check succeeded after its owner completed the hook state.

`fledge test --filter "classic actor snapshots" actor_wire_classic_test.fdg` passed 3/3 fixed, including all three native lengths and hashes. A temporary suite imported the classic, grid, views, modes, objects and ordinary prediction modules with a common test-name prefix. It passed 20/20 fixed and 20/20 with `--feature float`. Float uses byte round trips and structural checks. Manifest and whitespace checks passed.
