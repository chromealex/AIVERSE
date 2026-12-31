# Twin declarations while the world is unavailable

Base 1e3d3999dd. Plan 3ca7780a0e. Code and regression test 2bec58b8d9.
Latest shared progress reading was 31.4% switched and 59.1% written.

Compared the chunk and hook checks in `engine/game/NativeLua.cpp` lines
160–260 with `engine/fledge/game/twin_syntax.fdg` and the load path in
`engine/fledge/game/twin_tick.fdg`. The loader now handles nil probes of
game, field, raid, progression, encounters and math.random, both spellings
of the random field, and faults in standalone calls and initializer operands.
Resolving hidden names during evaluation preserves short-circuiting. Indexing
a missing table faults before evaluating the call arguments. Calling a missing
function evaluates the arguments first. Neither operation needs a world.

File-local hook declarations remain helpers and never register themselves.
The loader includes aliases and anonymous assignments in its ordered retired
hook check after initializers have run. Current nonfunction checks inspect
global declarations. The existing declaration-mask check in twin_hook still
rejects an undeclared filter without replacing the active module.

The original C++ Income executable ran 45 sources in a temporary project
with the MAP and RULES of `tests/fledge/modules/twin_loop_fixture.fdg`.
Write each source from `tests/fledge/modules/twin_loading_test.fdg` to
`native/income.twin.lua` and use `--project . --lua-twin-parity --require-twins
--quiet --seed 37 --twin-ticks 2`. The test records the resulting acceptance
or the exact refusal after the module prefix. The additional active callback
test exercises the Fledge change and rollback path.

An initial staging attempt omitted gpu.c. After linking all root C inputs,
filtered interpreter tests passed in deterministic mode for loading (3),
admission (4), redefine (4), file (5) and mixed (3), and in float mode
for loading (3). No generated source or CMake build was required.

This remains a checked subset of Lua. Arbitrary file-level control flow,
dynamic helper construction and assignment lists mixing a previously
declared local hook and a global hook still need separate handling. No Ready
entry was changed.
