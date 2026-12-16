# PULSE first checkpoint

Client diagnostics, branch feature/aiv_pulse_first_snapshot at
affc2c4b13399ef2a48d1397e686e646b932b2d8. The
[Linux Clang failure](https://github.com/chromealex/AIVERSE/actions/runs/49755269159/job/153276405301)
on #565 concerns the unchanged pulse_recovery test. Its very first offer
can race with the writer acquiring its mutex to enter the wait loop.
The nonblocking producer then drops the sample before any write starts.

Before the fix, macOS AppleClang C++20 with -O2 -DNDEBUG passed 100/100
sequential runs. Four workers running 500 copies failed the first-checkpoint
assertion three times. The inspected PULSE sources matched main.
Make the worker ready before returning from setup. Keep frame offers
nonblocking, the original timeout and the recovery format unchanged.
Check a single completed interval and immediate shutdown as well.

## Startup handshake, 2026-12-16

Plan `12238061cc886bf5aa75ffaebf639e56492a6a2c`, implementation
`f52890b567871fc2c400f70bd8b4b74d26a896ff`.

- `apps/client/ClientPulseRecovery.h` uses the existing condition
  variable to acknowledge startup under the writer mutex. Construction
  finishes once the worker releases that mutex to wait for work.
  No file write occurs during this handshake. The frame path still uses
  try_lock and can skip an offer when the writer is busy. The bounded
  snapshot, shutdown and staged file replacement are unchanged.
- `tests/pulse/recovery.cpp` also verifies one offer followed immediately
  by shutdown. The original first-checkpoint timeout is unchanged.

Compiled the test with AppleClang on macOS at the checkout root using
`clang++ -O2 -Wall -Wextra -Werror -DNDEBUG -std=c++20 -I. tests/pulse/recovery.cpp -o "$PULSE_TEST_DIR/test"`.
The same regression source with the three ClientPulse headers from
affc2c4b13 in a higher priority include directory failed the original
first-checkpoint assertion 25 times in 1,000 runs with four workers.
The fixed build passed 1,000/1,000 with four workers. See
`docs/evidence/pulse-first-checkpoint-stress.json`. These are separate
samples under concurrent compilation. There is no claim of an exact
failure probability or a bound on disk latency.

Also passed 10/10 with -O1 -fsanitize=thread, the standalone
tests/pulse/client.cpp and tests/pulse/recorder.cpp in Release, and
`python3 tests/pulse/test_analysis.py` (19 tests). Layer check passed
with zero inversions. Site data check passed (293 entries).
Pending Linux Clang CI, broader native coverage, linked PULSE CTests and
merged-tree Mac quick. Review this change independently of #565.

### Main sync, 2026-12-16

Commit 83828b6ae56d1a9a01b780ae9e4238ce80f91017 brings main cec3f65ba5 into
39652de4781b3f79080ad5b765e470ec949a43f1. Verified that docs/agents/feature-policy.json
and docs/devlog/systems.json preserve the PR records and add the PhysicalSky
entry unchanged. Regenerated docs/devlog/live with python3 tools/site/build.py
feed. The site check passed 294 entries with no errors. The partial compliance
audit against origin/main passed. No runtime edits were made to resolve conflicts.

The Mac quick gate on 39652de478 passed 981 tests with 7 skips and no failures in 2950.95 seconds. All six portable PULSE jobs passed. The Windows suite failed four unrelated cases tracked in #622. The new main includes a renderer change and needs a fresh gate.

Before integration, verify strict readiness, CI and the Mac quick gate against
the current merged tree.

### 2026-12-16, portable matrix and synchronized Mac gate

Commit 3b9bb75fb38009636e94583ac63768792871b90d records the platform
results for 42516ebad42e9e6f5951d125b13c11a7bbfe4d2b. See the [verification
command](../evidence/pulse-first-checkpoint-platforms.json) and
[log](../evidence/pulse-first-checkpoint-platforms.log.txt).

- [Portable matrix](https://github.com/chromealex/AIVERSE/actions/runs/49802371313)
  passed all six jobs. Linux g++, Windows clang++ and the Android emulator
  run the recovery case. Emscripten runs recorder and routing only.
- [Linux CTest](https://github.com/chromealex/AIVERSE/actions/runs/49802371052)
  passed pulse_recovery on x64 GCC and Clang and arm64 GCC.
- The Mac quick run at 42516ebad4 passed pulse_recovery in 0.18 seconds.
  Two of 988 tests failed, seven skipped. playtest_headless timed out.
  Of 280038 checks in aiverse_tests only grid_fields_perf_256 failed,
  measuring 28.462 ms against a 25 ms limit. The isolated grid case
  passed at 13.497 ms. The two CTest cases below passed at 274.87 and
  0.08 seconds respectively. Limits and test selection remain unchanged.

```sh
"$MAC_BUILD/aiverse_tests" grid_fields_perf_256
ctest --test-dir "$MAC_BUILD" -R '^(playtest_headless|pulse_recovery)$' --output-on-failure
```

The previous full pass covers the older tree. Next, repeat the complete
Mac gate when competing builds finish, then check CI and strict compliance.

### Integration with main 25a0faacfc, 2026-12-16

474cee032c2d991ad669c7f9acf23db0e6ea3c6e integrates the upstream
balance and PULSE changes into 3fe22ec966. The conflict in
docs/features/pulse.json preserves the upstream evidence and earlier
export report. The generated feed includes both sets of roadmap items.

18533c5e618f6493c5a25063f2aa2a3f96c3112a records the new Mac results in
docs/evidence/pulse-synced-620.json and its companion log, and updates
docs/features/pulse.json. On 474cee032c a full Debug rebuild completed
after a host stall. All 18 pulse_ CTests passed in 43.17 s. The exported
source configuration, MCP registry, catalog, layers, compute twins,
runtime flags and site checks passed. Both feature manifests passed
--ready and strict compliance returned zero errors on 18533c5e61.
The earlier hosted GCC failure was an HTTP 504. The previous MSVC run
failed the four tests tracked in #622. On #621 the GCC run without
this fix failed pulse_recovery. Next, check CI on the updated PR and
run the complete Mac quick suite against the final combined tree.
