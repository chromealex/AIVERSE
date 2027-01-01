# Fledge port, area sim: puzzles

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-animation.md.

## Done

- The package `libraries/fledge/puzzles` moved into the engine and took over what the C++ headers did: `puzzles.fdg` and `puzzle_*.fdg`
  (match-3, flood, pipes, 15-puzzle, sliding blocks, packing, numbers, sokoban, machine), new are `puzzle_bot.fdg` and `puzzle_levels.fdg`
  (levels from JSON, whether a level can be solved).
- `engine/fledge/Puzzles.{h,cpp}` and `PuzzleLevels.cpp` have the types and functions that games call. The headers in `nemilib` only
  include them. `PuzzlePersistence.h` stays with the C++ `Archive`.
- The history of sokoban (undo, redo) is still in `Puzzles.cpp`.
- Gone from the headers, because nothing called them: `match3Resolve`, `match3Adjacent`, `match3Hole`, `puzzleManhattan`,
  `puzzleValidBudget`, `puzzleTilesBlank` and other helpers of the solvers. `detail_csp::propagate` is `puzzleCspNarrow` now.
- A number such as `5.0` in a level counts as a whole one now.

## Checked

- Old and new code with the same random levels, 400 for each of the 9 kinds, with solvers, hints, bots and moves: results, counts of nodes
  and random numbers are the same. Digests of the old code are in `tests/fledge/puzzles.cpp`.
- Times are in `docs/fledge/sim.md`: solvers take 5 to 70 % of what they took. Single moves are up to 0.1 us slower, or 0.3 us for
  packing: the way into Fledge, which gets shorter with the next compiler.

CTest on Linux with gcc: `fledge_puzzles`, `strategy_libraries`, `library_puzzles`, `library_puzzles_example` and `softlock_mcp` pass; `nemi_headless` builds.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Cards, turns, runs, rhythm and factories on `libraries/fledge/gamerules`.
