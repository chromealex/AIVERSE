# Strategy session probe and actor authority

Implementation 9201aa1f1e.

Compared `examples/native/strategy/SessionProbe.cpp::authority`, `engine/net/authority/Session.cpp`, `Wire.h`, `engine/actor/ActorMotor.cpp` and the disabled standing and race view archives at `5b9f2d1b00`. Last reported migration 31.3% moved and 57.5% written.

- `game/actor_authority.fdg` attaches a verified slot to a connection. A protocol 6 hello must match the content id. An input carries no player field. The server checks its sequence window, queue bound and view tick, applies at most one per seat through the authoritative match command queue and releases held controls through that queue on disconnect. The first accepted snapshot restores the client's sequence floor.
- `game/actor_wire.fdg` reuses the actor person, round and gear archives and the existing snapshot delta history. It filters characters by distance and clears private inputs, inventory, ammunition, hits, money and actions on a copy before serialization. A headless client consumes the resulting confirmed character records.
- `tests/fledge/modules/strategy_session_test.fdg` creates the original two-player arena through `headless_actor.arena` with `Role.Authority`. Admission goes through `net_admission`. The two 200 ms disconnect intervals advance the real simulation, including a save and reload into a fresh server with equal checksum. The three 5 ms polling windows use the original 20 ms input cadence, acknowledgement thresholds and final revocation at 9001 ms. The rejection test exercises duplicate attachment, a mismatched hello, sequence gaps, stale and future input and private fields with nonempty inventory.

## Results

The unmodified C++ SessionProbe passed loopback with jitter. For this check compile the original source with the flags of `nemi_shared_match_test` plus `-Ilibraries/include` and replace its test object in the same link command, using an isolated output directory under `$BUILD_VOLUME`. The initial headless link omitted `nemi_authority`. The shared-match target includes it.

In an isolated stage under `$BUILD_VOLUME`, `fledge test --filter "strategy session" strategy_session_test.fdg` and the same run with `--feature float` passed 3/3 each. Initial checks caught a reserved field name and a missing staged admission module. The loopback test uses delay 10, jitter 3 and seed 42. The UDP test uses the real Fledge UDP protocol over `net_sim` with seed 19 and 10% loss at one endpoint, counting actual drops. No live socket, token file or remote service was used. Binary cross-language packet exchange remains untested.

## Remaining scope

This slice covers the character-only arena used by the probe. Unsupported world views are refused at attachment or closed at broadcast. Before general server selection, extend the record set for shots, loot, vehicles, standing, race, locomotion and shared grids. Prediction, streaming, persistent recovery, failover, commander traffic, classic full-snapshot reception and the remote profile client need separate checks. The C++ session and probe remain in use.
