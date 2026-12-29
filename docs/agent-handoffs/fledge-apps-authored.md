# fledge-apps, stages 96-105: sequences of Motion Director, models, languages, layers and roads of a map, campaigns, keys of rules, scenarios, scripts, mods, networks, the open map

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

## Stages 101 and 102: campaigns, keys of the rules, scenarios

- `strategic_ops.fdg`: strategic_* (nine). `StrategicOps.cpp` keeps the campaign and answers "campaign.*". An order is made on a copy, so one that
  fails changes nothing. Found in the old code: `strategic_save` without a campaign said there is none and had by then emptied the file of the last
  save; a save into a folder that is not there said it was done and wrote nothing.
- `schema_ops.fdg`: rules_lint, rules_schema and what rules_set, rules_merge and map_validate add about unread keys. rules_prune is still C++.
- `scenario_ops.fdg`: scenario_run and scenario_timeline_preview: where the objects of a scenario stand, how checks are judged, the report, limits
  of a preview. `ScenarioOps.cpp` plays and measures. The texts {commands}, {command help} and {events} in the description of an operation
  are filled in by the host (`withSimNames`). Found in the old code: the number of a thing that has no place, as the target of a command or in a
  check of "distance", ended the whole server; now it is an error of that command or check.

Checked, old server against new: 13,500 calls of campaigns, 84 of rules, 7,500 scenarios and previews. The same but for: which of two mistakes is
named; a check with an error after the end of a run is one line of the report and no longer the end of all of it; names of groups stay as they were
written ("squad", not its members); `events` has no zero for an event that a check asks for; the order of `text` and `keys` in rules_schema. The five
MCP tests of scenarios, simulation checks, playtests and the registry pass with the new server. Not run: Studio.

## Stage 103: scripts, mods, networks, headsets

`script_ops.fdg` (script_*), `mods_ops.fdg` (mods_*), `net_ops.fdg` (lockstep_*), `battle_ops.fdg` (battle_net_simulate, only where battles are built)
and `xr_ops.fdg` (xr_*): 20 operations. The engine is asked for what it owns: compiling, mods, replays, battles. New for all operations: a step may
hold a file that has to be new ("new") together with what it saves, both or none. `Workspace.cpp` declared six groups only where battles are built;
that is gone.

Checked: 5,400 random calls with their files, old server against new; the same but for the words when a file is not there. MCP tests of mods,
lockstep, time travel, XR recordings and the registry pass with the new server. Not run: Studio, a build without battles.

## Stage 104: the ground of a map

`terrain_ops.fdg`: 16 operations (terrain_*, heightmap_*, erosion_zone*). `map_strew.fdg` has what C++ did for cells: first weights of the materials,
corners that follow the finer ground, things strewn over a map with the brush of `ground_brush.fdg`. The host has the brushes, pictures and
surfaces of the engine (`TerrainOps.cpp`, `TerrainDetailOps.cpp`, `PictureStoneOps.cpp`). New step "things" adds and removes things of a map.

Checked: 5,241 random calls with their files, old server against new. What differs is meant:
- snow set where "cover" was one word lost that word; it stays now as the mode;
- a stamp with a picture that cannot be read made a finer ground before it failed; a failed call changes nothing now, and leaves no step to undo;
- with two mistakes in one call another one is named.
MCP tests of terrain, TerraWeave, planets and the registry pass with the new server. Not run: Studio, tests_editor.

## Stage 105: the open map, its objects and players

`map_ops.fdg` (22 operations: map_*, terrain_paint, terrain_level, terrain_height, region_*, undo, redo, resource_paint) and `object_ops.fdg`
(entity_*, road_toggle, player_*). `document_paths.fdg` finds and changes values by a path such as "waves[0].route". The host is `MapOps.cpp`;
`Workspace.cpp` lost 750 lines. A step `map` takes several parts, and `things` changes objects in place; both are one step to undo.

Checked: 6,600 random calls, old server against new, with the whole map after each call and all files; 2D maps and one with planets. The same
but for what is meant:
- a call of player_set or entity_update with a mistake changes nothing now; before, it left what it had done until then and a step to undo;
- map_set keeps the finer ground of a map, which it lost before; map_get does not give the raw bytes of files of heights as text any more;
- the painting of ore and other resources had the name field_paint, which the grid fields took over, so no agent could call it: it is
  resource_paint now;
