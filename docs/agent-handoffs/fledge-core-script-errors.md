# Script error totals in standalone matches

Base 8ab01e5555. Registration 6ef051e4e0, implementation cedde8c8b8,
tests 91561f986a. Shared progress measurement 31.4% switched, 59.1% written.

## Native comparison

`engine/game/ScriptEngine.cpp` increments `errors_` in `Impl::logLine` before
eviction and before calling the listener. `engine/fledge/game/rule_scripts.fdg`
keeps the equivalent `Scripts.errors` on the script host. Neither the counter
nor the missing-command diagnostic flag enters a save, rollback image or hash.
Ordinary lines leave the count unchanged. Runtime failures recorded through
`mistake` and `_say` count on every occurrence. Explicit `wrong` retains its
existing one-off diagnostic behavior within the retained log.

Like `runCommand`, validate commands before reporting a missing Lua function.
One missing-command warning covers all such commands for this engine, including
after rollback. A declined native command is silent. Like `callGlobal`, a
missing named global uses the saved disabled-function set. Restoring eligibility
allows another failure with identical text to be reported.

## Checks

Build `tests/fledge/compare/old_sums/script_errors.cpp` with the flags and
libraries of nemi_livepatch_object_tests in place of its test main. The native
x86_64 GameCore printed `5 5 501`. The two failed attempts at one command
counted twice. Two missing handlers counted once. A failed named guard counted
once before rollback and once after it. Logging 501 ordinary messages evicted
the first errors. The listener saw the updated count and restoring the snapshot
restored the original checksum. The Fledge test checks these same observations
and also reloads serialized bytes into the same host.

The first fixture failed in both implementations because a command named an
undeclared native module. Declaring it alone also failed Fledge registry
validation. Both fixtures now register the refusing module explicitly.

Pinned Fledge interpreter results in tests/fledge/modules:

- script_errors_test.fdg, filter `script error totals`, 2/2 fixed and 2/2 float.
- project_guards_test.fdg, filter `project `, 5/5 fixed including imports.
- headless_script_log_test.fdg, filter `headless script log`, 2/2 fixed.
- script_flush_test.fdg, filter `script flush`, 4/4 fixed.

Next, use the lifetime counter in playtest and restore instead of scanning the
retained log. These consumers are separate integration work. No full build or
whole-file Ready claim for ScriptEngine.
