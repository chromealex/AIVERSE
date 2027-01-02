# Last standing and race views in actor snapshots

Implementation 5258ba91c5.

Compared `engine/net/authority/Session.cpp`, `engine/actor/ActorLastStanding.cpp`, `engine/mechanics/laststanding/Persistence.h` and `engine/mechanics/VehiclePersistence.h` at `8909504bb1`. Last reported migration 31.3% moved and 57.5% written.

`game/actor_wire.fdg` now calls the existing `actor_standing.view` and `actor_vehicles.race_view` for the receiving slot. Record 0 in protocol 6 still puts the standing view between the round number and gear, and the race view after gear. Disabled modes each occupy one zero byte. The decoded fields are `Snapshot.standing` (optional) and `Snapshot.race` with its enabled flag. Changes in these fields travel via the existing delta history.

The receiver checks the original maximum dive phase 3, eight crates, six feed entries and 32 ordered racers before accepting a view. The test also covers signed feed values and winners, a full crate list and maximum racing order.

## Native comparison

A temporary probe on the build volume linked the original authority with the flags and dependencies of `nemi_shared_match_test`. It read the rules and map lines after `M 81 4 20 0` and `M 91 14 20 0` in `tests/fledge/modules/actor_matches.txt`, started a native Server with that seed and stepped without client input. The first candidate fixture with seed 80 uses the old zone alone and leaves LastStandingView disabled. Seed 81 exercises flight, supply drops and the standing view.

At ticks 0, 15 and 55 for slots 1 and 2, the probe populated a Snapshot with the current tick, slot, winner, round state, round number, lastStandingView, own gear if present and raceView. Ack was zero. It recorded the byte size and FNV-1a 64 of `snapshotRecords(snapshot).at(0)`. The fixed test in `tests/fledge/modules/actor_wire_views_test.fdg` pins all twelve returned digests and sizes. The standing record is 202 bytes, or 226 with the falling crate at tick 15. The four-racer record is 144 bytes.

The fixed run passed all 4 tests with `fledge test --filter "actor seat views" actor_wire_views_test.fdg`. The stage requires the existing actor_matches.txt beside the test. The standard module runner already stages this file.

Shared grid and locomotion records, classic full snapshots, prediction, persistent recovery, failover and commander channels remain separate. The wire change does not switch the standalone server.

The same view tests passed 4/4 with `--feature float` using structural and per-seat comparisons. Fixed regressions passed 4/4 in actor_wire_objects_test and 3/3 in strategy_session_test.
