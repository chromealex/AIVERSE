# Lua project handler parameters

Base 7520d3dbeb. Registration 08611ac0c3, implementation and tests ea23ea99fa.
Latest shared progress reading was 31.4% switched and 59.1% written.

## Scope

`engine/fledge/game/project_hooks.fdg` now admits anonymous start callbacks
with parameters and anonymous event, every and tick callbacks with multiple
formals. Previously valid Lua such as `on('start',function(x) print(x) end)`
forced AUTO to reject the project. Named and anonymous handlers now use
`twin_syntax.project_parameters` and the existing VM argument vector. Missing
slots yield nil and a repeated name resolves to the last parameter. The Lua
limit of 200 formals, identifier checks and restrictions on file captures
remain in force. Variadic anonymous project callbacks remain unsupported.

`engine/game/ScriptEngine.cpp` dispatches no arguments for start and one
tick for tick and every. The scheduled std.triggers override also receives
the tick. Like callStd, Fledge still retries failures on subsequent ticks
and reports only the first error with the standard library prefix.

## Verification

- Built `tests/fledge/compare/old_sums/project_arity.cpp` against the x86_64
  GameCore libraries and flags from nemi_livepatch_object_tests. The initial
  map lacked trigger definitions, so the standard override was never scheduled.
  Added a time trigger to both maps. Native and Fledge produced the same 13
  entries across three ticks, including one error. The initial draft expected
  the standard rule last. The native trace confirmed it runs first and now
  supplies the expected order in `tests/fledge/modules/project_arity_test.fdg`.
- Pinned Fledge interpreter with filter `project arity` passed 2/2 in each
  of fixed and float, including 200 and 201 parameters and malformed syntax.
- In fixed mode the filter `project` passed 15/15 in project_callbacks_test
  and 3/3 in project_hooks_test, including imports. The old negative case for
  a valid start parameter now uses a malformed trailing comma. The original
  valid form is exercised with nil arguments in the native comparison.
  The separate filter `unsupported files and incomplete` passed 1/1.

Next, refresh any offline catalog kit that binds the changed engine input.
No new bridge, CMake change or full headless build was needed for these checks.
