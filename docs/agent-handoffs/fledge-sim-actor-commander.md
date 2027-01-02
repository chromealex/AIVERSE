# Commander seats on the shared actor server

Implementation 3ac4608f16.

Compared with `engine/net/authority/Commander.cpp`, `Session.cpp`, `Wire.h`, `engine/sim/Simulation.cpp` and `tests/shared_match_test.cpp::commandersOnAServer` at `8833eb9fa1`. Last migration reading 31.3% moved and 57.6% written.

## Integration

`actor_commander.fdg` uses protocol 6 messages 6 through 11. An enabled commander receives the **whole** simulation, including information outside the player's visibility. The server requires the explicit `actor.commanders` rule and deterministic arithmetic. Streamed worlds and projects with region ownership cannot start a feed. The standalone host still refuses shared rules scripts. Ticket admission and the binding to the connection's slot are unchanged.

Use `client(conn,content)` and `poll` until ready. Build the matching game using the received header's seed and rate. `attach` restores the full initial state and binds a lockstep peer. Call `update` with elapsed seconds to follow the frame stream. `detach` releases the command sink. The existing `replay.command_io` owns the compact command layout. The existing match reader, session input and tick own the game. A commander never predicts a submitted order.

`actor_authority` stages releases, then player inputs, then at most 16 orders per commander per tick. The server stamps the connection's slot and a sequence after ordinary inputs, retains up to 64 queued orders and refuses actor controls, live edits and controller changes. A full state is at most 64 MiB with 256 KiB payloads. Frames preserve complete ticks. Once per simulated second the peer confirms its checksum. A mismatch restarts from current state up to five times, and silence beyond 30 seconds releases the seat. No feed is allocated in ordinary arenas.

## Comparison

A temporary native probe on the build volume linked the original authority with the settings of `nemi_shared_match_test` and printed the server checksum at three points in the unmodified scenario. The Fledge test runs the corresponding loopback match with the same movement and firing sequence, a player and a late commander, the latter controlling slot two. Both sides match after joining, walking, fighting, deliberately corrupting a transform, resynchronizing and releasing the player seat. The final timeout frees the remaining seat.

| Native fixed tick | Native and Fledge checksum |
| --- | ---: |
| 92 | 12664928917757154628 |
| 193 | 5659087065142898054 |
| 973 | 2372597018663766937 |

The shared crowd and commander tests use the same arena data in `shared_arena_fixture.fdg`. Other checks cover closed projects, wrong content, packet bounds, invalid orders, malformed headers, missing frames, and the standalone host's queue. Float only checks rejection of commander play and non-gameplay order validation. No real network endpoint, cross-language transport, persistence or failover was exercised.

The aggregate of `actor_commander_test.fdg`, `actor_server_test.fdg` and `shared_crowd_test.fdg` passed 14/14 fixed and 14/14 with `--feature float` using a common filter prefix in temporary copies. The deterministic session test exits immediately in float. The separate refusal test requires the lockstep diagnostic and the absence of a server feed. The standalone host test checks the same absence. The manifest and whitespace checks passed.
