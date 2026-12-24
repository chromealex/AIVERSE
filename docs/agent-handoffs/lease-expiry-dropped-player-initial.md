# The battle server no longer crashes when a lease expires while a player is disconnected

Branch `fix/lease-expiry-dropped-player`, base `main` at d041688cf1. Test commit 343381c549, fix commit d0e7781b6d.

## Problem

A client that loses its connection during a match stays in the room with an empty `conn`, so that the player can come back. `Server::expireHostedLease` called `c->conn->close()` for every client of the room without a check. When the lease expired while a player was away, this was a virtual call through a null pointer in the battle server process. UBSan reported it in the worker process of `online_backend`.

`online_backend` can pass in spite of the crash: when the worker process is gone, `worker_agent.py` answers `status` with `running=0`, which is what the test expects.

## Change

`expireHostedLease` skips clients without a connection. New test `hosted_lease_expires_while_a_player_is_disconnected` in `tests/net_mobile/battle_tests.cpp`: one of two players drops, the lease expires, the other player is disconnected, no final report is left.

## Evidence

Linux x64 clang. Test commit alone, ASan + UBSan: `aiverse_battle_tests` stops with the null call in `expireHostedLease`. With the fix: `aiverse_battle_tests` and `online_backend` pass under ASan + UBSan and under ThreadSanitizer. Without the fix `online_backend` failed in 3 of 4 ASan + UBSan runs.

## Not run

The full test suite with this change, other platforms, the Mac quick gate.

## Next step

Review; squash into main.
