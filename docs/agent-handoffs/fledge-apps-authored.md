# fledge-apps, stages 96-100: sequences of Motion Director, models, languages, layers and roads of a map

Owner: apps. Branch `claude/project-thread-cysi54`, after docs/agent-handoffs/fledge-apps-buildings.md, target `6.0.0`.

- `apps/editor/fledge/authored.fdg` keeps the state of a source file with history: revision, document, undo and redo. Models can use it too.
- `apps/editor/fledge/motion_ops.fdg` holds motion_list, create, get, set, undo, redo and validate. `MotionDirectorOps.cpp` answers
  `motion.state`, `motion.check` and `motion.blank`; sampling, providers, generation and retargeting stay there, they run the engine.
- The group exists only with `NEMI_MOTION_DIRECTOR`, as before.
- Mistakes no longer start with "modeling: " in these seven operations.

Checks (Linux container, GCC, -O3): 600 random calls of the old and the new server give the same answers but for that prefix;
`tests/fledge/editor_ops.cpp` and `tests/animation/motion_director_ops.py` pass.

Not run: a build with `NEMI_MOTION_DIRECTOR=OFF`, Studio, Windows, macOS, the web.

## Stage 97: models

- `apps/editor/fledge/modeling_ops.fdg` holds 57 operations: modeling_*, rig_*, animation_* of models, destruction_*, model_info and the
  three that only a window can do (`needs: "window"`). `ModelingOps.cpp` went from 1121 lines to 465: what `libraries/modeling` makes of a
  document (`model.make`, `model.look`, `model.export`, ...).
- A step `publish` has `still`: the revision of the file before the write. It replaces the `.lock` folder that was held from reading to
  writing: of two writers the second is told to read again.
- Mistakes no longer start with "modeling: ". Where one call has two mistakes, another of them may be named first.

Checks (Linux container, GCC, -O3), the old server against the new one: 2,200 random calls with undo, redo and export after each change;
answers and files are the same but for the order of two mistakes. Pass: `tests/destruction_bake.py`, `tests/modeling/{volume_csg,fur_mcp,
forma_import,inspector_mcp}.py`, `tests/animation/motion_director_ops.py`, `tests/fledge/editor_ops.cpp`.

Slower, to tune at the end of the port: a change of a model with a file of 1 MB takes 35 ms instead of 13, of 170 KB 4.5 ms instead of 3;
the state goes to Fledge once more with every answer.

Not run: Studio, Windows, macOS, the web.

## Stage 98: languages of a game

`apps/editor/fledge/language_ops.fdg` holds i18n_* (seven operations); `LocalizationOps.cpp` reads tables and fonts and starts the game.
Checked: 180 random calls of the old and the new server, answers and files are the same. The start of the game for i18n_fit_check was only
compared where it cannot start (no display). In Fledge a text with `{x}` after `?` needs parentheses: `a ? ($"{x}") : b`.

## Stage 99: tiles, fields, routes and water of a map

`apps/editor/fledge/{tile,field,route,water}_ops.fdg` hold tileset_list, tiles_*, tile_*, field_*, route_*, screen_set, water_* and nereid_*
(22 operations). `water_bake.fdg` writes water into cells and tiles, takes it back and looks for pieces of land without a bridge
(`fledge/WaterCells.h`). What the Studio also calls stays in C++ for now: painting of tiles and fields, lines of routes, `GameWater.h`.

- A step `map` can name objects (`"ids"`), and every step can say with `"cells"` which part of the map to draw again.
- An operation that fails on a map now changes nothing. Before, field_set_rules left the wrong definition on the map, and route_set gave names
  to objects of a route that it refused.
- water_network of a map without water gives `{"bodies": []}`, as its description says; it gave `[]`.

Checked: about 2,000 random calls of the old and the new server on maps of three sizes with roads, garrisons, tiles and fields; answers and saved
maps are the same but for those points. `tests/fledge/editor_ops.cpp` passes. Not compared: nereid_flow_set where the map has such water, and
the picture in the Studio. Not run: `water_editor_bake_and_restore` and `routes_editor_ops` of nemi_tests.

## Stage 100: roads

`apps/editor/fledge/road_ops.fdg` holds road_* (ten operations): they change the document "roadNetwork" itself, bays, entrances, bridges and
bends included. `RoadOps.cpp` went from 456 lines to 178 and only reads networks, shows them and passes orders to `engine/fledge/road_edit.fdg`.

Checked: about 1,000 random calls that work and 1,000 that fail, old server against new, on maps of three sizes. The same but for: which of
two mistakes in one call is named, `unknown road type` with its place in the map, and the order of issues of a road that has bays and
parking (bays come first, as after loading). Not run: Studio.

Next step: scenarios, campaigns, materials after `fs.is_link` of Fledge.
