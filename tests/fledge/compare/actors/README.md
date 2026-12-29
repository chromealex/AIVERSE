# The C++ before, against Fledge

Programs that play random matches of people with the C++ that was (commit `f1d8e34c1`, the last one where `engine/actor` and `engine/world` were C++) and
the same matches with `engine/fledge`. The records in `tests/fledge/modules/actor_matches.txt` and `actor_keepers.txt` came out of them. Not a part of the
build: use them when `engine/fledge/game/actor*.fdg` or `engine/fledge/world_*.fdg` change on purpose or a doubt comes up. They go when the port is over.

The old side has to be built once: `git worktree add "$OLD" f1d8e34c1`, a build of it with cmake and gcc (Release), then `LIBS` = a folder with its `libnemi_*.a`
and, in `LIBS/game`, the object files of `engine/game` (GameCore and its neighbours are no library). Then `run.sh build`, see the top of `run.sh`.

- `matches.cpp` writes a record: rules, map, keys, and after each tick the checksum (`S`), of regions (`G`), of saves (`F`, with bytes changed on purpose).
  Kinds 0-15 are `enum Kind`. Settings: `BOTS=1`, `LOCO=1` (ways of moving), `REGIONS=1`, `SAVES=1`, `PIECES=1` (a world in pieces), `HANDS=1` (cars between
  regions), `FROM` (first seed), `TICKS`, `SHOW=n` (all bytes of match n; the Fledge side takes n as its second argument and prints the same lines, so `diff`
  names the field).
- `lasting_matches.cpp` does so with `ActorPersistentSession`: new generations (`J c`), returns (`J r`), the digest of the folder (`E`); `ASYNC=1` writes on a
  thread. `J x 0`: the C++ stopped as somebody drives a car with a type, which it never could save. Kind 14, a race, it cannot begin for the same reason.
- `ledgers.cpp`, `ledgers.fdg`, `ledgers.py`: folders of worlds with nothing but the ledger, opened by the other side too, with damaged files, retention, copies.

    run.sh matches "BOTS=1 LOCO=1 SAVES=1" 20 0 1 4 7
    run.sh lasting "TICKS=60 ASYNC=1" 20 0 4 7 15
    run.sh ledgers 0 200
