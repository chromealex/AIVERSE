# fledge-apps, stage 34: parts of the engine in a build

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-build-plugins.md, target `6.0.0`.

`apps/editor/fledge/build_modules.fdg` (`BuildModules.h`) says which optional parts of the engine a game needs by its rules and maps,
reads `packaging.engineModules` and writes the options of CMake. `tools/nemibuild/main.cpp` walks the folders and reads the files.
`SimModuleEvidence.h` and `projectRequestsVulkan` are deleted. `engine/game/UserScriptEvidence.h` stays: the simulation uses it.

Old and new code on random rules, maps, game.json files and folders: 95 000 comparisons, 0 differences in parts, options, log and
errors. A map of 9 KB takes 0.07 ms, before 0.16 ms.

`tools/fledge/object.sh` compiles the generated C of the engine or the editor into one object. The workflows and scripts that compile
`engine/data/Json.cpp` by hand did not link since JSON moved to Fledge; now they use it.

Run here, all pass: the native steps of build-size, web-shader-warmup, web-exceptions, gamecore-progression-module (evidence, fixture,
hosts) and building-style-focused (exporter, tests), tests/build/build-size/run.sh, tests/webgpu/run.sh,
tests/studio_plugins/run_standalone.sh.
The project tests/libraries built and ran: all 86 tests pass, four of them only with `-Wno-dangling-reference`, because the GCC of this
container warns about headers that this stage did not touch.

Known red, and not from the port: "Compile native Studio asset generation contract" of building-style-focused does not link, it lacks
`applyProjectFileEdits` and `resolveMaterialLibraryIndex` that StudioAssetCatalog.cpp calls.
Not run: anything that needs Emscripten or a Mac (tests/xr/web, demos/engine-splash, examples/ui-sprites, tools/gamecore-parity-mac.sh),
mechanics520-portable, nemibuild on a game.

Next step: other rules of tools/nemibuild and operations of the editor.
