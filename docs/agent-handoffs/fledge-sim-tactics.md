# Fledge port, area sim: tactics

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-kits.md.

## Done

- `tactics_board.fdg` (boards, ways, lines of fire, cover, shots), `tactics_levels.fdg` (storeys), `tactics_turns.fdg` (fights by initiative
  and rounds of orders), `tactics_bot.fdg`, `tactics_files.fdg` (JSON). `engine/fledge/Tactics.{h,cpp}` and `TacticsFiles.cpp` have the
  types and functions that games call; the headers in `nemilib` only include them.
- Left in C++: plans of moves that can be taken back (`TacticsLevels.h`), saves (`TacticsPersistence.h`), settings (`TacticsConfigured.h`).
- Ways use a ring of lists for each cost instead of a heap. Equal ways give the same path as before.
- `tacticsMoveCost` gives 0 for a state that is not valid; before it did not look.
- `Call.h`: one small call made a thread count as inside of a call for good, and nothing after it gave memory back (32 KB for each search of
  ways in a check). Fixed for all areas; times of earlier stages that were taken with it are too high.

## Checked

- Old and new code with the same random boards, fights, orders and files, 32500 cases, wrong states among them. All the same, but for files
  with a number such as `00`, which JSON does not allow and Fledge refuses. Digests of the old code are in `tests/fledge/tactics.cpp`; gcc
  and clang give the same ones.
- Times are in `docs/fledge/sim.md`. Slower than before: the reading of files (two JSON readers in a row), the check of a state, the distance
  of two cells; mostly the way into Fledge.

- CTest (Release, gcc, Linux), all pass: `fledge_tactics`, `fledge_card_game`, `fledge_rule_kits`, `library_cards_turns`,
  `library_cards_turns_example`, `strategy_libraries`, `library_puzzles`, `nav_path_migration`. `nemi_headless` builds.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Colony with `power`, amounts and jobs of `libraries/fledge/gamerules`.
