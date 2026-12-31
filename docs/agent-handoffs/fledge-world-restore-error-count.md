# Cumulative script errors during restore verification

Base 8ab01e5555 plus the script error counter from cedde8c8b8.
Implementation and regression tests ae386f59a0. Last coordinated
progress.py reading 31.4% switched and 59.1% written.

ScriptEngine.cpp logLine increments the engine error counter independently
of its rolling 501-entry log. Script.h errorCount returns that total.
apps/headless/main.cpp checks it on the target of every restore pass after
checksum, command and bot comparisons. It checks the original simulation
again at match completion. game/headless_restore.fdg now tests the same
cumulative count in constant time at both existing call sites.

## Checks

Ran the native arm64 host with a two-hall fixture, seed 1, workers 0,
one second, quiet, one verification tick. A second tick handler logged
501 ordinary messages after the failing handler. Both regular and COW
snapshots gave identical outcomes.

* Error at tick 0 returned 1 and Restore FAILED (snapshot): script errors.
* Error at tick 2 returned 1 after all three Restore OK messages with
  restore verification encountered script errors on stderr.
* No error during the match returned 0 after all three checks with native
  checksum d11e9dbe71049cf8. The same six passes on triggerlab had the same
  status and diagnostic ordering, with healthy checksum 2144424dfb26421f.

Against the pre-change owner from 8ab01e5555 the new deterministic CLI
test failed at the first rejection assertion while the healthy case passed.
Fledge 7e23e18aa9 ran headless_restore_log and headless_restore after
the change. All 6 tests passed in both numeric modes. The new tests check
status and diagnostics including completion for both snapshot policies.
No change to the archive, simulation, playtest entry or Ready list.
