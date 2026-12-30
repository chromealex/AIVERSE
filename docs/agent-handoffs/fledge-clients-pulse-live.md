# Live Pulse twin changes, replay and restore

Implementation 6858ef962b.

Base `45a2030718`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the live data owner in `engine/game/Native.cpp:201–240` and
the edit, refusal, replay, save and error scenarios of
`tests/livepatch/lua_twin.cpp:109–196`. The two actual Lua sources
in `tests/livepatch/twins` run against the test project at
`tests/fledge/pulse`. Its small map has two mushroom seats. The period
and amount match the native test (7 ticks and 1.5, or 98,304 Q16).

`tests/tools/fledge_headless_pulse.py --live` stages the project-specific
installer, both source files and `tests/fledge/pulse/live_test.fdg`.
For each compiled version the test picks the opposite twin. Before the
edit at tick 40 the module has run six pulses. The next 200 steps must
add 29 pulses at the edited rate. Changing the active source marks the
full checksum while leaving the world checksum unchanged at the boundary.

Other cases verify refusal without record or checksum changes, rollback
in both directions, reapplication, injecting recorded edit commands into
an independent match, loading an active twin into a fresh match, and
switching back to static logic. The original frozen global example
attempts a write every fifth tick. The two games should see four errors
and 16 successful increments over 20 ticks.

An additional review at `30fef9b20d` compared both generated
`tests/livepatch/generated/{,v2/}PulseModule.cpp` implementations.
The compiled tick expects cfg.period and cfg.amount to be present
and divides by the period. A command hook can delete or zero those
values after setup. The project installer now registers a `can_tick`
check with the existing owner for a positive period and a nonnegative
amount. Invalid state records a hook error and skips the unsafe tick.
An attempted switch to static is refused without a new record. The
counter itself uses the generated operator[] convention, starting
from zero if a hook removed it, only on the next scheduled pulse.
The arithmetic uses the same explicit 64-bit wrapping as the imported
integer operations.

The new tests assign command 35001 to Pulse in the staged rules and
inject a player order. They exercise a missing or zero period, a missing
amount, refusal of static, repair via native:pulse, and deletion of the
counter between pulses.

Ran `python3 -B tests/tools/fledge_headless_pulse.py --live` with the
pinned interpreter. All four combinations of fixed/float and Pulse
v1/v2 passed 4/4 each initially and 6/6 each after the command tests
and owner checks. No native build or original Lua VM execution here.
Next run the native `livepatch_lua_twin` and `mods_logic` tests alongside
this suite during integration.