- the first map_generate of `Workspace.cpp`, replaced at each start by the one of `GenOps.cpp`, is gone.
Not run: Studio, tests_editor.

## Stage 106: rules, settings of a project, projects and builds, operations of Studio

`game_documents.fdg` (rules_get, rules_list, rules_set, rules_merge, rules_delete, game_info, set_manifest, web_graphics, gpu_preference,
project_history_*), `game_projects.fdg` (list_*, open_game, create_*, project_migrate, asset_*, build_*) and `studio_links.fdg` (66 operations that
only an open Studio does: names, parameters and what they answer without one). The host is `GameDocuments.cpp`; `Workspace.cpp` lost 550 lines.
A change asks for the part of a document that its path goes into and puts that part back; the loader of the game judges the whole, and a
change that it refuses leaves memory and files as they were. New needs of an operation: "manifest", "original" and "link".

Checked: 5,000 random calls, old server against new, with the rules and all files after each call: no difference. The list of tools with its
descriptions is the same but for `resource_paint`; that comparison found that stage 104 had doubled a sentence in four descriptions, which is
mended. Not run: Studio, tests_editor, a build that ends well.

The test `nemibuild_content_skips_wgslpack` looked for a function that stage 84 had moved to `game_sources.fdg`; it looks there now.

## Stage 107: planets, their forests, the generator of maps

`planet_ops.fdg` (planet_info, planet_forest_*, and what terrain_sculpt, terrain_paint, terrain_material and terrain_detail do with `body`) and
`gen_ops.fdg` (gen_presets, map_generate, map_generation_disable). `PlanetOps.cpp` keeps the globe under a brush, `GenOps.cpp` runs the
generator of the engine, `PlanetForestDocument.h` checks a forest. The replacing of operations at start (`wrap`) is gone. For documents without
a workspace there is `changePlanetForest`; the tests of Studio use it.

Checked: 3,600 random calls, old server against new, with the whole map after each call and all files. The same but for what is meant:
- a brush that fails changes nothing now; before, it left an empty step to undo and a map marked as changed;
- map_generation_disable answered `true` where it says {"ok": true} now;
- the summary of map_generate shows a negative seed as it was given; with two mistakes in one call another one is named.
MCP tests of planets, terrain and the registry pass with the new server. Not run: Studio with its tests, tests_editor.

## Stage 108: checks of a game, playtests, time travel

`check_ops.fdg` (map_softlock_check, playtest_run, playtest_report_get, rules_prune; `CheckOps.cpp` runs the proof, the matches and the rules)
and `time_ops.fdg` (ten timetravel_*; `TimeTravelOps.cpp` keeps the open replays). PlaytestOps, SoftlockOps and PruneOps of C++ are gone.

Checked: 3 games, 222 calls and 3 games of native modules, 75 calls, old server against new: answers and files (reports, frames, replays,
traces) are the same. MCP tests playtest, softlock, timetravel and the registry pass, `tests/fledge/editor_ops.cpp` too.
Not run: Studio with its tests, tests_editor, a build of the whole.

Found, old and new alike, not mended here: loading the save of a game with raids crashes in `hashRaid` (`engine/game/Raid.cpp`), seen with
timetravel_restore_check, kind "save". Snapshots of the same game are fine.

## Stage 109: liquids, soft ground, static scenery, far stand-ins

`liqua_ops.fdg`, `ground_ops.fdg`, `geometry_ops.fdg` and `proxy_ops.fdg` (22 operations). The C++ beside them (`LiquaOps`, `GroundOps`, `GeometryOps`,
`SurfaceProxyOps`) reads and runs with the engine: parsers, solvers, models, cooked archives. The way of a walker over soft ground, the cells
of a lattice and the changes of a scene are made in Fledge.

Checked: 1,300 random calls, old server against new, with all files: the same, but where a call has two mistakes another one may be named.
Archives of `strata-cooked` hold the time of cooking and differ between two runs of the old server too, so they were left out.
MCP tests liqua, strata_cook and the registry pass, `tests/fledge/editor_ops.cpp` too. Not run: Studio with its tests, `tests/strata_editor_test.cpp`,
a build of the whole.

## Stage 110: landscapes of TERRAWEAVE

