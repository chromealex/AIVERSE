# Reconnecting a replica to a persistent authority

Base `affb4675cf`. Implementation `016e8da3e5`. Progress before integration was 31.3% switched and 58.0% written.

`engine/fledge/game/actor_authority.fdg` follows `engine/net/authority/Session.cpp` for enableFailover, poll and submit. The host chooses each new admitted connection. After a lost connection or a 500–60000 ms silence window, keep the last slot, tick and acknowledged input. Discard the speculative queue and delta receiver. Wait 250 ms between attempts, including failed dials. After a successful dial a standby may acknowledge more inputs than the last confirmed sequence, but may never regress it, change slot or repeat a tick. The usual acknowledgement ceiling applies again after the first new snapshot.

`actor_wire.fdg` validates the nonzero 16-byte world identity and serializes the protocol 6 WorldHello. `actor_prediction.fdg` returns the predicted character to the last confirmed pose using the correct visible row. No state was added to the simulation or save format.

A temporary C++ probe linked the original Session.cpp against the ARM64 reference on the build volume. It used the shared arena fixture, a world ID of 32 ones, tick 3 and acknowledgement 1, plus the 500 ms silence scenario from `tests/actor/transport.cpp`. The two 41-byte greetings in `tests/fledge/modules/actor_failover_test.fdg` matched exactly. The initial greeting carries zero floors. Retry one failed, retry two restored tick 3 and acknowledgement 1. Accepting tick 4 and acknowledgement 3 yielded next sequence 4 on both sides.

The pinned interpreter passed 2/2 new tests in both numeric modes. A first test closure didn't parse and was replaced by a named dial helper. Fixed-mode prediction and classic snapshot regressions passed 3/3 each. JSON and whitespace checks passed. Only in-process links were exercised. Server-side persistent admission and publication are the next step. Session remains outside Ready.
