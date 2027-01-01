# A durable tick on an authority server

Reviewed on `d45be665da` after the [replica changes](fledge-media-authority-failover.md). Implementation `0430886ec6`. The last reading before integration was 31.3% switched and 58.0% written.

## Scope

Compared `engine/net/authority/Session.cpp`, `engine/world/ActorPersistentSession.h` and the persistent authority scenarios from `tests/actor/tests.cpp`. All files below are in `engine/fledge/game`.

- `actor_persistence.fdg` uses the portable content identity, existing actor keeper and world session. Recovery can run on a worker, with progress and cancellation. `actor_keeper.fdg` now exposes a busy directory separately from a failed load while keeping the original boolean entry.
- `actor_authority.fdg` starts or resumes an owned region world before admitting peers. While a tick is being written it pumps connections without consuming gameplay messages. A later call polls that same tick. The last finalized tick moves only after commit. Manual broadcasts cannot expose uncommitted state. The automatic snapshot cadence uses committed ticks. Failed commitment closes peers. WorldHello checks the UUID, tick, input floor and content before making the seat ready.
- `actor_server.fdg` uses that finalized tick for its limit and closes the journal with the server. Existing arena callers keep their direct step. No changes were made to CMake or the server argument parser.

## Evidence

`tests/fledge/modules/actor_persistence_test.fdg` passed 2/2 on the pinned compiler in both numeric modes with real synchronous and asynchronous writes on the build volume. The existing `actor_server_test.fdg` passed 4/4 per mode. Checks include duplicate ownership, wrong seed, cancellation, recovery progress, an outstanding write, all three invalid greeting fields, publication on tick 6 and disconnect on a command that the journal cannot accept. No physical disk fault was injected.

An ARM64 C++ probe linked the original Session and Commander with the existing headless reference libraries. Two players, seed 1, 60 Hz and region ownership produced content ID 11243441892557205492. It checkpointed at tick 3 and applied forward input with sequence 1 on that tick. Fixed-mode Fledge matched every checksum.

| Tick | Checksum |
| --- | ---: |
| 1 | 15188003057436284275 |
| 2 | 3705399054596751544 |
| 3 | 7267182239834196860 |
| 4 | 3600426283117701436 |
| 5 | 6006660316061133972 |

The first full-checksum assertion after reopening failed. Native C++ itself changes from 6006660316061133972 to 13839891477142224148. A second native probe compared all sections and confirmed only `ecs.persistent.aiverse.world.region_stable_identity` changed due to the local entity mapping. As in the original test, the regression now checks portable gameplay and RNG before and after reload. The 274-byte seat snapshot had FNV-1a 64 of 11320421160607707872 and the RNG state was 6087631261375482639 on both sides. The Fledge test also checks its own full checksum across reload.

A separate temporary fixed-mode test opened the actual C++ checkpoint and two journal frames in Fledge, verified tick 5, stepped to tick 6 and wrote a checkpoint. The same C++ probe resumed that Fledge checkpoint at 6 with checksum 9248944457133977874. The manifest parses and whitespace checks passed.

Session remains outside Ready. Persistent streamed levels still require the asset identity and content integrity gate. Next, bind operator CLI options for the portable path and exercise process handoff. No new sockets, application build or full integration run in this stage.