`terraweave_ops.fdg` (10 operations) in place of five C++ headers. `TerraWeaveOps.cpp` runs the generators and changes the heights of the map;
`TerraWeaveRecipe.h` gives a checked recipe to them and to the previews of Studio. Caves (`TerraWeaveCavernsOps.h`) are still C++.
A step of an operation can go on with the last step to undo ("stroke"), for a brush that is held down.

Checked: 6,000 random calls plus 1,650 of a first round, old server against new, with the whole map after each fifth call and all files. The
same but for what is meant: with two mistakes in one call another one may be named, and `terraweave_forest_set` counts a new revision of the
map now, as every other change does. `tests/fledge/editor_ops.cpp` and `tests/terraweave_ops_test.cpp` pass.
Not run: Studio with its tests, a build of the whole. `StudioScene.cpp` was not compiled here, only the two previews that it includes.

## Stage 111: graphs of animation, skeletons, montages

`animation_ops.fdg` (16 operations). `AnimationOps.cpp` loads models, plays graphs, bakes root motion and makes ragdolls with the engine;
`AnimationDocument.cpp` is gone, its two callers in C++ use `AnimationDocument.h` over `graph_drafts.fdg`. The checks that
`tests/animation/graphs.cpp` made with the C++ of the editor are in `tests/fledge/editor_ops.cpp`; both files hold the same new contacts.
`filesUnder` of `DataOps.cpp` refuses a folder outside the project.

Checked: 11,600 random calls, old server against new, with all files: the same but for texts of errors (a missing graph is named without the
folder of the machine; with two mistakes in one call another one may be named). `tests/fledge/editor_ops.cpp`, `tests/animation/graphs.cpp`
(2,443 checks, linked with libraries of an earlier build) and the MCP tests of previews, motion capture, TERRAWEAVE and the registry pass.
Not run: Studio with its tests, a build of the whole; `ai_graph_mcp_stdio` needs a program that is not built here.

## Stage 112: plans of AI, mechanics, recordings of PULSE

`ai_ops.fdg` (12 operations; `AiGraphOps.cpp` reads, checks, trains and publishes with the library of behavior), `mechanic_ops.fdg` (6;
`MechanicOps.cpp`: tables of native mechanics, reader and trial of composed ones) and `pulse_ops.fdg` (8; the host runs the analyzer).
A step can say "revision": the member of the result that gets the revision of the map after it.

Checked: 6,900 random calls, old server against new, with files, map and history of AI documents: the same but for the order of refusals where a
call has two mistakes. `tests/fledge/editor_ops.cpp`, `tests/ai_graph_mcp_test.py` (without the Workshop part, its program is not built here),
`tests/pulse/pipeline.py` and the MCP tests of mechanics and the registry pass. `StudioAssetTransfers.cpp` and `tools/mcp/main.cpp` were only
checked for syntax. Not run: Studio with its tests, a build of the whole.

## Stage 113: objects of a scene, TRANSMUTE

`scene_objects.fdg` knows where an object of a map is, its components, how it is moved, turned and changed; `EditorEntityAdapter.cpp` keeps the C++
calls that Studio uses. `scene_ops.fdg` has the 7 operations of scenes and their light. TRANSMUTE shares the rules of mechanics in
`mechanic_ops.fdg`. `EditorEntityAdapter.h` and `AuthoringComponents.h` no longer hold the rules; `TransmuteOps.h` is gone.

Checked: about 12,700 random calls on flat and world maps, old server against new, with files and map: the same. 400 runs of 200 random calls of the C++
adapter: 386 the same; in the other 14 an object had a scale of 0 that no document may have, and a patch that sets both size and turn now mends it
(before: refused). A move that would put an authored object outside the limits together with a change of height is now refused (before: written,
and the object could not be read again). A patch with position and turn of an object of a flat map raises the revision once, not twice.
`tests/fledge/editor_ops.cpp`, the tests of the scene adapter, rotation and oriented colliders, `tests/editor/scene_entity_mcp.py` and
`tools/mcp/test_transmute_stdio.py` pass. Studio's session and its tests were only checked for syntax. Not run: Studio, a build of the whole.

## Stage 114: caves

