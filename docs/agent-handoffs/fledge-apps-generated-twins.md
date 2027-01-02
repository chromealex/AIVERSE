# Generated Fledge twins

Plan 825ad5e7ab, implementation cd55dc12ff for 6.0.0.

tools/agent_bridge/native_module.py generates native/<id>/<id>.twin.fdg.
Supply a Fledge tick body with --twin-tick, including return. The default
preserves the input state. Existing nonempty Lua sources require an explicit
port on first generation. Existing C++ regions and optional Fledge hooks
survive regeneration. No old project files are deleted. The project still
needs a registered projection and an interpreter-enabled headless build.

engine/fledge/game/interpreted_twins.fdg resolves the flat or generated
location once before reading the script for parity and headless_cli live
activation. Ambiguous layouts fail. tools/agent_bridge/carry_over.py
selects the matching parity report, requires coverage for at least 300
ticks, and rejects mixed-language bundles before changing the project.
The bridge store's direct device receipt API still needs Fledge-specific
source and parity checks. Legacy Lua projects and C++ hosts remain.

## Checks

- Compiler check with and without interpreter passed. Regenerated the
  game project with no tracked changes. Both numeric C syntax checks passed.
- Agent bridge discovery passed 52 tests. Final test_native_module.py
  rerun passed 14 including flat-name conflict and wrong runtime report.
- tests/tools/fledge_generated_twins.py exercised generated scripts through
  libnemi_script. Empty, Pulse v1/v2 (periods 7 and 20) and Income matched
  expected state and grants for 300 ticks per trace. Pulse C++ output
  matched the original golden files.
- tests/tools/fledge_project_interpreter.py passed one staged clockwork
  installer test using the generated nested file for parity and restore.
- Four Release CTests passed (commands, live, twins and pulse), including
  duplicate rejection in both modes. Structural feature check passed.
- Eleven paired Release medians with nested Fledge scripts against native
  references from 257968fad3. Pulse v1 at 18000 ticks with save took
  48.84 ms native and 29.18 ms interpreted. Pulse v2 took 48.93 and
  29.67 ms. Income parity at 300 ticks took 18.20 ms C++/Lua and
  9.96 ms Fledge. No full client or distribution run in this stage.

Next cover direct device receipts, then switch the exact Income copies
and migrate Wizard script generation with client compatibility checks.
Progress 31.4% switched, 59.9% written.
