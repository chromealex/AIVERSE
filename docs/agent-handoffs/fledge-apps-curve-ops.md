# Fledge, apps: stage 66, curves of difficulty

- `apps/editor/fledge/curve_ops.fdg` holds the eight `balance_curve_*` operations: templates of curves and players, checks of a
  specification, combinations of settings, saving with a version, experiments, the study of a campaign and the choice of a preset for one
  player. `BalanceCurveOps.h` and `BalanceProfileOps.h` are gone.
- An operation may ask the host more than once: `ask` steps follow each other, and `answers` of `ops.fdg` has what came back. A script gets a
  document as `{"file": JSON}`: the host writes it to a private file and deletes that afterwards.
- `BalanceOps.cpp` keeps what needs the simulation and `nemilib`: `balanceTrial` (two matches with the seats swapped) and `balanceAdvice`
  (`adviseDifficulty`). `tools/balance/curve.py` and `study.py` stay as they are.
- `nearest` moved to `engine/fledge/amounts.fdg`.

Compared outside of the tree with the C++ from before on copies of one game: 3100 random calls in a row, with wrong numbers and names, saved
curves and running experiments, give the same answers, refusals, `game.json`, notes, schemas and texts. The request that names the plan of a
server is the same too. Times are the same (preview 35.5 ms before and 33.9 ms now, nearly all of it Python); `balance_curve_catalog` takes
0.10 ms and 0.05 before, `balance_curve_get` 0.06 ms and 0.01.

`tests/fledge/editor_ops.cpp` checks the steps of these operations; built by hand, it passes.

Not run: the full build, the Studio application, Windows, macOS.
