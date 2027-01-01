# Fledge port, area sim: cutscenes

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-walker.md.

## Done

- `time_domains.fdg`: clocks that run at a ratio of the world, slow motion that adds up, the exact rest of each step.
- `quick_events.fdg`: press, mash, hold and sequence with their windows and the options that make them easier.
- `scene_rules.fdg`, `scene_runs.fdg`: what a sound scene is, and the step of its runs with cues, waits, marks, keys, skips and checkpoints.
- `scene_file.fdg` reads the JSON of a library with `rule_files.fdg`, which the other readers of rules use next.
- `nemilib/mechanics/Cinematic{Time,Qte,Scene,Runner,Data}.h` keep their types and functions; `engine/mechanics/fledge/Cinema.{h,cpp}` is the way in.

## Checked

- Old and new C++ side by side on random and spoiled scenes, states, input and files: 645,000 lines with fixed point numbers and 127,000 with floating point ones,
  no difference. `tests/fledge/cinema.cpp` keeps digests of the old code (gcc and clang gave the same).
- In the engine (Linux, gcc, release): `fledge_cinema` and `library_action_bots` pass; `tools/layers/check_layers.py` is clean.
- Times in ns, old and new, for a scene of usual size: clocks of a step 1,537 and 947, step of the scenes 1,009 and 1,665, start 41 and 87, one key 56 and 92, check of a
  library 732 and 916, reading its file 15,500 and 20,900. The slower ones are in the list of `docs/fledge/sim.md` for the end of the move.

## Not run

`examples/native/libraries/ActionBotsConsumer.cpp` as a program, Metal, WebAssembly, MSVC, macOS, iOS, Android and the whole suite.

## Next

The readers of the other rule files (perks, vehicles, encounters, weapons, interactions, sports, ecology, blocks, last one standing) with one common way into C++.
