# Private locomotion and visible traversal

Implementation acb1f3036b.

Compared `engine/net/authority/Session.cpp`, `engine/actor/ActorMotor.cpp` and `engine/actor/ActorModule.cpp` at `bd2d0c4e1e`. Last reported migration 31.3% moved and 57.5% written.

`game/actor_wire.fdg` admits arenas with locomotion. The owner receives the complete `actor_modes.Ways` under key `5 << 28`. The reader uses the existing `actor_modes.bytes` and `actor_save.sound_ways` validators, then requires exact consumption. The actor motor continues to own simulation and contact state.

Only visible, living remote characters outside a vehicle and with a matching life can send a pose. Key `(6 << 28) | slot` contains one byte, 1 for wall running or 2 for grappling. No other character's buttons, contact points or complete body enter these records. The receiver checks the sparse pose against the slot in the packed visible character list and rejects an unknown, own or dead slot or another pose. Disabled locomotion has no extra record.

## Native comparison

A temporary probe on the build volume linked the original authority with the flags and dependencies of `nemi_shared_match_test`. The initial standing and race fixtures stayed at the default body through the first 15 ticks. To exercise changes, `tests/fledge/modules/actor_wire_modes_test.fdg` uses the `M 78 1 20 0` entry in `actor_matches.txt` whose rules contain locomotion. A native Server with seed 78 received player one's forward 500, right 120, Jump on tick 5 only, sequence tick + 1 and view tick equal to the current tick. The probe used `actor::io` on each player's locomotion component, then `snapshotRecords` as in broadcast.

| Tick | Seat | Size | FNV-1a 64 of the value |
| --- | --- | --- | --- |
| 0 | 1 and 2 | 256 | 10230350207601840893 |
| 15 | 1 | 256 | 2415278026079132882 |
| 15 | 2 | 256 | 129616180773461079 |

The fixed test checks all four records. Additional tests vary the life, vehicle, health and interest radius on a sparse visible set, then damage the owner body and forge remote poses. The fixed run passed 3/3 with `fledge test --filter "actor movement records" actor_wire_modes_test.fdg`.

Shared grid records, classic full snapshots, client prediction, persistence, failover and commander channels remain separate. This stage leaves the C++ consumers in place.

The same movement tests passed 3/3 with `--feature float` using structural comparisons. The fixed strategy session regression passed 3/3, including jitter and UDP over the simulated network.
