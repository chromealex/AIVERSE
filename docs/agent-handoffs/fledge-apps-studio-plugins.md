# Fledge, apps: stage 71, plugins of Studio

- `apps/editor/fledge/studio_plugins.fdg` decides everything about the packages in the plugin folder: what a manifest says and whether it is
  right, versions and requirements, the order in which native packages load, permissions, operations of a page, windows, the list for the
  page, the arguments and the answer of the manager.
- `StudioPlugin.cpp` (745 lines, now 450) reads the folder, checks SHA-256, loads modules and calls them. It asks with one object of JSON
  through `editorOpStep("studio_plugins", ...)`; this group of `ops.fdg` is not in the list of operations.
- The module of one plugin is given without checking the files of all the others.

Compared outside of the tree with the C++ from before: 1500 random folders of plugins with wrong manifests, damaged files, links,
requirements in a circle, real native modules, states and answers of a manager give the same results from every function of
`StudioPlugin.h`. Only the order of two kinds of lines on stderr differs.

Times with small files, before and now: module 59 and 76 us, name of an operation 57 and 72 us, state for the page 66 and 138 us, windows
with the first load 755 and 1109 us, one window 8 and 16 us. The text of each manifest goes into JSON and out of it; with real modules,
their checksums take most of the time, and there are fewer of them now.

`tests/studio_plugins/loader_test.cpp` and `tests/fledge/editor_ops.cpp`, built by hand, pass.

Not run: the full build with this stage, `tests/studio_plugin_manager.py`, Windows, macOS.
