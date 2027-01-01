# Fledge port, area sim: perks, orbs, summons, and faster calls

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-goals.md.

## Done

- `engine/fledge/perks.fdg`, `pickups.fdg`, `summons.fdg`, `whole_curve.fdg`: the rules of `Perks.h`, `BattleDeck.h`, `XpPickups.h`,
  `Summons.h` and the whole-number curve of `toolkit/Curves.h`. Types, functions and saves are as before.
- Frequent calls from C++ use `SmallMemory` in place of `ThreadMemory`, and `Room` in `InPlace.h` for rows that need no zeros.
- Division and angles of `Fixed` are 1.5 times as fast as in C++ (`real.fdg`).
- Liquid particles: roots and divisions several at once, the heat in the same walk as the drag. `Fixed` is 1.15 times as fast as the C++,
  `Float` within 5 %.
- Soft blocks: far points are ruled out several at once, 1.28 times as fast as the C++. The press of a foot: 1.1 times. PHYSIS: 1.05 to 1.4 times.
- The generated C is built with `-fno-trapping-math`: results are the same, and loops with choices become SIMD.

## Checked

- Old and new code with the same random input, both numbers: perks, orbs and summons 400 runs for each of two seeds, vehicles 45.7 million
  comparisons for each of two seeds, traffic, combat, characters, ground, liquids (2675 steps), soft blocks, goals, races, worlds of PHYSIS: 0 differ. Digests of the old code are in
  `tests/fledge/progression.cpp`.
- CTest: the tests of the area pass.
- Speeds are in `docs/fledge/sim.md`.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

The smaller rules of `engine/mechanics`; raise the compiler in `generated/VERSION` once the pull requests of chromealex/fledge are in.
