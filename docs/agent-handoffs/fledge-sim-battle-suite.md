# CTest coverage for mobile battles

Implementation de3bc5fed4.

Compared the 21 cases in `tests/net_mobile/battle_tests.cpp` from
`27d2d68710` on `codex/nemi-dec29-port`. The complete case-to-test
mapping lives in `tests/tools/fledge_battle_suite.py`. The integration
owner registers the runner for deterministic standalone networking only.

Run with the same compiler and content as the CMake targets.

```sh
python3 -B tests/tools/fledge_battle_suite.py --compiler "$FLEDGE" \
    --templates "$NEMI_TEMPLATES_DIR" --work "$BUILD_ROOT/battle-suite"
```

The runner checks the compiler pin, uses the locked package inputs and the
server transport staging, and runs four groups sequentially in a temporary
directory. Only the selected test labels change in the staged sources.
The runner checks all native names while the original file exists, requires
21 unique entries and checks the exact successful count for each group.
The C++ executable and its tests remain available in native builds.

| Owner | Cases | Checks against C++ |
| --- | ---: | --- |
| `tests/fledge/system/ways_test.fdg` | 6 | Both encrypted payloads byte for byte, unadmitted client and bad packets, replay rejection and address migration, 400 ordered messages at 10% and 20% loss with both redundancy settings and p95 below 300 ms, server load and RTT, real encrypted UDP echo of 4 and 2 within three seconds. The loopback case requires sockets and fails if unavailable. |
| `tests/fledge/system/match_host_test.fdg` | 5 | Admission and decoded ticket-required error, release and timeout, restore delays 1 and 5 with both exact and padded empty input frames, checkpoint tick and hash after timeout, lease expiry after disconnect, signed desk calls including stale and duplicate requests. |
| `tests/fledge/modules/battle_mobile_test.fdg` | 8 | Authenticated round trip, ticket validity, stick and release command encoding, correction smoothing, three 15-second HeroDuel matches with per-player connection, report and rollback checks, 20-second suspend and rebind, 8-second desync, one human and a bot over virtual Wi-Fi with JSON payload and opaque fallback. |
| `tests/fledge/modules/battle_outcome_test.fdg` | 2 | Installed topdown_arena, two 40-second bad-link matches, drone reports and drawn jumps, then a 120-HP duel and another 100 predicted ticks with a frozen result. The ordinary module test retains its self-contained fixture. |

The initial single import graph check was stopped after a minute. Individual
staged `fledge check` passed for all four sources. Filtered interpreter runs
passed the four short mobile tests (authenticated round trip, ticket,
controls and smoothing), including a repeat of controls with the staged
prefix. A temporary staging probe matched all 21 source names and rejected
a 20-case report. All four Fledge test files use LF.

Next run CTest on the standalone configuration with real templates and
loopback available. The release linkage, native comparison, long virtual
matches, real sockets and the full runner were not executed in this stage.
