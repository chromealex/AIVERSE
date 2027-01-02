# Standalone interpreter selection and state admission

Plan ca985b3236 and implementation 7e5b41a29d on 5cbba59130. Target 6.0.0. Progress 31.4% switched and 59.8% written.

A fresh AUTO configuration previously selected OFF for a game shipping only Fledge installer and script sources unless the user knew to request the interpreter. Default.cmake now considers local flat or nested twins, checks the runtime, and retains the selection only after project validation. Explicit ON and OFF remain overrides. Clear older cached OFF values with -U NEMI_FLEDGE_INTERPRETER. Scripts still require a live edit, mod or explicit CLI request to run. The ordinary match runs compiled code. C/C++ providers remain explicit.

Native.cpp probes a detached NativeState on each edit. The interpreter used to omit that check on cached and fresh programs. The shared admission check now covers live edits, initial mods and parity. A rejected initial mod retains the original handlers. Restore and rollback relink without migrating the borrowed state.

## Verification

- Reproduced the previous OFF result. tests/tools/fledge_project_twins.py passed against compiler 7e23e18aa9 and a fresh verified offline kit. Covered switching games in one cache, missing or malformed inputs, explicit overrides and rejecting the wrong Apple CPU. An early kit build detected changing inputs and another failed on the initial fallible wrapper syntax. Fixed the wrapper and repeated generation and verification. An intermediate reconfigure during the architecture edit failed. Rerunning the complete selection matrix passed.
- Built Release deterministic macOS arm64 with NEMI_HEADLESS_ONLY and AUTO, no interpreter flag. Final rebuild passed all seven selected CTests including direct command hooks, the generator, interpreted twins, Income, modules and CLI. All four Clockwork cases passed after renaming a shadowed setup variable. Verified both initial mod outcomes, rejected parity and live edits, unchanged arrays and fields, rechecking cached programs and static rollback.
- module_tests.py passed native_code, twin_hook_choice, twin_hook_factory and headless_twins.
- Replayed the 1200-command fixture from fledge-apps-generated-orders.md with all 60 checkpoints and the corresponding interpreted recording. Seed 5, one worker, 80 alternating samples including startup. Medians in a fresh directory, original C++ 17.11 ms, compiled 8.15 ms and interpreted 9.44 ms. Second directory 16.84, 7.89 and 9.43 ms. Relative to the prior Fledge build, median paired deltas were +0.04 to +0.05 ms compiled and +0.10 to +0.11 ms interpreted. No Linux or float runtime measurement.

The pinned runtime still incurs package discovery cost when launched beside the engine manifest and lock. Fledge PR 238 addresses this separately. The candidate passed the four embedding suites locally and took 9.89 ms versus 17.95 ms original in that directory. It is not the pinned runtime. Next extend command support while keeping native provider admission and performance checks.
