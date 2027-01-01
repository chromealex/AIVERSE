# fledge-clients, stages 33 and 34: the small rules of engine/gameplay, zones, the report of the check for dead ends

Owner: engine. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `gameplay_settings.fdg` reads the settings of the mechanics by the table `gameplay_spec.fdg`. `tools/libraries/generate_gameplay.py` writes the table, the
  structs of `Configuration.h`, the schema and the reference from `libraries/spec/gameplay.json`.
- `bag_rules.fdg` (Inventory.h), `place_grid.fdg` (ConstructionGrid.h, the names of reasons), `picks.fdg` (Input.h), `zone_graph.fdg` (ZoneGraph.h).
- `touch_screen.fdg` and `player_access.fdg` (TouchAccessibility.h) come from `libraries/fledge/controls`, which nothing used; that package is gone.
- C++ left: `engine/gameplay/fledge/Mechanics.cpp`, `engine/strategy/fledge/Zones.cpp`, and in the headers the templates that ask the caller for the
  type of a thing or for what is at a cell. `TouchState` and `StickValue` have other fields now: fingers in one list, the middle of a stick in the frame.
- The library packages that need these now link `nemi_fledge` (`libraries/catalog.json`).
- `softlock_report.fdg`: report and pictures of `engine/game/SoftlockMap.cpp`. How a map becomes the model waits for the triggers in Fledge.

Results (Linux container, x64): old headers against new code on the same random input, 2.75 million comparisons and 60 000 documents of settings, no
difference. `fledge_gameplay_rules` holds digests that the old headers gave. 4000 random models of the check
for dead ends give the same reports and pictures. Times are in `docs/fledge/clients.md`.

NOT RUN: `nemi_softlock_map_test` and the client with this stage, phones, web, macOS, Windows.

Next: the layout of dungeons, the rest of `engine/game/gen`.
