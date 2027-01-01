# fledge-apps, stage 35: settings and files of a build

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-build-modules.md, target `6.0.0`.

`build_settings.fdg` (`BuildSettings.h`) and `build_files.fdg` (`BuildFiles.h`) of `apps/editor/fledge` read `packaging` and `graphics` of
game.json: size, ABIs, options of the web, a pack in parts, rules for files; also the sprite sheets of styles and the names of licenses.
Six headers of tools/nemibuild are deleted. `game_rows.fdg` is the part of build_modules.fdg that reads documents without a tree. File
patterns are in `engine/fledge/globs.fdg` once, for packs, builds and plugins; so `?` works in patterns of plugins too.

Old and new code on random game.json files, folders and styles: 351 008 comparisons, 0 differences in values and errors. 5000 files with
three rules take 0.44 ms, before 1.43 ms; a style of 400 sheets 0.24 ms, before 1.03 ms. Different on purpose: a tileset that cannot be
read no longer hides the atlases of the ones after it.

Run here, all pass: tests/fledge/editor_build_files.cpp by hand, the settings steps of the workflows build-size, web-shader-warmup and
web-exceptions, tests/build/build-size/run.sh, tests/webgpu/run.sh. Not run on this commit: the full build, nemi_tests, nemibuild on a
game, anything with Emscripten or on a Mac.

Next step: the report of a pack, toolchains, and operations of the editor.
