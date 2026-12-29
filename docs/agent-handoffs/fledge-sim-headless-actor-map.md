# Headless actor map override and compatibility audit

Implementation 34b7514a88.

Branch `codex/nemi-dec29-port`, starting revision `91d0cceab5`.
Engine progress is 31.3% switched and 56.0% written at handoff.

## Comparison

The only C++ include of `apps/headless/ActorRunner.h` is in
`apps/headless/main.cpp` after Args. Its file-local `playFps` has just
one caller there. The native compatibility executable still needs it.
Keep that header until the remaining native entry point is retired.

Compared the native branch and dispatch order with
`headless_options.fdg`, `game/headless_cli.fdg` and
`game/headless_actor.fdg`. Restore conflicts are checked first.
Desync diff and playtest report precede actor. Replay bypasses actor.
On an actor project without replay, actor wins over twin parity,
playtest, softlock and benchmarks. The runner ignores RTS diagnostics,
including quiet, tick and checksum logs. It rejects recording and
generation after loading the requested map. Zero seconds performs
setup and optional load without stepping or saving. The restore check
uses the first eligible tick and may continue beyond the main limit.
The original match returns to the snapshot before the save. The
collision readiness retry keeps the 30-second monotonic deadline.

The explicit actor map override in C++ uses filesystem path composition.
The previous Fledge code prefixed the project even on an absolute
override. `game/headless_actor.fdg` now uses the standard `fs.join`
and handles Windows drive and UNC roots. Only the explicit override
uses this path. Manifest and collision assets still use the project
reader. The native RTS branch uses plain concatenation and remains
unchanged. No shared CLI, CMake or C++ edits.

## Checks

A new in-memory test initially failed with FDG1018 on the absolute
override. After the fix all six local tests in
`tests/fledge/modules/headless_actor_test.fdg` passed through filtered
interpreter runs in each numeric mode. They cover both override forms,
Windows path composition, mode priority, zero ticks, unsupported modes,
load and save failures, first-tick saves, restore continuation and
rollback on a rejected archive. Windows strings were tested on the
current host. No Windows executable, native build or full runner
comparison was run in this stage. The earlier five-template comparison
is recorded in [the CMake handoff](fledge-apps-headless-cmake.md).
Next rerun the standalone comparison with an absolute map override.
The integrator owns the final SHA and switch decision.