`cave_ops.fdg` has both operations of caves: the ray (cut to the cube of a chart; the ground of a chart is hit by `ray_triangle` of the package
geometry) and the edits of brush, recipe, shafts and charts of a planet. `CaveOps.cpp` reads and checks documents with the engine. Of
`TerraWeavePlanetCavernsDoc.h` only the reader and the frames are left, which Studio uses; `TerraWeaveCavernsOps.h` is gone.

Checked: 6,500 random calls on flat maps and planets, with old and broken documents, old server against new, the whole map after every fifth: the same
but for the order of refusals where a call has two mistakes. `tests/terraweave_caverns_editor_test.cpp` and `tests/fledge/editor_ops.cpp` pass.
Studio's files, `StudioTerrainGeometryTests.cpp` (its charts are written as documents now) and the preview test were only checked for syntax.
A dab is slower than before, see the table in `docs/fledge/apps.md`. Not run: Studio, a build of the whole.

## Stage 115: saves of worlds

`world_save_ops.fdg` has the 23 operations on saves, their jobs, the pair of servers and the two settings of the simulation. It checks every number and
name and makes a plan of them; `WorldPersistenceOps.cpp` opens the save with the library of worlds and does the plan, now or in a job. The jobs and the
servers belong to the `Workspace` (`worldOperators`).

Checked: 6,100 random calls, old server against new, with real saves, forks, checkpoints and jobs, and the files after them: the same but for the order
of refusals. `tests/world/world_persistence_mcp_test.py` passes, with the pair of servers too (a server built before this stage).
`tests/fledge/editor_ops.cpp` passes. `WorldOperatorJobs.h` (threads) and `AuthorityPools.h` (programs) are still C++. Not run: Studio, a build of the whole.

## Stage 116: models from pictures, generators and packs

`model_part_ops.fdg` has 11 operations: views and references of a picture, outlines, generators with their variants, packs for the catalog. It checks
the parameters, chooses between creating and replacing a source, writes the definition of a pack and builds the call that publishes one.
`ModelPartOps.cpp` (one file instead of three) reads pictures and packs and calls the library of models.

Checked: 3,560 random calls, old server against new, and the files after them: the same, but an error of another operation has "modeling: " once
instead of twice. `modeling_asset_pack` (139 checks), `modeling_image_text_mcp` and `tests/fledge/editor_ops.cpp` pass. Not run: Studio, a build of
the whole.

## Stage 117: files beside the effects, baked light, shader graphs

`fx_library_ops.fdg` (9 operations: libraries of functions for graphs, emitters and routes of the graphics card), `shader_graph_ops.fdg` (7) and
`light_bake_ops.fdg` (4). They check names and parameters, choose what is read and written and make the answers; the small picture of a page of baked
light is made in Fledge too, also for Studio (`lightBakeInfo`, `lightBakeAtlasPreview` run the same steps). `SpectraFileOps.cpp` (one file instead of
two), `ShaderGraphOps.cpp` and `LightBakeOps.cpp` keep the locks, links and compilers of the engine.

Checked: 5,400 random calls, old server against new, with the map and all files after them: the same. `tests/vfx_graph_ops_test.cpp` and
`tests/fledge/editor_ops.cpp` pass. Not run: `tests/studio_plugins/lightbake_mcp.py` (needs Studio on a Mac), Studio, a build of the whole.

## Stage 118: Studio for one project, the list of projects, clients of AI

`native_build.fdg` (what the build of Studio for a project is told, its programs, whether it is still good), `project_rules.fdg` (templates, the list
of projects opened lately, the files of a new one) and `agent_clients.fdg` (where each client keeps its settings, the entry of the MCP server). They read
and write the files themselves. `NativeBuild.cpp`, `Projects.cpp` and `McpInstall.cpp` find real paths, start programs and ask the catalog.

Checked: a program with the old and the new code, 2,500 random calls with projects, lists, settings of clients and builds in a folder of its own, and all
files after them: the same but for two things. A client without the entry is no longer "up to date" when no server is given, and a project kept as `/x/`
is called `x`. The old code crashes when the folder of the engine is not there and ends with "/". Not run: `tests/tests_editor.cpp`,
`tests/tests_script_commands.cpp`, Windows and macOS, Studio, a build of the whole.

## Stage 119: the wizard "Make a game" and the start of an AI agent

