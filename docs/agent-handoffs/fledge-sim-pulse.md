# Pulse project installers for parity tests

Implementation 3fe91f7f6f.

Branch `codex/nemi-dec29-port`, starting revision `86f3fb2c41`.
Engine progress is 31.3% switched and 56.0% written at handoff.

`tests/fledge/pulse` is a two-player project with the configuration
of `tests/livepatch/lua_twin.cpp`. Its native directory selects the
original `tests/livepatch/generated/PulseModule.cpp` or the v2 file.
The only difference between the two golden implementations is a
factor of two on each pulse. Both use version 1. The Fledge installer
selects the second implementation with `--feature pulse_v2` and
writes cfg.period, cfg.amount, cfg.unit and pulse in one native.Entry.
It registers native.pulse and the native:pulse live config owner.
The regular games keep their default project_native installer.

The fixture uses the existing Lua twins from `tests/livepatch/twins`
as separate parity inputs. The project does not ship copies. To test
file discovery, place the desired source at native/pulse.twin.lua in
a temporary copy of the project.

## Staging and verification

Run `python3 -B tests/tools/fledge_headless_pulse.py --modules`.
The script calls build_battle.stage_sources with the project installer
as native, stages pulse_test.fdg and the fixture as pulse, then tests
the package through the interpreter. Both cases passed in all four
combinations of fixed or float and original or doubled logic.
They check the pulse on every tick, an ordinary archive round trip,
validation, config migration and rollback. A CMake script checked
both native source paths and the registered factory.

For the desktop comparison, use
`-DNEMI_NATIVE_DIR=tests/fledge/pulse/native -DNEMI_FLEDGE_HEADLESS=OFF`
for C++ and the standalone builder with
`--app headless --native tests/fledge/pulse/native/project_native.fdg`.
For v2 set NEMI_TEST_PULSE_V2=ON for C++ and add the pulse_v2 feature
to the Fledge invocation in the staged package. The generic builder
does not set this fixture-specific feature. The command
`python3 tests/tools/fledge_headless_pulse.py NATIVE FLEDGE_CLI`
checks opposite-runtime replays by desync checksum at every tick
from 0 through 40 plus the ordinary checksum logs and save bytes.
No compiled comparison, provider, or live Lua execution in this stage.

## Follow-up

Match snapshots restore the configuration on rollback. A fresh match
loading an archive with a changed configuration needs a separate fix.
The shared native transfer currently checks configuration equality
before restoring the recorded edits. Native.cpp permits the changed
configuration for modules with liveConfig. Require agreement with
the recorded edits before installing a restored configuration.
