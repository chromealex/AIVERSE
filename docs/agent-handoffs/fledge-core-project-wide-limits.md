# Wide Lua limits, scheduled overrides and event errors

Base c829a5e523, registration 3619bb1238, implementation and tests 6f63e31ade.
The last shared progress measurement was 31.4% switched and 59.1% written.

## Native comparison

Built tests/fledge/compare/old_sums/project_wide_limits.cpp against the x86_64
GameCore libraries using the compile and link options of nemi_livepatch_object_tests.
The test calls ScriptEngine::runCommand, callStd and tick, with an emitted chat
event. Both command and start handlers use 20000 iterations.

- With 4294967297 as both budgets and the standard period, the native sequence
  is command, std, start, then `scripts/wide.lua:8: bad chat [event handler scripts/wide.lua:8 disabled]`.
- With -4293967296 as both budgets and period -1, the native sequence is
  a 1000-step refusal for player one's tap and a 10000-step start failure.
  The disabled standard rule produces no output. The chat handler is skipped
  while the script meter is exhausted. It stays enabled.

Before the change four Fledge checks failed. Narrowing the negative number
produced a 1000000 allowance. Both standard periods fell back to the old host.
A normal-budget control printed `chat handler` instead of `event handler`.

## Changes

match_setup applies the native minima to the signed 64-bit JSON values.
rule_scripts, project_budget and twin_tick preserve that width through the call.
Script.cpp countHook uses an int cast only in its diagnostic. project_guards
does the same. twin_sequence still checks the int list-index range before
narrowing. project_hooks clamps negative standard periods to zero before
conversion to uint32, and uses the EvSim label only in error messages.

Pinned interpreter, tests/fledge/modules/project_wide_limits_test.fdg, filter
`wide project limits`: 5/5 fixed and 5/5 float, including the additional
table-width safety check. The comparison covers the observable outcomes
above. The Fledge VM still charges its own operations and Lua uses bytecode
blocks, so this does not establish parity for near-threshold loops.

Fixed regressions, including imported tests, passed 3/3 with filter
`project budget`, 6/6 with `limits` in project_limits_test, 2/2 with
`project arity` and 4/4 with `twin sequence library`. The stage did not run
a full build or change CI. Next, rebuild the integrated standalone runner
and refresh catalog kits before checking the release configuration.
