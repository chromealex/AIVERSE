# Named orders and filters in standalone projects

Plan 55c25520c7, implementation e14c65b65b. Base 8050f5cfe8 including regenerated map exports. Progress 31.4% switched and 59.8% written.

## Scope

The generator supports --twin-script-command and --twin-filter independently of a direct command number. Both bodies are read-only decisions over the tick state, command words and name. No extra saved field. The installer declares the filter through project_modules, before twin validation. The script callback returns the decision through order_accept. The compiled and interpreted functions use the same source. Existing C/C++ bindings are unchanged.

Compared NativeLua.cpp scriptCommand and filterCommand defaults, GameCore built-in filtering and ScriptEngine.cpp cost checks. Invalid word indices set script_error. Compiled predicates can continue evaluating with zero until returning, so guard indices. Mutable command edits and arbitrary state-writing handlers still need a custom installer.

## Verification

- 16 generator tests passed after a temporary Git fixture failed during storage pressure. Five real interpreter installer tests passed on rerun after an initial run exited without diagnostics. Three CTests passed including the interpreted commands and twins suites. The new Clockwork fixture covers rejected, charged and unaffordable purchases, edited handlers, fresh restore, static fallback and independent counters.
- Release deterministic arm64 headless built with the pinned compiler. Linked a local Pulse fixture into the 257968fad3 C++ host. For ticks i from 0 to 1199 submit kCmdScript with seq i+1, player 1+i%2, param 0 and args [i%3]. Allow player 1 and accept buy with one argument equal to 1 and no selected units. Gold starts at 10000 and each purchase costs 10. C++ ended at 8000 and 10000, checksum daff6df5bd9ed4ce. Compiled Fledge verified the same 60 checkpoints.
- The interpreted fixture includes an additional script edit. The staging run rejected a relative project reference with data files changed. Recorded again with a stable project location, verified both balances and regenerated the edit-specific checkpoints. The Release executable verified all 60. No check was disabled.
- Seed 5, one worker, rotating 40 measured runs per variant after warm-up including startup. Medians were 17.97 ms C++, 9.23 ms compiled and 11.01 ms interpreted. No other platform or workload claim.

Next cover standalone projects with multiple generated installers. Keep mixed native hosts until all required callbacks, state and protected content checks have equivalent coverage.
