# Fledge port, area sim: rules from files

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-cinema.md.

## Done

- 34 readers of rules are in Fledge: perks, places of summons and decks (`rule_perks.fdg`), vehicles, surfaces, tracks and races (`rule_cars.fdg`), blows, statuses, attacks,
  bosses, their schedule, mobs and weapons (`rule_fights.fdg`), things to carry, push, open and break (`rule_things.fdg`), goals, ball games, senses, stories and the last one
  standing (`rule_games.fdg`), animals, blocks, their worlds and steps, gear and regions that stay awake (`rule_worlds.fdg`).
- One way for all: `nemi_fdg_rules_read` checks a file and gives one row of numbers in the order of reading (`rule_rows.fdg`, `rule_reader.fdg`).
  `RuleRows` in `engine/data/fledge/RuleRows.h` takes them from the front into the structs. `INT64_MIN` means "left out, keep what is there"; a reader where any number
  is a value (stories, the seed of a world) takes it with `next()`.
- The `*Data.h` files keep their functions. What asks the C++ for more stays there: tables that a name is looked up in, tracks and lines of races, the last check of the whole.
- Nine more readers in the same way: behaviour plans, profiles, weights, samples, paces and places (`rule_minds.fdg`), stories with scenes and layers of prestige
  (`rule_tales.fdg`).
- `SettlementJson.h` had no user left and is gone.

## Checked

- Old and new C++ side by side on examples with every key, spoilt in 0 to 4 places: 1,334,000 files with fixed point numbers and 1,044,000 with floating point ones.
  The verdict and all that was read are the same, and so is the text for one fault. With several faults another one may be named (about 1 in 500).
- Plans, stories and prestige: 480,000 files with fixed point numbers and 400,000 with floating point ones, verdict and values equal.
- `tests/fledge/rules.cpp` keeps digests of the old code for 400 files of each reader (gcc and clang gave the same), `tests/fledge/rule_minds.cpp` those of the plans and stories.
- Built in the engine with GCC on Linux (762 steps: the Fledge library, the game, the voxel game, the project checks of native sources, the editor files that use the readers) and
  32 of 32 tests passed: the Fledge tests of this work, libraries (devices, blocks, last one standing, vehicles, progression, bots, encounters, policies), LIQUA, destruction.
- Times: list in `docs/fledge/sim.md`. Small files cost about 0.15 microseconds more, large ones up to 1.8 times as much, once at the start of a game.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Profiles of devices with the same `RuleRows`, worlds of blocks; then races, secrets, the rules of the last one standing.
