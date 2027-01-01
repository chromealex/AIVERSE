# Standalone project instruction budgets

Base 7c25bff45f. Implementation ff9b848c54 with 7f24c3a852 and 0697293915.
Reference 257968fad3, ScriptEngine::enter, runCommand, callHandler and
hookCall plus Script.cpp countHook.

Project callbacks share scriptBudget for the tick. A command and hooks it
calls spend the issuing player's commandBudget. Both settings take the
native defaults and floors. Exhaustion skips further attempts silently for
the rest of that tick. A command can retry on a new tick. The failing event
handler is disabled and the ones skipped remain enabled. Neither account
is in the save or checksum. Loading or rewinding invalidates the tick stamp.
The engine's standard dispatch keeps its separate VM guard.

Fledge counts VM operations. Lua counts blocks of bytecode. The exact
cutoff for a borderline script can differ. These tests establish the
accounting rules and observable behavior for the tested workloads only.

Before this change the second scenario of tests/tools/fledge_project_orders.py
failed at tick 20 because player one's expensive command completed and a
second same-tick attempt also ran. After the change both programs agreed
on trace contents and checksums for ticks 20, 40 and 60 of both scenarios.
The macOS arm64 Release median of eleven alternating replay pairs was
20.82 to 8.47 ms for ordinary commands and 20.46 to 8.71 ms for the
budget case. A separate start handler with 100000 loop iterations and
scriptBudget 10000 produced identical diagnostics, no tick-zero dispatch,
two subsequent dispatch messages and checksum 43f4e09e68a0d94a. A run
with 1200 log lines matched 8730e6514bfd8b80 and took 132.51 to 58.39 ms.

The three project_limits tests passed directly in fixed and float modes.
The module runner passed project_limits, project_budget, script_dispatch,
project_guards, project_arity, project_callbacks, script_errors,
script_cooldowns and headless_cli. The combined Release runner passed
27/27 CTests in 211.60 seconds and all 108 native checksum comparisons.

Progress remains 31.4% switched and 59.1% written. Next compare near-limit
scripts before widening automatic selection. Keep the compatibility host for
projects that still depend on native extensions or protected content.
