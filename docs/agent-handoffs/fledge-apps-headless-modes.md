# Headless CLI integration, 2026-12-29

Implementation 75953e0f20.

Reference apps/headless/main.cpp with the game crossing fixes from 1f4bd65685.
The Fledge host now dispatches actor, replay diagnosis, generated maps,
playtest reports, softlock checks, benchmarks and restore verification.
The normal match prints unit, profile, raid and progression details.
Only skirmish unit output was compared with the native executable.

The filtered headless_cli test passed in both numeric modes. It checks a
restore at tick 20, recorded checkpoints, profile, unit dump and replay
diagnostics with state. The release executable passed fledge_headless_test.py,
fledge_headless_interop.py and playtest_headless.py. In skirmish both
executables agreed at tick 300 with 22 commands and 15 checkpoints,
checksum 3c15a646098c2951. They read each other's saves and replays,
agreed on all three 40-tick restore checks with --cow-snapshots and
produced identical unit dumps. Playtest ran one match and the eight-run
batch. The three native MCP tests for lockstep, time travel and softlock
passed after rebuilding the client, MCP and native headless.

The default CMake entry point is still native. Missing work includes
running real C++/Lua twin comparisons, parallel path jobs and accepting
arbitrary project scripts. Compiled rule bindings require matching
sources. Copy-on-write protects the whole world at the first write.
The next check is to build the same Fledge program as a CMake target.
Tracker 31.3% switched, 55.4% written.
