# Fledge, apps: stage 85, the command nemibuild

- `tools/nemibuild/fledge/command.fdg`: the words of the command line, where the game, the engine and the results are, MARKUP and the Agent
  Bridge, what a protected build does not go with, the check and the installation of tools, notices, and the targets one after another.
  `buildCommand` of `Platforms.h` calls it; `main` of `tools/nemibuild/main.cpp` (1313 lines, now 877) only answers what it asks.
- What is known of a build are texts under the names of the flags without dashes ("bridge origin"). C++ hears each with `set` and reads it
  from `Options::at`, `is`, `number` and `path`; there is no field to add for a new flag.
- `platforms.fdg` took over the report of sizes at the end of a target, the options of the bridge and of the scripts, and the run of
  `scripts.py`.
- `buildPlatform` stays for `tests/fledge/build_platforms.cpp`, which now runs the command too.

Compared outside of the tree with nemibuild of stage 84: 404 commands with stand-ins for cmake, gradle, xcodebuild, adb and the others: the 90
builds of stage 84, wrong and half words, all switches, migration, checks of tools, split packs, protection with all sources of keys, MARKUP
with and without a bridge, broken `game.json`, licenses, modules, numeric modes. Exit codes, commands and files are the same but for:
- `artifactBytes` of a web build counts the page alone, as the line "размер" does; before, `size-report.txt` was already in the folder;
- a `build` past 2147483647 in `game.json` becomes that number and not a negative one;
- `scripts.py` of a game runs after the notes on modules, not before them;
- the usage names `--protect`, which it had left out.

Not run: a real build for any platform with this stage, nemibuild on Windows and macOS (their hosts were only played on Linux).
Next: the content of the pack (`contentPack` in `main.cpp`), native plugins (`Plugins.cpp`), icons (`Branding.cpp`).
