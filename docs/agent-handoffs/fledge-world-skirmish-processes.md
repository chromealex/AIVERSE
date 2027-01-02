# Direct world_processes on Skirmish

Base `69119fccd8`, implementation `a39cf162c3`, branch codex/nemi-skirmish-process. Latest integrated progress.py reading was 31.4% switched and 58.7% written.

## Existing installer

`examples/native/world_processes/WorldProcessesModule.cpp` forwards to createWorldProcessesNativeModule, whose NativeSystem installer passes no physics callback in WorldProcessesNativeModule.h. The v1 definition already appears in the standard registry of `engine/fledge/game/project_modules.fdg`. Its _install forwards config, match map and placed handles directly to `engine/fledge/game/process_module.fdg`, which calls install_with with no physics host. No separate project_native override or planet-demo settings are needed. The factory was already in Ready. No change to native source, selection, generated files or installer.

## Verification

Run `python3 -B tests/tools/fledge_headless_world_processes.py RUNNER SKIRMISH --native REFERENCE`. For a standalone float smoke check pass `--float` without a reference. Use TMPDIR on the designated build volume. The test edits only its own staged template. Empty flags and no authored components preserve the ordinary archive. A circuit flag alone installs its schema. All 29 sample entries in authoring-examples.json plus the two linked rows from tests/world_processes_gamecore_native_test.cpp exercise ten actual schema families. Both programs rejected unknown and mistyped flags, planetary crowd support on the flat map and unavailable forest physics.

The deterministic C++ probe compiled the original sample factory with a temporary NativeRegistrar for world_processes version 1 and linked it ahead of the existing perf-arm-OFF libraries using the native main object. The perf-arm-ON standalone executable passed the same six-second checks. Seed 7 ended at 97b5b67e9de83d9d on tick 120 with identical checkpoint log, save continuation and replay. The imported interop checks also passed over 300 ticks, 22 commands and 15 checkpoints, ending at 0c7581cd5b0e33cc. This includes byte comparison of saves, bot sidecars and replay bodies, both load directions, invalid sidecars and three restore paths.

The standalone perf-arm-float-fdg executable passed tick 120 at 44b4c622a9ca2336. No native float pairing was run. A separate walk31/runner candidate failed the first negative test and proved to be a benchmark driver without the headless CLI. install30/joined/headless is a source kit. Only the actual headless executables above count. No speed claim or full build.

## Next step

Parent owns the AUTO factory guard and CTest registration for Skirmish with explicit NEMI_NATIVE_DIR=examples/native/world_processes. Re-run the standalone test on that build, keeping arbitrary C++ factories outside the direct selection.
