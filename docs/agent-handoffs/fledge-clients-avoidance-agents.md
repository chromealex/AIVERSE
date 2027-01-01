# Per-match avoidance rows

Implementation e47599ccb8.
Base `bb5934aa92`. Last integration measurement from
`python3 tools/fledge/progress.py` was 31.3% switched and 56.0% written.

Compared the agent construction and solve loop in
`d5df4972c4^:engine/game/Avoidance.cpp` with
`engine/fledge/game/avoidance.fdg`. The native vector stores each
mobile row by value, with goal and arrival defaulting to -1. The Fledge
translation allocated a row and then cloned it. The game now retains a
pool of independent rows on `game_core.CoreScratch`. The active list,
entity indices, yield requests, vehicles and batch arrays are cleared
and filled in native order. Reused rows reset every field. Serial
neighbour buffers belong to this game, parallel ranges get their own
buffers, and pipelined jobs retain independent bodies and tables.

Pinned `fledge check` passed on
`tests/fledge/modules/avoidance_scratch_test.fdg`.
`fledge test --interpret --filter "avoidance scratch"` passed 5/5 fixed
and 5/5 float, including 2→1→0→2 agents across restore, stale flow
goals, movement with and without a neighbour, serial and pipelined solves,
and the existing independent-world and checksum checks.

The integration agent ran the seed 2 bot probe on
`tests/checksums/games/lua_lab`. All eight sampled checksums through tick
600 matched. The tick 0–500 RSS increase fluctuated from 22,592 KiB in
the preceding pass to 26,960 KiB (1,085,408 to 1,112,368). Across 5,000
ticks the sum of peak RSS increases measured by `getrusage` around the
movement system fell from 437,552 to 363,040 KiB (17.0%). This measures
increases in the process high-water mark during movement, not a count of
allocations. The long-match memory issue remains open. Next inspect
the per-solve flattening in `game/outside.fdg` and repeat the same probe.
No native build or long soak here.
