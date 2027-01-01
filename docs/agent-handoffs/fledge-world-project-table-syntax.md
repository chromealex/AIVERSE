# Project Lua table syntax

Base 77e24276b5. Implementation 8382cc01db. Shared progress.py was
31.4% switched and 59.1% written. This covers parsing, without switching
a caller or marking a native file Ready.

In game/twin_syntax.fdg the project state root has op project_state.
Entity data stays a game.data query. Nested fields, indexed keys and
aliases are ordinary index and edit expressions. A parallel assignment
keeps the original order of all owners and keys for the existing VM
target pass. A standalone game.data(h) remains an ordinary call.
Rebinding state or declaring a shadowing local or parameter is rejected.
The project-only game.units{...} form consumes one table literal before
the following field chain, so a trailing [1] selects the returned handle.

## Checks

* With Fledge 7e23e18aa9, twin_project_syntax_test passed 2/2 per mode,
  including both orders of the parallel targets and error paths.
  Ran twin_project, project_hooks, twin_map, twin_project_syntax and
  an additional staged test of handle selection, game.has_data and
  native rejection of an unbound state global. All 15 passed per mode.
  The original NativeLua copy semantics of game.data remain covered.
* Compared ScriptEngine.cpp registry state and ScriptApi.cpp gData and
  gHasData. Ran the C++ arm64 trigger dispatch host on a temporary
  triggerlab copy with a start callback corresponding to the first
  syntax test. After swapping fields through aliases, both the entity
  table and the nested global table saw the same change. The callback
  checked game.has_data and the assigned value, then logged dispatch=12.
  Seed 1, workers 0, two seconds, checksum 7291887b9c5379aa.

The corresponding Fledge VM backing, lifetime and archive handling are
in a separate stage. Compare the integrated host with the native match
after those changes. No runtime or generated source was changed here.
