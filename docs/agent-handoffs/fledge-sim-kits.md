# Fledge port, area sim: turns, cards, factories, rhythm, runs

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-puzzles.md.

## Done

- Five modules of `libraries/fledge/gamerules` moved into the engine and took over what the C++ headers did: `turn_order.fdg`,
  `card_stack.fdg`, `factory.fdg`, `rhythm.fdg`, `room_run.fdg`. Left in the package: power, amounts, goals, jobs.
- New: `card_game.fdg` (setup, legal actions, steps, views), `card_library.fdg` (faults, JSON files), `card_bot.fdg`.
- `json_fields.fdg` has the checks of fields of JSON files; `puzzle_levels.fdg` uses it too. `RandomCall.h` has the caller's random numbers.
- `engine/fledge/RuleKits.{h,cpp}`, `CardGame.{h,cpp}` and `CardLibrary.cpp` have the types and functions that games call. The headers in
  `nemilib` only include them. Saves and settings (`strategy/Persistence.h`, `CardGamePersistence.h`, `CardGameConfigured.h`) stay C++.
- A library file with a number such as `00` is refused now; JSON does not allow it.

## Checked

- Old and new code with the same random games: 7500 of the kits, 300 card games, 75 games of the bot, 300 libraries, 300 files, wrong
  states among them. All the same, but for the two files with `00`. Digests of the old code are in `tests/fledge/rule_kits.cpp` and
  `card_game.cpp`; gcc and clang give the same ones.
- Times are in `docs/fledge/sim.md`. Slower than before: reading a library file (15 us instead of 6.7), faults of a library, the game of a
  view, the value of a game (0.25 us instead of 0.09), begin and check of rhythm: mostly the way into Fledge.

CTest on Linux with gcc: `fledge_rule_kits`, `fledge_card_game`, `fledge_puzzles`, `library_cards_turns`, `library_cards_turns_example`,
`library_puzzles`, `strategy_libraries` and `nemi_library_tests` pass; `nemi_headless` builds.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Tactics and colony, with power, amounts and jobs of `gamerules`.
