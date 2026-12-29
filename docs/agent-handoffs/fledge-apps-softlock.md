# fledge-apps, stage 42: can the player of a map get stuck

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-build-report.md, target `6.0.0`.

`engine/fledge/softlock.fdg` is the whole proof of `engine/playtest/SoftlockCheck.cpp`, which only passes the map there and the answer back.
A situation is a row of whole numbers instead of a text of its bytes, all in one list with a hash table; the steps of a cell are asked
for by a call back, so a map needs no table of them.

Old and new code (Linux container, GCC, -O2): 20 000 random small maps, also wrong ones and with a small budget, and 100 maps of 24 by
16 cells: 0 differences in verdicts, ways, cells, variables and counts of situations. Time: 425 -> 358 ms and 7.2 -> 6.7 ms.
`tests/softlock_check_test.cpp` by hand: 20 000 maps against its own simple search, passes.

Not run on this commit: the full build, nemi_tests, `engine/game/SoftlockMap.cpp` on a real map.

Next step: small calls that are slower than the C++ before, then `PlaytestReport`.
