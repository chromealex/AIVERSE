# fledge-apps, stage 33: native plugins in a build

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-audio-bank.md, target `6.0.0`.

`apps/editor/fledge/build_plugins.fdg` (`BuildPlugins.h`) reads what plugin.json and game.json ask for: names, voice and camera, the
values of `${key}`, SDK files, notices, plugins.cmake with Info.plist, the Gradle parts, the Podfile and the tags of the web page.
`tools/nemibuild/Plugins.cpp` finds and copies files and reads variables of the environment. `PluginJson` and the values for one platform
stay with engine/platform.

Old and new code on the plugins of the repository (all but steam, which needs its SDK) and on random plugins and games, with every file
that they write: 4512 runs, 0 differences. One run takes 1.7 ms, 0.05 ms more than before, nearly all of it for files. A warning about a
missing value of `runtime` is printed once now, not twice.

Checks: tests/fledge/editor_build_plugins.cpp (built by hand) and `fledge test` of the module pass. Not run on this commit: the full
build, nemi_tests, and nemibuild on a game.

Next step: other rules of tools/nemibuild and operations of the editor.
