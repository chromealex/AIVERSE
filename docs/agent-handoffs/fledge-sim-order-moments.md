# Player command cooldowns on rollback

Implementation 404c8435fc.
Branch `codex/nemi-dec29-port`, starting revision `a0b5dcdd2e`.
Last tracker 31.3% switched and 56.0% written.

In `engine/game/ScriptEngine.cpp` the first accepted command with a
cooldown allocates ScriptCooldowns on the player entities. The rows are
part of the World copied by Simulation::saveState and loadState in
`engine/sim/Simulation.cpp`. Standalone Fledge holds the ticks in
Scripts.ready outside crossing's pools. Restoring a pre-purchase moment
returned the gold but left the ten-tick wait active.

The in-memory moment now copies that matrix through crossing's existing
nested list routines and restores it in place. Save files and network
command formats are unchanged. This check covers command clocks, not the
rest of the user script state.

The pinned interpreter reproduced the failure on an empty row set.
The second player needs a living unit for the later purchase in the
shared snapshot test. With both pawns placed, twin_orders_test passed
4/4 in fixed and float modes. Tests replay the same purchase to the
same checksum and restore two distinct player clocks, both with and
without a registered user handler. Native moment tests passed 3/3 in
fixed mode. No full build or full suite. Next audit user script timers
and state tables under rollback.
