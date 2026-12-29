# Fields, roads, tiles, overlays and raids of an editor with no window, in Fledge (stage 131)

Branch `claude/project-thread-cysi54`, lands in `claude/project-thread-85kgdi`. Stage after `fledge-apps-headless.md` and its followers (128 to 130).

The editor without a window (`headless.fdg`) now answers these questions of its operations by itself, on the open map and its rules:

- `field_host.fdg`: grid fields of the rules and the map, their numbers, the brush over them.
- `road_host.fdg`: types of roads, a network and what is wrong with it, all changes of one, ways of lines between objects.
- `tile_host.fdg`: sets of tiles, a first layer, the brush, a tile and its neighbours.
- `overlay_host.fdg`: templates and what holds of overlays in the rules and `game.json`; what a raid names and what a map lacks for it.

Shared with the rest: `engine/fledge/field_start.fdg` (first numbers of a field; `game/grid_field_setup.fdg` had its own copy, gone now),
`road_edit.follow` (order to change, without packets), `loaded_rules.{opened,raid_of,fields_of}`. The rules of the game stay as they are when a map is laid
over them: a field is copied with `rules_data.copy_grid_field_def`.

Also here: the link `apps/editor/fledge/game/num_packet.fdg`, without which tests of the headless editor did not compile since `actor_rules.fdg` uses it.

| Check, x86-64 Linux | Result |
| --- | --- |
| Old `Workspace` in C++ beside the new editor, the same random calls (roads and routes; fields, tiles, raids, overlays; then all of them on all templates; then all groups): answers, log, history, map, rules and all files after each call | about 33,800 calls, 1 kind of difference, below |
| `fledge test apps/editor/fledge/headless.fdg` (a new test: a small game in memory) | 210 passed |
| `fledge test` of `field_start.fdg`, `road_edit.fdg` | passed |
| CTest, a full build, speed, Windows, macOS, web | not run |

Difference that is meant: `tiles_init` with an empty name of a set says that the file cannot be opened; before it said "unexpected end" of a JSON.

Not here: `raid_run` (plays a match, waits for the setup of a match in Fledge), `overlay_placement_preview` and `FieldPreview::fill` (they draw).
`FieldOps.cpp`, `OverlayOps.cpp` and `RaidOps.cpp` are therefore not in the list "Ready, waits for its callers"; `RoadOps.cpp`, `RouteOps.cpp`, `TileOps.cpp` are.

Next: answers of the other operations, by how many need them: the ground of a map, geometry, game wizard, Motion Director, materials.
