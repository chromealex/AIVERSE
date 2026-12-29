# Fledge, apps: stage 83, what a game uses of the engine

- `tools/nemibuild/fledge/project_use.fdg`: the folder of a game is walked once for everything that a build asks: a path in
  `engine/materials/`, PHYSIS, `box3dMesh`, kinds of models without a `.glb` beside them, `fx`; the parts of the simulation by the composed
  rules and the maps; roads. Before, `tools/nemibuild/main.cpp` walked it once for each question and target.
- `build_modules.fdg` and `BuildModules.{h,cpp}` moved from `apps/editor/fledge` to `tools/nemibuild/fledge`, as only nemibuild uses them.
  Class `ProjectUse` holds what was found; `main.cpp` 1968 lines, now about 1830.
- `tools/nemibuild/fledge/Call.h`: for the C++ sides of this library. `tools/fledge/object.sh <out.o> build` compiles it.

Compared outside of the tree with the C++ from before: 83,000 random games (links, broken JSON, included rules, damaged `.glb`, all forms of
`packaging.engineModules`) and the 25 games of `demos`, `examples` and `games` for Linux and the web give the same options, notes and errors.
All answers for those games took 19.3 ms and take 8.0 ms.

Not run: the full build with this stage, Windows, macOS.
