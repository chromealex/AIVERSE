# fledge-clients, stage 58: the start of a match

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

All of it is in `engine/fledge/game` and has no bridge to C++ (the user's rule of 2026-12-29). `GameCore::setup` and its parts stay in C++ until the host of a
match is Fledge.

- `match_setup.fdg`: `begin`, the order of the parts, the systems of a step, ways made ready, bodies that bend, the type of characters.
- The end is `match_run.run_of`, `add_core`, the parts of `saved_parts.fdg` that this match uses, `finish_setup`.
- `match_new.fdg`: seats and the empty state. `match_start.fdg`: what the parts share. `map_made.fdg`: maps with `generate`.
- `rules_ready.fdg`: `resolveExtends`, `applyMapRules`, `expandDesigns`, the type `character`. `rules_match.fdg`: the rules in the kinds of a match.
- `map_setup` with `ground_setup`, `people_setup`, `things_setup`, `route_setup`, `dungeon_setup`, `planet_setup`; then `story_setup` (areas, triggers,
  variables, machines), `raid_setup`, `modes_setup`, `grid_field_setup`, `hero_setup`, `progression_setup`, `encounter_setup`, `weather_setup`,
  `drive_setup`, `town_setup`, `sensor_setup`, `field_ops_setup`, `traffic_setup`. `deformation_reader`: `readDeformation`.
- Mended on the way: `cube_sphere_with` made no table of its edges; `traffic_roads` takes the network of roads itself.

Results (Linux container, x64), old against new, all words of a match (`giveMatch`), seed 7:

- 36 maps of the templates and 72 of `demos`, `examples`, `tests`: after every part the same, 21 parts each.
- The whole start: 103 the same. The other five: three of `demos/liqua-pools` (liquids are not written), `demos/shared-match` (needs its host) and
  `tests/checksums/games/lua_lab` (a hook of its Lua).
- The checksum of the match at step 0 is that of the C++ on `skirmish/valley` and `wildfire`. On `firestorm_valley` and `tornado_valley` it differs because the
  nature of PHYSIS (`ecs.persistent.physis.*`) is not in this world yet.
- Module tests pass (131 in one run of `match_setup.fdg` with all it uses).

A match cannot take a step yet: `waves` asks the standard library of scripts, which another thread writes (`rule_scripts.fdg`).

NOT RUN: steps; messages about wrong maps against the C++, other seeds, speed, macOS, Windows.

Next: `liqua`, `heat`, `ground`, `TransmuteBody`; then the last C++ of the core that nobody has.
