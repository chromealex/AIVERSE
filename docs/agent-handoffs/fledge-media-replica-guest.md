# Standalone replica client

Implementation `6c61b0f685` on `6f44f4c845`. Last reported progress was 31.4% switched and 58.5% written.

## Native comparison

`engine/net/replica/ReplicaClient.cpp` → `engine/fledge/replica_guest.fdg`. The client sends one hello on connection, polls at most 4096 messages, copies events before invoking game callbacks, closes on rejection, sends redundant input frames, and exposes the latest acknowledgement. It provides the native object queries, incarnation, owner, render sample, clocks, loss, RTT fallback and counters. The caller uses close on shutdown. The Fledge API returns sequence numbers and ticks as long with the original 32-bit range.

`engine/fledge/replica_viewer.fdg` now exposes new_viewer. The existing native open callback still uses the same constructor. The standalone client queries typed rows directly with the native two-entry hint and the existing binary search. This avoids a second cache of reliable fields. Returned bytes are copied so a later reliable update can safely replace the viewer buffer. The viewer still owns snapshots, clocks, interpolation and input history.

## Evidence

- `tests/fledge/modules/replica_authority_test.fdg` now uses the production Fledge client throughout. The original `tests/fledge/replica.cpp` hash `078357aa0ae87917` and convergence checks pass over 900 ticks with two loopback connections, one lossy in both directions.
- `tests/fledge/modules/replica_guest_test.fdg` adapts `tests/replica/replica_tests.cpp` and the 60 Hz frame order from `tests/replica/ReplicaTest.h`. Checks include 5 and 400 ms peers delaying ID reuse, a signed reliable field on the reused ID, five ordered name changes, payload and rate limits, two-input cap and acknowledgement, rejection, bounded extrapolation after a stall, delayed connection and a 4097-message queue.
- Initial check caught u32 return types reserved for storage. Corrected to long. Pinned JIT on the build volume passed `fledge test replica_guest_test.fdg` 10/10 and `fledge test replica_authority_test.fdg` 9/9, with identical counts under `--feature float`. Five imported tests are shared by both runs.

No external network, generated libraries or fresh native builds were used. Compare the native suite again after the next shared regeneration. Existing C++ callers and the separate predictor in Replica.h remain outside this stage.