`wizard_work.fdg` has the whole work of the wizard: the answers of the window with their limits, the plan from the installed templates, the eighteen
steps with all files that they write, the report. `wizard_ops.fdg` has its three operations, `agent_cli.fdg` finds the program of an agent and makes the
command that starts it. The host is `GameWizard.cpp`: downloads, pictures, matches with bots, the open project. `WizardSpec` is gone: the answers are a
document. `GameWizardContent.cpp`, `GameWizardMeta.cpp`, `WizardOps.cpp`, `Wizard.cpp` and `StudioGameWizard.h` went.

Checked against the old code: 300 games made from random answers, templates and folders of art, 15 of these with matches of bots, all files of the
projects the same; 2,900 random plans; 20,000 random sets of answers of the window of Studio; seven places of the programs `claude` and `codex` with
made-up programs, and what they get. Differences: a game whose rules have no resources gets no empty "resources" when the start of resources is changed; a number
such as `1.7e3` is accepted for a whole number; texts in a folder of art are read in the order of their names, before in that of the disk.
`tests/fledge/wizard.cpp` and `tests/fledge/editor_ops.cpp` (574 names) pass. Not run: `tests/tests_editor.cpp` (its wizard tests are changed, syntax
only), `StudioHost.cpp` (its headers are not here), Windows, macOS, a build of the whole.

## Stage 120: the library of materials

`material_ops.fdg` has eleven operations: the material_* ones, texture_patterns and texture_generate. `material_library.fdg` reads and writes
materials.json and the files of the materials, puts all back if something goes wrong, and gives old materials files. The host is `MaterialLibrary.cpp`:
the lock of the project, models, what the engine says about a graph, a neural material, MACRO relief and light under the skin, made-up pictures. The C++
functions of `MaterialOps.h` stay as calls of the steps, for Studio. `MaterialOps.cpp` still has the graphs of textures.

Checked against the old code: 25,918 random calls in 36 projects, answers and all files the same; 600 random libraries through the C++ functions (moved files,
old materials, links, a busy lock), the same. Differences: a PNG has other bytes with the same picture, made by the one encoder of
`tools/branding`; of two wrong parameters of texture_generate the path may be named first; a refused change leaves no empty `asset-history.lock`.
`tests/fledge/editor_ops.cpp` (585 names) and the tests in `material_rules.fdg` pass; `StudioSession.cpp` and `tests_gameplay_kits.cpp`: syntax only.
Not run: `StudioHost.cpp` (its headers are not here), Windows, macOS, a build of the whole.

## Stage 121: graphs of textures

`texture_graph_ops.fdg` has 24 operations: graphs of textures and MACRO surfaces read, checked, saved, shown and baked, publications that were
interrupted, materials of baked pictures. `texture_graph_files.fdg` has the files: names, places, which format an output may have, pictures behind no
link. `MaterialOps.cpp` is now their host: 595 lines of it (of 1,118 before stage 120) became 519 that check and draw a graph with the engine, encode a picture and write
it in one class, `NewTexture`, where there were five copies. The cache of drawn graphs is `Workspace::textureCache`. The journal of publications waits for
`fs.sync` of Fledge.

Checked against the old code: 29,016 random calls in 72 projects, answers and files the same. Differences: a wrong name of a texture is said before
the graph is checked, so the numbers of the cache may differ after such a call; some words of refusals are now the same for all formats; a wrong JSON file
is named without its path. Pass: `tests/fledge/editor_ops.cpp` (609 names), `tests/vfx_graph_ops_test.cpp`, the tests in the two files. Not run: formats that a program
outside makes (ASTC, BC7, BC6H), publication of what a graphics card drew, `StudioScene.cpp` and `StudioHost.cpp` (their headers are not here), Windows, macOS, a build of the whole.

Mended on the way: `TextureGraphContainerSource.h` and `Ktx2Libktx.h` called `ktx2_bridge_detail`, which went when `Ktx2Transcode.h` got its Fledge code.

## Stage 122: the folder of Studio plugins

`plugin_files.fdg` reads the folder of plugins, checks the bytes of their files against the manifests, and gives the list of pages, windows, the state for the
page of Studio, a window, a module, the state of a download. It uses `studio_plugins.fdg`, which had the rules already. `StudioPlugin.cpp` keeps what a program must do by itself:
where the folder is, loading native modules, their operations, the manager in Python.

