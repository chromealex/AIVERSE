# Fledge, Studio and tools, stage 86: native plugins of a build

Before: `docs/agent-handoffs/fledge-apps-command.md`.

- `tools/nemibuild/fledge/plugin_files.fdg` (new) finds the plugins of a game, takes their settings for the platform, copies sources, headers,
  Java, scripts of the page and libraries, writes `plugins.cmake` and `plugin-notices.txt`. `build_plugins.fdg` (what plugin.json means) moved
  there from the editor library. `platforms.fdg` and `command.fdg` call it; nine questions to `main.cpp` are gone.
- Deleted: `tools/nemibuild/Plugins.{h,cpp}`, `apps/editor/fledge/BuildPlugins.{h,cpp}` and ten exports of the editor library.
  `tools/nemibuild/fledge/PluginFiles.{h,cpp}` is only for tests.
- Comments in `game.json` and `plugin.json` still work: `plugin_text.fdg` of the engine is linked into the library of the tool.

## Checked (Linux)

- 30000 random games (every plugin of the repository, own ones, settings per platform, comments, all six platforms) with the C++ before and
  this in one program: same files, texts, notes and mistakes. 0.21 ms a game against 0.29 ms. The text about a broken plugin.json differs: it
  names line and column now.
- 470 commands of `nemibuild` with stand-ins for the compilers against stage 85, 66 of them new with plugins: same files, commands and exit
  codes. The log names each plugin once per target and not twice.
- `tests/fledge/build_plugins.cpp`, `tests/tests_services_build.inc` (in a small program of its own, 64 checks), `tests/notices/notices_test.py`
  and the tests in `build_plugins.fdg`, `plugin_files.fdg`, `platforms.fdg`, `command.fdg` pass.
- `tests_services_build.inc` still looked for a line that stage 85 had changed in `main.cpp`; repaired here.

Not run: the whole `nemi_tests` with this stage, real builds for any platform, macOS, Windows.

Next: the content of the pack (`contentPack` in `main.cpp`), icons (`Branding.cpp`), `FileRules.cpp`.
