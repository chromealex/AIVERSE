# Separate C++ registries for the standard demo and game modules

Base 55507d4489, plan b25f828919, selector and regression cases 09aca24df8.
engine/game/native/Directory.cmake can take a native source directory outside
the loaded game. The generic project_modules.fdg registry already supplies
the sixteen corresponding factories. Select it only after matching the
entire factory fingerprint, the generic allowlist in headless_data.py and
the single module declaration in the game's composed data. Keep the
separate CMake factory guard and project data guard. No local native tree,
installer override, typed Income, BW controller or planet binding is
admitted by this extension.

## Selection and execution

The new exercise_detached in tests/tools/fledge_headless_copies.py initially
failed for campaign-encounter (OFF). In a shared cache all 16 selected ON in
fixed and float, passed both build guards and rejected the previous example's
registration. A same-time change of a copied Gather header failed the guard.
A local native directory also rejected standalone selection.

The first candidate native executable only contained genre registrations.
Discarded measurements from x86_64 executables. Relinked the original
257968fad3 arm64 Release headless objects with the combined registry and
16 matching factory sources checked against their original contents, using
the cached compiler flags and NEMI_NUMERIC_FLOAT=1 for float.

For the selector change compared the generic standalone binaries from
the integrated tree at 2c2e86c14b against those references. Used copies of PROJECTS without the
native directory. fledge_headless_examples.check verified both modes for
all 16 original games including save bytes, bot state, reciprocal loads
and restore. headless_speed.measure and compare used seed 1, zero workers,
120 simulated seconds, warmup and eight alternating pairs. Idle finishes
after 31 game seconds, sometimes below the 1 ms timer resolution. Extending
only the victory clock did not prevent that. For its timing only, set the
resource goal to 5000 and survive time to 600, and ran 480 seconds.
All 32 step and loop checks passed. Median loop milliseconds in test order:

| Project | Fixed C++ / Fledge | Float C++ / Fledge |
| --- | --- | --- |
| campaign-encounter | 8 / 5 | 8 / 5 |
| fog-memory | 14 / 8 | 14 / 8 |
| order-upgrade | 4 / 2 | 4 / 2 |
| selection-targeting | 5 / 3 | 5 / 3 |
| action-rpg | 3 / 2 | 3 / 2 |
| city-builder | 53 / 22 | 52 / 21 |
| colony | 53 / 23 | 50 / 22 |
| idle (extended) | 12 / 5 | 12 / 5.5 |
| moba | 15 / 7 | 14 / 7 |
| survival | 6 / 4 | 6 / 4 |
| survivors | 3 / 2 | 3 / 2 |
| tower-defense | 10 / 4 | 10 / 4 |
| mechanics520 | 8 / 5 | 7 / 5 |
| universal_ai | 11 / 8 | 11 / 9 |
| universal_ai_director | 8 / 6 | 8 / 6 |
| universal_ai_gather | 29.5 / 19 | 29 / 19 |

## Integration

With replica, forest harvest and map hydration together, the initial
50-module JIT run failed the authored IMPRINT deposit in both modes.
The 47-module baseline passed 526/526 and both interpreters passed.
After 6291c5d11d the complete 538 tests passed in all four runs. See
fledge-world-process-hydration.md for details. Release fixed matched
108/108 checksums, 32/32 selected CTests passed and Income took 16 to
8 ms over 11,000 ticks. Float project hooks passed. Next address the
remaining native-only host requirements before dropping the legacy CLI.
Unrecognized C++ extensions and protected hosts still need that CLI.
