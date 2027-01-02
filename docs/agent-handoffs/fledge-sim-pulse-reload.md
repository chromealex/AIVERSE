# Restore a recorded Pulse configuration in a fresh match

Implementation 3f0d4ed2a1.

Branch `codex/nemi-dec29-port`, starting revision `74685aa87f`.
Engine progress is 31.3% switched and 56.0% written at handoff.

## Comparison

`engine/game/Native.cpp` accepts a saved configuration that differs
from setup only for a module with liveConfig. The values come from the
save. `Simulation::reinstallLiveDataFromLog` in
`engine/sim/Simulation.cpp` folds complete recorded payloads in order
starting from the base, installs the final state without migration and
then checks the world checksum. The Fledge transfer previously failed
on the initial config comparison, before it could replay the changes.

The Fledge module opts in by registering a validator under its
native:<id> owner in NativeModules.reload. This requires a pure fold
that only reads immutable setup data. The save reader checks these
owners and folds the logged configs before replacing the current world.
Non-config owners still fold against the restored world. Both passes
use the same live_command assembler. As in C++, only a complete payload
contributes a state. The serialized layout is unchanged.

During the module transfer, the expected config is available only for
this read. The serialized config must match it exactly. Pulse checks
the three saved cfg fields against that config before any native fields
are copied. This also protects cross-numeric loads where the ordinary
final checksum comparison is skipped. The normal install path then
sets the owner's config without overwriting the restored pulse. A
failure uses the existing snapshot rollback. Without opt-in, or for
standalone transfers without the match log, the existing equality
and field checks still apply.

## Checks

The fresh-match test first returned "corrupt module state". After the
fix, `python3 -B tests/tools/fledge_headless_pulse.py --modules` passed
5/5 for each of fixed, float, fixed v2 and float v2. These cover the
two successive edits, load into a fresh match, eight continuation
steps, a return to the base save, and rejection of changed archive
config, inconsistent cfg fields, missing recorded edits, invalid unit
or period, and a multipart payload over the owner limit. Invalid
config payloads left the restore serial unchanged. The existing
`project_modules_test.fdg` case "project systems preserve" passed
under the interpreter in fixed and float with the default installer.

The initial isolated staging directory needed the engine manifests
to resolve the packages. The companion parity runner change includes
both manifests and keeps temporary caches outside the source tree.
No desktop binary or native replay comparison ran in this stage.
Next compare saved live-config sessions against the compiled C++
Stage 34 and 39 tests and regenerate game C through land.sh.