Checked against the old code: 400 random folders (pages, panels, native modules, links, damaged and missing files, safe mode, changes between two looks), all
functions of `StudioPlugin.h` but the manager's, the same. `tests/studio_plugins/loader_test.cpp` and `tests/fledge/editor_ops.cpp` pass.
`run_standalone.sh` did not link since the rules moved; it has `EditorOps.cpp` now (its first program was built and passes by hand, the script as a whole was not run again). Not run:
the manager, `StudioHost.cpp`, Windows, macOS, a build of the whole.

## Stage 123: orders in a running match

`play_commands.fdg` has the names of the orders, events and jobs of units, makes an order of JSON, and finds the units that a filter or an object of a map means.
`SimTools.cpp` reads the world for it. `play_units` and `play_command` moved to `studio_links.fdg`.

Checked against the old code: 45000 random orders in the matches of 36 templates, the units of their maps, the names of 300 events, the texts of the operations.
One difference, on purpose: a whole number with an exponent (`1e3`) is taken now, it was refused. `tests/fledge/editor_ops.cpp` passes. Not run: Studio, a build of the whole.

## Stage 124: the document of a map

`map_doc.fdg` has the document of a map (layers of cells, things, players, bodies of a planet), reads it from its JSON and writes it back; files beside the map are given
by the caller and returned to it. `map_edits.fdg` has all edits with undo, redo and compound edits. No C++ calls them: `MapDoc.cpp` stays until its callers are Fledge.

Checked against the old code: 18000 maps (42 of the templates, 2 planets; sizes, corners, details, weights and bodies of random files, a part damaged) with up to 40 random
edits each, the document, its files and its letters for agents. 7 damaged maps differ, on purpose: corners that are no list and roads whose end is no text are left out.
Weights of a detail that cannot be used are reported now. A planet whose bodies are no list crashed the old code. Not run: Studio, a build of the whole.

## Stage 125: the history of a map

`map_history.fdg` writes the steps of undo and redo of a map to a text and reads them back, with the checks of the old code and both kinds of marks of the files of the map.
No C++ calls it. Taking the lock, the mark of a save under way and `fs.sync` come with the switch.

Checked against the old code: 6600 maps with random edits, both versions of the file byte for byte; 13870 histories damaged at random, the same are taken, with the same steps.
Differences, on purpose: the damaged maps of stage 124; a scene in metres that names a file of corners (the old code put the bytes of it into the history, such a history is not taken);
of two faults in a damaged file another is named. `module_tests.py` runs the modules of the editor that wait too. Not run: Studio, a build of the whole.

## Stage 126: an open project

`open_project.fdg` is `Project` of the editor: game.json, rules put together from several files, both saves, the save that Studio makes together with other
documents, undo and redo. `project_history.fdg` is the history of them and its checkpoint on the disk. Files, the lock and the check of the rules come from a host.
No C++ calls them; they are the base of an editor that runs operations with no C++ between them.

Checked against the old code: about 38000 random steps in 3000 projects made of the templates (changes, saves with and without a label, a new file beside
them, undo, redo, opened again, files changed by hand, damaged checkpoints): the same answers, files and checkpoints byte for byte. The driver did not have the
check of the rules, so a project with wrong rules is the only thing that differed. `bytes` of the state is counted with the exact lengths of the texts, the old
code counted the room that they took. `module_tests.py` runs both modules. Not run: Studio, a build of the whole.

## Stage 127: the files of the open map

`map_files.fdg` opens a map with its files beside it, saves it, also under another name, and keeps its history on the disk with the mark of a save under way.
`safe_files.fdg` is what it needs of files, for the journals too. The lock and `fs.sync` come with the next Fledge (PRs 120 and 139 there); no C++ calls these files yet.

Checked against the old code: 1830 maps, each with up to 40 edits and 3 to 9 saves, openings, edits between them, files changed or taken away by hand and marks of
a save that was cut off: the same documents, warnings and files, the history byte for byte. Differences: the damaged maps of stage 124, a file of weights with a wrong
size is reported, and a scene in metres that names a file of corners which is not there is saved (the old code failed when it waited for that file).
About stage 126: `bytes` of the history differed because the old code counts whole paths and a longer name of the run. Not run: Studio, a build of the whole.

Next step: an editor with no window in Fledge (`Workspace`, answers for maps and projects), the checks of a map; collaboration on a map after `engine/collab`; journals now that Fledge has `fs.sync`.
