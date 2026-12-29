# Fledge, apps: stage 81, objects of a running world

- `apps/editor/fledge/world_tree.fdg`: the data that a script keeps with an object, the settings of the tree in `game.json`
  (`editor.hierarchy`) with what is wrong in them, and the search in the tree ("t:", "p:", "c:", "r:", "d:", "#", "wave #3").
- `apps/editor/fledge/WorldTree.h` gives the search only the texts that a query looks at.
- `apps/editor/core/WorldInspect.cpp` (1040 lines, now 953) reads the objects of the world.

Compared outside of the tree with the C++ from before: 40,000 random objects, queries, data (a part of it damaged) and settings give the same.

Time of one object, before and now: search "tank" 0.72 and 0.73 us, "t:tank p:blue" 0.23 and 0.19, a text that is nowhere 1.04 and 0.83,
"wave #3" 0.96 and 0.80; data of a script for the list 1.86 and 1.13 us, as a document 1.47 and 1.13. The settings are read in 2.0 us, before
0.3; that is done once when the tree is made.

Not run: the full build with this stage, Windows, macOS, the web.
