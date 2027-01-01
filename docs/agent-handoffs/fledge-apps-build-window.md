# Fledge, apps: stage 72, the Build window of Studio

- `apps/editor/fledge/build_window.fdg` holds what `StudioSession::buildRequest` knew: rules for single files, limits of packages, splitting,
  compression, the window of a game, MARKUP in Release, protection, size, pages of atlases, options of a build, and what the window shows.
  Also the largest sizes for pictures that do not fit into an atlas (`atlasSizeFixRules`).
- The method has 109 lines instead of 499. It saves `game.json` through `set_manifest`, runs builds, reads the size report and the folder of
  builds. The window settings are still checked by `engine/platform` and the key server address by `engine/pack`, after the plan is made.
- The group "build_window" of `ops.fdg` is not in the list of operations.

Compared outside of the tree with the C++ from before: 63,000 random requests of all 24 kinds with random `game.json` files, right and wrong,
give the same answers, errors, saved values and started builds.

Times of the decision without saving and without the snapshot that follows, before and now: a request 30 and 45 us, the whole window 103 and
92 us. A request comes with a click, and then a file is written.

Not run: the full build with this stage, `StudioSessionTests`, Windows, macOS.
