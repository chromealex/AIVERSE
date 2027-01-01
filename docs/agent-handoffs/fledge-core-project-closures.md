# Nested project callback closures

Base a0d7b8ef23. Registration 4368fdbe75. Fledge implementation and tests
fe0b12ae1b. Native oracle 5f5bdf655e. Latest coordinated progress.py
reading was 31.4% switched and 59.1% written.

A function value uses an index into a closure array. The existing project
session shared table records, but a second hook could resolve the first
hook's index to an unrelated local function or an absent entry. The shared
session in game/project_state.fdg now owns the active closure array as well.
game/twin_tick.fdg numbers file declarations after existing closures, checks
indices before calls, detaches nested hooks and clears the outer array
after the outer state flush, including errors. This is scoped to synchronous
calls between separate hooks. It does not provide same-Hook recursive
invocation frames or persistent function serialization.

## Verification

- tests/fledge/modules/project_closures_test.fdg passed 3/3 in both fixed
  and float. A start handler stores an increment closure, calls game.damage,
  and before_damage invokes the original closure despite a local decoy.
  The inner handler returns a different closure through game.data. Both
  active and session arrays are empty on normal and error returns. A separate
  declaration check exercises the file index offset. Existing
  project_guards_test.fdg passed 4/4 in fixed.
- The initial native game.damage probe aborted in game/match_transfer.fdg:20
  (expected size check, 1 vs 4693) with the available linked game libraries.
  The exact cause remains open. To check the Lua VM independently of that
  solver, tests/fledge/compare/old_sums/project_closures.cpp enters the
  original ScriptEngine through callAction, then invokes beforeDamage from
  its onLog host notification. Linked using nemi_livepatch_object_tests
  dependencies, the fixed native run printed dispatch and 13 13 18, matching
  the outer cell, observed result and returned function in Fledge.

Next check the native damage path with matching generated and host libraries.
Keep file-level helper admission and mutable module captures separate.
