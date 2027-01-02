# Shared budgets for synchronous project hooks

Base 7c25bff45f, registration c020890c2a, implementation 9efe6fc7d9 and tests
7daec95b94. Latest shared progress was 31.4% switched and 59.1% written.

## Scope

The project command adapter already passes player, command id and the decoded
argument table and treats only a boolean false as refusal. The missing part was
the lifetime of the instruction allowance across calls. ScriptEngine.cpp enter
and runCommand maintain per-player balances and a separate scripts-phase
balance for one tick. Lua restores the previous meter after command dispatch.

Use `game/project_budget.Budget { remaining:n }` as a shared object for calls
drawing from one allowance. `game/twin_tick.project_results_limited(h,g,args,b)`
returns the same scalar tuple as project_results. `invoke_limited(h,g,b)` reads
h.project_args and returns the ordinary boolean. On synchronous reentry through
the shared project_state.Session, publish the caller balance before invoking
the inner hook and reload it afterwards. On return both the session's active
hook and budget references revert to their prior values. The previous default
of 100000 still applies to unmetered VM entry points.

Zero means that the next charge fails. Minus one identifies exhaustion without
relying on a message string supplied by the script. An exhausted budget skips
a further dispatch without logging again. Callers must check the balance before
treating an empty result as success. The separate dispatcher change handles
configuration, reset after tick changes and restore, player selection, and
diagnostic text.

The meter counts the existing deterministic Fledge VM operations, including
charged record slots and table ranges. Lua in Script.cpp charges blocks of
1000 Lua instructions, resetting its residual count at protectedCall entry.
Numeric cutoffs for short or borderline programs can differ. The checks below
establish isolation, reentry and exhaustion behavior, not identical bytecode costs.

## Checks

Built tests/fledge/compare/old_sums/project_budget.cpp using x86_64
nemi_livepatch_object_tests flags and libraries in place of its test main.
With commandBudget 1000, the 10000-iteration command logged one failure for
player 1. The next command from player 1 was silent. Player 2 printed 2,
the regular callback printed tick 0, and player 1 printed 1 on tick 1.
The Fledge test used the corresponding callbacks and the same sequence of
budget objects, resetting the first player's allowance explicitly on tick 1.

Pinned interpreter, tests/fledge/modules/project_budget_test.fdg, filter
`project budget`: 3/3 fixed and 3/3 float. Also covered sharing one meter in
a nested call, isolating a different meter, exhausting a range and raising a
script error with identical text to a VM limit. The initial focused regression
staging omitted twin_loop_fixture.fdg, causing FDG0005 in twin_sequence_test.
After staging the fixture the fixed regressions passed 4/4 for
`twin sequence library`, 6/6 for `twin loops`, 1/1 for `nested project calls`.
Next, exercise integrated command dispatch and per-tick reset in the host.
