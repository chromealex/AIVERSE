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
