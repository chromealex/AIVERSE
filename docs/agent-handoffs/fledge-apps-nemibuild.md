# fledge-apps, stage 94: what a build takes, options that come from the game

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-buildings.md, target `6.0.0`.

- `tools/nemibuild/fledge/game_sources.fdg`: the sources of the engine for an export (iOS, Android, Windows without a compiler), the
  content beside a game. The tests read the list of paths from it: `tests/build/exported_sources.py`.
- `tools/nemibuild/fledge/game_options.fdg`: options of CMake for the parts of the engine, graphics of the web, the pack and protection,
  the page that asks for a key, the file for a server of keys, `--version`.
- C++ keeps in `tools/nemibuild/main.cpp`: the pack and its digest, bytes of keys, audio, licenses, migration, paths, memory. It was
  837 lines, now 619.

Checks (Linux container, GCC, -O3): the command before and after on 4 demos for linux, windows, web and android, random settings of
protection, pack, sizes, graphics and numbers, with stand-ins for the compilers. Lines of commands, texts and all files of the results
are equal in 50 of 50 runs; keys are random, so their bytes were taken out. `tests/fledge/build_platforms.cpp` passes. It had two
checks that failed since stage 85: they asked C++ for texts of plugins that are in Fledge by now.

Not run: real builds of a game, macOS and iOS, the tests of `tests/build` and `tests/libraries` that read the list.

Next step: the pack of a game (`contentPack` in `main.cpp`), then `tools/atlas`, `tools/models`.
