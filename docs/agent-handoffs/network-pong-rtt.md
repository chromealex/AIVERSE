# Round-trip time in browser matches

Network follow-up to lockstep-module L4-L5, #631, based on
cec3f65ba501b99f70aa7642b6494677e40be8cb. Roadmap network-pong-rtt.

Use echoed pings for clock pacing when the transport reports no round-trip time. Reset measurements on reconnect.
Keep the network protocol and authoritative simulation unchanged.
Record focused regressions and unverified platforms before review.
No tests run at planning time.

## Verification, 2026-12-16

Implementation 8afc3146b6fc91f7fd5f474e21e9d2e423f3fc94.

engine/net/NetClient.h and NetClient.cpp use the existing server echo
only when the connection has no native timing. The estimate feeds both the
lobby and the live and buffered TickBatch and ClockRate paths. Disconnect
drops the outstanding ping and estimate. docs/lockstep.md describes the
two-second sampling window and 1/8 smoothing. No protocol change.

Built aiverse_net_tests with cmake --build "$TEST_BUILD" --parallel 3
--target aiverse_net_tests. The new test in tests/net_tests.cpp failed
11 of 30 checks before the change. All 30 passed after it, at 50, 100 and
200 ms simulated round trips. It checks delayed, mismatched, duplicate
and truncated replies, the early and live clock samples, native priority
and reconnect reset. Three existing cases added 25 passing checks. The
Emscripten 6.0.13 command below also passed.

```sh
em++ -std=c++20 -I. -fsyntax-only engine/net/NetClient.cpp
```

These are virtual transport timings and a Web translation-unit check.
A live two-browser match through a latency proxy remains unverified.

[Exact commands](../evidence/network-regression-631.json) and
[results](../evidence/network-regression-631.log.txt) at this commit.
TEST_BUILD is the deterministic Mac Debug build in the same checkout.
The site check passed 294 entries. Existing module reports describe their
own revisions. Before integration, refresh the outstanding module evidence,
verify CI and run the complete Mac quick gate on the final merged tree.

### Integration with main 25a0faacfc, 2026-12-16

Sync 873f693d1e6b054dae612237d738a0de9922b463 preserves the revised
acceptance rows and regenerates the feed. Site validation passed for 298
entries. The partial audit passed. Strict audit returned 36 diagnostics
including stale Lockstep reports, Studio, platform and publication work.
At 4accedfddc the Android emulator smoke failed on launch. The log shows
a configuration change and APP_CMD_DESTROY before initialization, then
aiverseMain returned 0. No crash trace was present. Check the new CI
run, native acceptance, a live browser match and the Mac gate.
