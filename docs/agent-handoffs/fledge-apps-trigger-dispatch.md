# Built-in triggers on the Fledge match

Base ab3f93cae2. Implementation f411c3e242 and generated match 343fcd36c7.

The regular match already used game/triggers.fdg via outside.fdg. The Lua
host nevertheless loaded a second implementation for every VM. Removed
StdLua.h generation, its include directory and the script source table from
the game build. The two unused files under engine/game/lua remain pending
permission to remove them. User scripts still need their host.

Project overrides still load in commands, triggers, victory, waves order.
For a direct std.triggers(tick) call from a project, the existing MatchCall
interface sends the requested integer schedule to triggers.run_at. The
condition clock and duration measurements still use the real match tick.
The default period is zero when there are no definitions and one otherwise.

## Checks

- tests/tools/fledge_trigger_dispatch.py BEFORE AFTER --standalone RUNNER
  on arm64 Release. Recompiled ScriptEngine.cpp and generated match C with
  the native build flags and linked with the original target dependencies.
  Three 205 second triggerlab runs matched the original host and standalone
  on every recorded checkpoint, final checksum and save file. Checksums
  9cdfa07312997007, 31089fa62edace98, ea0579296d7e9dd0. The override ran
  eight times at a five tick period. Direct tick 600 produced the original
  state. The original host exposed the embedded stdlua table, the modified
  one did not.
- Full rebuilt C-only Release headless passed 26/26 CTest. Repeated the
  comparison using isolated output directories. With no concurrent build,
  median match loop of five runs after warmup, workers 0 seed 1 at 4100
  ticks, original native 257968fad3 444 ms and Fledge 182 ms. Mean step
  89.19 vs 32.86 microseconds. The separate one-second mixed host launch
  changed from 58.93 to 59.08 ms under build load. Alternating 50 launches
  after two warmups without that load gave 58.74 vs 58.29 ms.
- The first float test linked two updated objects with an older Debug
  archive and exited on signal 11. Rebuilt the complete x86_64 float OFF
  target through CMake. Linked the original ScriptEngine.cpp from
  ab3f93cae2 with those same libraries for the control. Both passed the
  three two-second matches and the override and direct-call checks.
  No long float benchmark.
- script_triggers direct schedule test passed in both numeric modes.
  module_tests.py script_triggers twin_names match_relaunch shared_triggerlab
  passed on the combined tree. No full repository build in this stage.

Next migrate remaining game-provided Lua code before retiring the VM.
Keep arbitrary project overrides on the compatible host.
