# Fledge, apps: stage 75, zones of wind, storms and gravity in a map

- `apps/editor/fledge/zone_edits.fdg` holds what an author does with the zones of a map: new ones, copies, moves, sizes, turning and scaling a
  group, the point it turns around, and the check of the block.
- `apps/editor/PhysisAuthoring.h` (685 lines, now 218) asks the readers of the game (`engine/physis/*Assets.h`) and makes the change one step
  of the map's history. `PhysisOps.cpp` (323, now 238) hands the parameters of `physis_zone` and `physis_zone_group` over as they are.

Compared outside of the tree with the C++ from before: 200,000 changes of 27,000 random maps, right and wrong ones, give the same maps, answers,
errors and steps of the history. `moveField` with an unknown zone says "group contains an unknown field ID" now; only a test calls it.

One change takes 24 to 35 us, before 7 to 23 us: the block goes there and back as JSON text. It happens once for an action of a person or an
agent. The bridge itself is the next thing to make faster.

Not run: the full build with this stage, Windows, macOS.
