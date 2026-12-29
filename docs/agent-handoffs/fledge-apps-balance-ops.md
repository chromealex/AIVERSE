# Fledge, apps: stage 65, balance of games

- `apps/editor/fledge/balance_ops.fdg` holds `balance_batch`, `balance_duel`, `balance_matrix` and `balance_stats`: the arena, equal cost,
  the counting of wins and losses, ranks, numbers of types and the sentences of the answers.
- Fights and matches stay with the simulation. A new step `ask` of `ops.fdg` names what the host has to run, and the operation is called again
  with the answers in `around["got"]`. `BalanceOps.cpp` runs them (`balanceFights`, `balanceMatches`), tells the types of the open game and
  keeps the trials of the difficulty curve.
- `short` of `engine/fledge/amounts.fdg` with 0 digits no longer cuts the zeros of whole tens.

Compared outside of the tree with the C++ from before on 35 templates and 2 test games: about 640 calls with fights and matches, all answers
the same to the byte (`voxel_sandbox` has no types and does not open here, as before). Times in all: matches 14.63 s before and 14.70 s now,
matrices 11.71 and 11.66, duels 8.18 and 8.06, numbers of types 38.9 ms and 33.7 ms.

`tests/fledge/editor_ops.cpp` checks the request for fights, the counting and refusals; built by hand, it passes.

Not run: the full build, `tests/native_simulation_checks_mcp.py`, the Studio application, Windows, macOS.
