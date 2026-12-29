# What the systems of a match asked C++ for

Branch `claude/project-thread-1rl4ex`, in `claude/project-thread-85kgdi` since 4966b8b56.

`engine/fledge/game/outside.fdg` had doors that stopped a match when they were reached. Ways over a navigation mesh, flying lanes, characters that units
see and hurt, and ships that come to a planet have their Fledge behind them now. What is still a door stops with its name; the list is
`grep pairs.stop engine/fledge/game/outside.fdg` (graphics card, soft ground, liquids, systems of the host).

Checked in a Linux container, x64: syntax of the C++ that includes them, `fledge check` of `nemi_game_fdg.fdg`; the tests of whole games came in the
stage after it (`fledge-world-match-faults.md`), which found and mended seven faults.
NOT RUN: float mode, other platforms, GPU, Studio tests.

Next: `fledge-world-saves.md`.
