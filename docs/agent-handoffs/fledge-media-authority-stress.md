# Session integration and 100-client traffic

Implementation c826e42445 on b4cdae4f8d. Base ab51321c5f. Compiler
7e23e18aa9. Progress 31.4% switched, 58.5% written. Remaining code
to write fell from 408373 to 407664 lines. Native callers still link
Session.h and Session.cpp. No C++ deletion in this stage.

## Authority

The [snapshot codec](fledge-media-actor-snapshot-records.md) completes
the existing [command feed](fledge-media-commander-feed.md),
[replica](fledge-media-authority-failover.md), [persistence](fledge-media-authority-journal.md)
and [content preflight](fledge-media-authority-stream.md). The module
runner and shared match suite stage the actual last-standing example
documents. As in tests/actor/tests.cpp stress, switch to deathmatch,
open 100 independent predicted clients in the 16 km world, move for
150 ticks and stop for another 150, with 20 ms delay and 5 ms jitter.

Native CTest actor and authority_world_persistence passed. Deterministic
Fledge matched the native counters exactly, 10000 packets, 488910 bytes,
3570000 uncompressed bytes and 100 full packets. Every client was ready
with acknowledgement above 200 and fewer than ten visible characters.
No retained command history. This verifies traffic, not WAN capacity
or equivalent runtime speed. The native debug loop reported 994 ms.
Fledge shared_match passed 43/43 in both numeric modes. Separately,
native shared_match failed at tests/shared_match_test.cpp line 560 on
the known stale batchedPaths counter. This is still open. Keep the
original test and its worker threshold. All 19 targeted module suites
and the additional actor_authority_stress module passed.

## Standalone integration

Integrated race session 5476bfbf32, idle seats 502c271398 and packed
extensions d4a6ed2bb5. Release CTest passed 23/23 fixed and 13/13 float.
The float compiler ran out of temporary storage while linking its
reference program. A serial retry succeeded on the same volume.
Both race projects completed the restore scenario from second 30 for
600 ticks in both modes. The road race matched 49fe9f093949e85a and
fd10079b40b2280a. The actor race matched 1925526124564444048 and
16794189913622937729.

Nine rotated trials after warmup, workers 0, seed 1, 120 seconds.
Median simulation ms on original deterministic 257968fad3, standalone
fixed, standalone float. Racing 55, 75, 71 and road_race 24, 27, 24.
Fixed checksums 8736642723110005139 and 06bbb4b8f58a824c matched C++.
Float 6128327186385716218 and 94615f8195c899b9 match the previous
native comparison. End-to-end fixed road_race took 33.8 vs 41.4 ms
but racing took 83.5 vs 70.8 ms. No speed parity claim. Next isolate
remaining per-car costs and the native worker bridge before retirement.
