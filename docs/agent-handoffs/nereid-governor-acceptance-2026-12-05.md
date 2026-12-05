# NEREID governor acceptance checkpoint — 2026-12-05

Tested code: 56d9cf4b7aaab4a61ed78a7aac1648289a731237. Branch: codex/nereid-water-governor-dec05. At inspection the branch was 83 commits ahead of main, zero behind (106 changed paths); do not infer integration readiness from this comparison.

## Executed independent CI
- [Standalone governor policy, run 47434300973](https://github.com/chromealex/AIVERSE/actions/runs/47434300973): completed/success. Retrieved job 145395386579 log and verified the following exact commands and success markers:
  - `c++ -std=c++20 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I. tests/render/nereid_water_governor.cpp -o /tmp/nereid-governor`
  - `/tmp/nereid-governor`: PASS NEREID water governor: frame budget, hysteresis, ordered samples, transition, ripple fade, reflection fade, dual admission, near guard.
  - `python3 tests/render/verify_nereid_governor_transition.py --self-test`: PASS governor transition audit (synthetic rows only).
- [Native GLES capture, run 47434300851](https://github.com/chromealex/AIVERSE/actions/runs/47434300851): in progress at inspection. Checkout and dependencies succeeded; renderer/RHI build and tests not completed. Previous superseded runs were cancelled, not passed.
- Native Metal, physical GPU timings, merged-tree Mac quick gate and visual promotion: NOT RUN.

## Integration audit and remaining work
Updated existing feature manifest changed_paths to include the 65 previously unlisted changed paths from the current branch comparison, plus this handoff. No new runtime source, workflow or test changed in this checkpoint; intentionally avoid cancelling the native job. No claim that the strict feature checker has run or that the branch is ready. Existing roadmap remains in progress.

The forced transition harness verifies both directions in telemetry. Its current 16-image capture limit means reverse transition imagery is not guaranteed; add an explicit full-schedule capture gate after native evidence is collected. Metal dual acceptance must require an actually encoded dual frame; GLES software timings do not certify a mobile device. Keep these experimental flags off by default. On Mac, use the built renderbench executable with `python3 tests/render/verify_nereid_governor_transition.py "$RENDERBENCH" "$BUILD_ROOT/nereid-governor-dual" --mode dual --require-dual`. This is a focused check, not a replacement for the merged-tree `./run-tests.sh --quick` gate. Do not merge until native evidence, integration checks and the mandatory Mac gate pass.

Changed: docs/features/nereid-ocean-acceptance.json, docs/nereid/HANDOFF.md, docs/agent-handoffs/nereid-governor-acceptance-2026-12-05.md. No main merge.
