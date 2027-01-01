# Fledge port, area sim: devices, worlds of blocks, last one standing, secrets, races, files of LIQUA and destruction

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-rules.md.

## Done

- Devices: `beacons.fdg` (adverts), `beacon_files.fdg` (profiles, frames, envelopes; through `RuleRows` like other rule files), `beacon_rooms.fdg` (who is in which room).
- Worlds of blocks: `voxel_maker.fdg`, `voxel_light.fdg`, `voxel_faces.fdg`, `voxel_files.fdg`, `voxel_ticks.fdg`, `voxel_ways.fdg`, all behind `engine/toolkit/fledge/Voxels.h`. The world
  of pieces stays in C++ and is asked through callbacks.
- Last one standing: `last_field.fdg`, `last_table.fdg`, `engine/mechanics/fledge/LastStanding.cpp`.
- Hidden zones and decisions made at once: `secret_rules.fdg`, `engine/mechanics/fledge/Secrets.h`. The seals use `digests` of Fledge.
- Races from the start to the results: `race_session.fdg`, `engine/mechanics/fledge/RaceSession.h`; checkpoints and drivers were there already.
- `RuleFile::PerkStat` reads one stat by name or number for `progression.stat` of the scripts.
- Files of LIQUA and of destruction, read and written back: `liquid_file.fdg`, `wreck_file.fdg`. New for that: `RuleRow::written(RuleFile)` and `rule_reader.write`, the way back
  from numbers to a file.
- The library `libraries/fledge/beacons` is gone: the engine has the same code in `engine/fledge`.

## Checked

- Old and new C++ side by side on random cases, equal bit for bit: devices 243,000; blocks 9,480 worlds with fixed point numbers and 1,080 with floating point ones; last one
  standing 36,000 matches with each kind of number; secrets 30,000 rounds; races 4,600 and 4,000; LIQUA 84,000 files; destruction
  40,000. The digests of `tests/fledge/{devices,voxels,last_standing,hidden_zones,race_session,liquid_files,wreck_files}.cpp`
  come from the old code; gcc and clang gave the same.
- Built in the engine with GCC on Linux (762 steps: the Fledge library, the game, the voxel game, the project checks of native sources, the editor files that use the readers) and
  32 of 32 tests passed: the Fledge tests of this work, libraries (devices, blocks, last one standing, vehicles, progression, bots, encounters, policies), LIQUA, destruction.
- Times and known differences: `docs/fledge/sim.md`.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

Worlds that turn back (`portals-rewind`), glyphs, parallax, time lines, treaties and traffic routes, then the rest of PHYSIS.
