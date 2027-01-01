# Fledge in the engine: clients

Code: `apps/client`, `apps/actor`, `games`, `examples`, `demos` and their Lua. Rules: [Fledge in the engine](../fledge-in-engine.md).

Run both [Pulse revisions](../agent-handoffs/fledge-clients-pulse-embed.md) through the libfledge interpreter and C API. Check replay-safe NativeState values and per-tick simulation checksums against the old Pulse modules and Lua twins.

Load all gameplay sections once from the project document. Check declaration order, defaults, errors and actor locomotion using the same schema. See [checks](../agent-handoffs/fledge-clients-gameplay-project.md).

[Zone commands and proof](../agent-handoffs/fledge-clients-zone-sequence.md) preserve unsigned command order and softlock witnesses in the strategy demo. Compare original C++ exploration with fixed and float matches.

[NativeLua command tables](../agent-handoffs/fledge-clients-twin-command-tables.md) preserve ordinary Lua indexing, edits and per-hook truth defaults. Compare an actual C++ twin and both numerical modes.

[Battle project files](../agent-handoffs/fledge-clients-battle-reader.md) separate project reads from match state folds during Fledge thread checking. Recheck bindings and the standalone entry point.

[Shared headless Lua parity](../agent-handoffs/fledge-clients-twin-parity.md) moves project selection, source selection and command acceptance into Fledge. Preserve the compatibility host for native setup, bot ownership and native module execution. Compare the CLI with native Income, including refusals and timing.

[NativeLua table.sort](../agent-handoffs/fledge-clients-twin-sort.md) matches the simulation pivot, callback order and failures for native and custom comparisons. Exercise an edited Income project with compiled binaries and compare both numeric modes.

[NativeLua sequence library](../agent-handoffs/fledge-clients-twin-sequence.md) adds table.pack, unpack, insert, remove, move and concat to imported hooks using the existing hook table storage. Check an edited Income twin and native failures, compare timing and run both modes.

[NativeLua local cleanup](../agent-handoffs/fledge-clients-twin-local-close.md) binds immutable local guards, checks declaration lists and closes in reverse order on scope exit. Check native traces and both Fledge modes.

[NativeLua generic for cleanup](../agent-handoffs/fledge-clients-twin-loop-close.md) checks the fourth iterator result and runs its __close method on exhaustion, early exits and errors. Compare native sandbox diagnostics and verify both number modes.

[NativeLua iterator results](../agent-handoffs/fledge-clients-twin-loop-results.md) extend generic for to additional visible names. Check Lua result adjustment, hidden control and lexical scope against C++ Income, then run fixed and float regressions.

[NativeLua iterator aliases](../agent-handoffs/fledge-clients-twin-iterators.md) cover file and hook locals, returned iterator triples, live lookup, exhaustion and generic loops under the hook budget. Compare income with the C++ sandbox in both number modes.

[Mixed NativeLua constructors](../agent-handoffs/fledge-clients-twin-constructors.md) combine positional, named and computed keys, preserving Lua field evaluation, list writes and sparse lengths during hook execution.

[NativeLua ordered iteration](../agent-handoffs/fledge-clients-twin-pairs.md) snapshots sorted keys, looks up values during iteration, and counts raw table entries in imported simulation hooks.

[Wizard tutorial](../agent-handoffs/fledge-clients-wizard-tutorial.md) uses the match script state for the panel, command gate, event counters and automatic play.

[Shared match registration](../agent-handoffs/fledge-clients-shared-registration.md) routes character queries, commands and host persistence through callbacks bound to each match. The grid keeps its existing external host path.

[Shared match cars](../agent-handoffs/fledge-clients-shared-cars.md) checks vehicle ownership across actor and grid saves.

[Example AI proposals](../agent-handoffs/fledge-clients-example-intents.md) use the existing planning trees, command definitions and encounter gates.

[Script state actions](../agent-handoffs/fledge-clients-script-actions.md) expose trigger variables, team values, unit controls and player casts to compiled rules.

[Camera assets](../agent-handoffs/fledge-clients-camera-scene.md) load project cameras into the scene hierarchy and serialize the authored ECS components.

[Object deformation](../agent-handoffs/fledge-clients-object-deformation.md) shares immutable control snapshots between match queries, collision and persistence.

[Route and game queries](../agent-handoffs/fledge-clients-route-queries.md) cover the route packet, lane order, ability slots and diplomacy fields.

[Strategic campaigns](../agent-handoffs/fledge-clients-strategic.md) keep provinces, armies and factions in a separate world and play simulated battles through the shared match.

[Tile layers](../agent-handoffs/fledge-clients-tile-layers.md) share the same layer reader for map preparation, editing and display.

[Careers and commerce](../agent-handoffs/fledge-clients-town-accounts.md) preserve player progress, external accounts and property through match archives and JSON transfers.

[Voxel server](../agent-handoffs/fledge-clients-voxel-server.md) reads the project and admits UDP and WebSocket players to the voxel session.

[Voxel sessions](../agent-handoffs/fledge-clients-voxel-session.md) handle the protocol handshake, authoritative steps, world replication and movement prediction over the shared connection interface.

[AI6 map state and orders](../agent-handoffs/fledge-clients-bw-ai-rank.md) feed the current battle into the game ranker and apply its direct and synchronized orders.

[Ashley and Bishop](../agent-handoffs/fledge-clients-bw-ai-bots.md) use the Bunker Wars decision modules with saved controller clocks, tasks and pending targets.

[Bunker Wars script execution](../agent-handoffs/fledge-clients-bw-ai-script-run.md) applies scripted openings and trigger actions to the saved bot state.

[Bunker Wars bot state](../agent-handoffs/fledge-clients-bw-ai-state.md) reads both controller archive versions and writes the v2 payload inside a ComputerPlayerHost v4 save.

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| View scripts of games | `engine/fledge/scripts/{view,ui,game,state,native,sound}.fdg` (what a script can ask), host `engine/view/game/GameViewScriptFledge.inl` | Lua of view scripts, script by script |
| Scripts of `order-upgrade`, `client-command-controls`, `material-techniques`, `model-triplanar`, `voce-speech`, `universal_ai_gather` and the test game `lua_lab` | `scripts/view/*.fdg` of each | `scripts/view/*.lua` |
| Documents of a match that view scripts open | `engine/fledge/scripts/documents.fdg`, host `engine/ui/MatchDocuments.cpp` | `engine/assets/ui/lib/scriptui.lua`, its bridge in `ClientScriptUi.cpp` |
| Menus around the matches: profile, shop, screens and popups | `engine/ui/fledge/{menus,ready,profiles}.fdg`, host `engine/ui/GameMenus.cpp` | What `engine/assets/ui/lib/meta.lua` did. It is now only the Lua names of these functions |
| Screen templates: shop, levels, profile, settings, dialog, result of a match | `engine/ui/fledge/ready.fdg` and the actions in `menus.fdg` | The scripts in `engine/ui/templates/*.rml`. New screens have none; copies in games keep theirs |
| Games of the wizard: screens, levels, upgrades, daily reward, doubled reward, hints and the panel of the tutorial | `engine/ui/fledge/{wizard,wizard_rows,texts}.fdg`, the parts `wizard.*` in `menus.fdg`, `scripts/view/wizard/*.fdg` of the kit | `ui/wizard_meta.lua`, the scripts in `tools/wizard/kit/ui/screens/*.rml`, `scripts/view/wizard/*.lua` |
| Place servers: messages of the gate, names of guests, how often an address may come, when a player's link is lost and dials again, players without a person | `engine/fledge/{place_door,place_link,place_bot}.fdg`, called through `engine/spatial/fledge/PlaceRules.h` | Their code in `PlaceAdmission.cpp`, `PlaceLink.cpp` and `PlaceSim.cpp` of `apps/place` |
| The screen of a character game: crosshair, weapon in the hands, scope, small map, lines of the panel, what happened in the match, the wall of the zone, buttons on a touch screen, when a step or a shot is felt | `engine/fledge/{actor_screen,actor_touch}.fdg`, drawn by `apps/actor/ScreenView.h` | `apps/actor/LastStandingHud.h` and the same parts of `apps/actor/client.cpp` |
| The duel that tests the network of battles: walking, shots, dash, who has won, what players without a person do, the line of a load run | `engine/fledge/{hero_duel,hero_input,battle_report}.fdg`, called through `engine/fledge/HeroDuel.h` | The rules in `apps/battle/HeroDuel.h`, decisions and text in `BattleLoad.cpp` |
| Controls of a character game: names of actions to buttons and one action of a tick, what waits for the next tick | `engine/fledge/actor_hands.fdg`, called through `engine/fledge/ActorHands.h` | Code in `apps/actor/client.cpp` |
| The gamepad that plays like a mouse: cursor, what it holds on to, buttons and pairs of buttons | `engine/fledge/pad_cursor.fdg`, called through `engine/fledge/PadCursor.h` | Code in `apps/client/ClientGamepad.cpp` |
| Files of saved and recorded matches, and a recorded way of the camera that a PULSE run plays again | `engine/fledge/{match_file,pulse_route}.fdg`, called through `engine/fledge/ClientFiles.h` | Their readers and writers in `apps/client/MatchFiles.h` and `ClientPulseRoute.h` |
| The computer players of Bunker Wars: AI6, Bishop, Ashley, the state of the map, losses at towers, where and when skills are cast, openings, triggers, giving up | `games/bunker-wars/fledge/{battle,ranks,bishop,ashley,skills,script}.fdg`, called through `native/bw-ai/BwAIFledge.h` | Their decisions in `BwAI.cpp`, `BwAIBots.cpp`, `BwAIScript.cpp`, `BwAISkills.cpp` and `BwAIWorld.cpp` |
| Pictures and measurements of fire and smoke | `examples/spectrafx/flame_pictures.fdg` | `examples/spectrafx/functional_*.cpp`, thirteen programs |
| The demo `anatomy-fps-spas`: 28 pictures, 23 sounds, its weapons, the machine and the spider, what is left after a hit, the yard, how surfaces look; how people and machines limp, fall and walk, their bodies for the physics, shots, grenades, blood and pieces, the weapons in the hands; bodies cut into zones, wounds in the skin, what breaks, the light of the yard; what a hit does to who was hit, the rules of the yard, the lines and marks on the screen | `demos/anatomy-fps-spas/fledge/*.fdg`, called through `Drawn.h`, `Called.h` and `JointMoves.h` of the demo | The code that made them in `Schism*Textures.h`, `SofArenaTextures.h`, `SpasAudioSynths.h`, `OrganicGore*.h`, `ArchetypeRigBuilders.h`, `Weapon*.h`, `SofArena*.h`, `VividEnemyPose.h`, `VividWoundMeshBrush.h` and in the headers that now call it |
| The small web demos: the pictures of 11 scenes of `mechanics520` and of nine other demos as lists of solids, their round shapes and paved place, the ground with its hills and colours; the metal plate of `sprite-grid` with its painted picture; colours, clumps and the far wood of `ecology` and `grown-trees`; hands, rays, panels and phone pictures of `xr-room` | `demos/shared/fledge/*.fdg`, drawn by `demos/shared/{Shapes,ShapeView,Stage}.h` | The drawing code of `demos/mechanics520/*.cpp` and of the `View.cpp` of each demo, the shapes in `ShapeView.h`, the ground in `Stage.h`, the same parts of `sprite-grid`, `ecology`, `grown-trees`, `xr-room` |
| The examples of breaking things: two buildings in parts with their joints, a car, a stone gate, what the player shoots at, the picture around them | `examples/destruction/fledge/*.fdg`, called by `building_demo.cpp` and `gate_demo.cpp` | The same in these two programs |
| The players without a person that load a city server, the times of its steps and the texts about a run | `engine/fledge/city_load.fdg`, called through `engine/fledge/CityLoad.h` | The same in `apps/city/main.cpp` |
| What a place server, its players without a person and its load test tell | `engine/fledge/place_report.fdg`, called through `engine/fledge/PlaceReport.h` | The same in `apps/place/{main,PlaceSim}.cpp` |
| What a match without a screen tells: the state of players, benches of ways and groups, the profile | `engine/fledge/headless_report.fdg`, called through `engine/fledge/MatchReport.h` | The same in `apps/headless/main.cpp` |
| The card of commands of a match: which pages it has, where each button lies; the frame of a choice, flags, strokes, rings, lines and hints over the picture | `engine/fledge/{client_card,client_marks}.fdg`, called through `engine/fledge/ClientMarks.h` | The same in `apps/client/ClientUi.cpp` |
| The ZIP that the page of `examples/ui-sprites` gives | `engine/fledge/zip_store.fdg` | The same in `examples/ui-sprites/generator.cpp` |
| The settings of a place that its server reads from the scene, and how much it sends | `engine/fledge/place_config.fdg`, called through `engine/fledge/PlaceSettings.h` | The same in `apps/place/PlaceServer.cpp` |
| What a player can do at the doors of a city with an economy: the nearest door, titles and deals | `engine/fledge/city_deals.fdg`, called through `engine/fledge/CityDeals.h` | The same in `apps/client/ClientCommerce.cpp` |
| Online play in the client: the file with the player's name, rows of queues, rooms and seats, who may start; clocks | `engine/fledge/lobby.fdg`, called through `engine/fledge/Lobby.h` | The same in `apps/client/{Lobby,ClientUi}.cpp` |
| Which models a map needs before its first picture, the order of the others, how far the loading is | `engine/fledge/load_plan.fdg`, called through `engine/fledge/LoadPlan.h` | The same in `apps/client/ClientLoading.cpp` |
| The picture of the forest that `nemi_evolve_forest_demo --svg` writes | `engine/fledge/ecology_page.fdg` | The same in `EvolveForestDemo.cpp` |
| Mechanics that a game turns on: reading their settings, bags with stacks and what is worn, where a building may stand, keys and what is picked | `engine/fledge/{gameplay_settings,gameplay_spec,bag_rules,place_grid,picks}.fdg`, called through `engine/gameplay/*.h`. `gameplay_spec.fdg` comes from `tools/libraries/generate_gameplay.py` | The same in these headers; `Configuration.h` had a reader of 800 lines |
| Sticks, buttons and gestures on a touch screen; settings for players who see or hear less | `engine/fledge/{touch_screen,player_access}.fdg`, called through `engine/gameplay/TouchAccessibility.h` | The same in this header, and the package `libraries/fledge/controls` |
| Zones behind doors and the proof that nobody gets stuck | `engine/fledge/zone_graph.fdg`, called through `engine/strategy/ZoneGraph.h` | The same in this header |
| What the check for dead ends tells about a map: the report and a picture of each way to get stuck | `engine/fledge/softlock_report.fdg`, called through `engine/fledge/SoftlockLook.h` | The same in `engine/game/SoftlockMap.cpp` |
| How a map becomes the model of that check: triggers, the block "softlock", gates, places | `engine/fledge/softlock_map.fdg` | The same in `engine/game/SoftlockMap.cpp`, which now answers about the grid of the match |
| What the engine adds to the rules "progression": perks of bullets, variants of weapons, orbs, summons | `engine/fledge/progression_rules.fdg` | The same in `engine/game/ProgressionData.cpp` |
| Campaigns of provinces and armies: reading, saving, orders, battles without a match, maps of battles, the machine as a player | `engine/fledge/campaign.fdg` | The same in `engine/game/Strategic.cpp`, which keeps the World and plays battles as matches |
| The program `nemi_glsl_webgpu_spv`: GLSL to SPIR-V that Tint can write as WGSL | `tools/webgpu/fledge/*.fdg`, a library of its own | `tools/webgpu/glsl_webgpu_spv.cpp`, now only the start of the program |
| Projects of older engines, `nemibuild --migrate`: which files are looked at, the include graph of the rules, reading, writing, the reports | `apps/editor/fledge/{project_migrate,project_steps,old_names}.fdg`, called by `tools/migrate/ProjectMigrate.cpp` | The same in `ProjectMigrate.cpp` |
| Texture atlases of a build: frames, copies, groups, pages, counts | `apps/editor/fledge/atlas_build.fdg` | The same in `tools/atlas/AtlasBuild.cpp`, which reads pictures and writes the files |
| The program `nemimcp`: its options, the protocol, the link to the editor, how it finds and starts Studio | `tools/nemibuild/fledge/mcp_server.fdg` | The same in `tools/mcp/main.cpp`, which keeps the socket, the start of a program and the workspace |
| Settings of single files of a build, textures by astcenc and Compressonator | `apps/editor/fledge/{file_rules,texture_files}.fdg` | The same in `tools/nemibuild/{FileRules,TextureCompress}.cpp`, which keep PNG, the pack and the start of an encoder |
| The content of a build as a pack: which files go in, imports, the choice of size and split packs, keys, the reports; the pack folder and the audio profile | `tools/nemibuild/fledge/content_pack.fdg` | The same in `tools/nemibuild/main.cpp`, which keeps the pack writer, the atlas, the sounds and the import of models |
| Sounds of a game in a build: reading, choosing and writing each file | `apps/editor/fledge/audio_files.fdg` | `convert` of `tools/audiopack/AudioPack.cpp`, which keeps decoding, the Vorbis coder and copying of a game folder |
| Copies of one model from a glTF file that has them in one mesh | `tools/renderbench/reinstance.fdg`, started with `tools/fledge/run.py` | `tools/renderbench/reinstance.cpp` |
| Grown trees, tufts of grass and their close-ups as GLB; packs of rocks as glTF | `tools/terrain/plant_files.fdg`, `plant_glb.fdg`, `rock_files.fdg`, `gltf_folder.fdg`, started with `tools/fledge/run.py`; `draft_glb.fdg` | `plants.cpp`, `PlantGlb.h` and `rocks.cpp` of `tools/terrain` |
| `nemi_lod_simplify` and `splatconv`, programs that a build makes | `tools/programs/fledge/lod_simplify.fdg`, `splatconv.fdg` in a library of its own, `nemi_tools_fdg` | `tools/models/lod_simplify.cpp`, `tools/splat/splatconv.cpp` |
| Sheets of pictures for the UI of a game: recipes, plan, gallery, words of `nemi_ui_sprites` | `apps/editor/fledge/ui_sprites.fdg` | `tools/art2d/UiSprites.cpp`, which keeps the artwork, decodes it and writes the files; `UiPaint.*`, `UiControls.*` are gone |
| `inspect_spfx` and `human_fixture`, programs that checks on GitHub make | `tools/programs/fledge/inspect_spfx.fdg`, `human_fixture.fdg` | `tools/spectrafx/inspect_spfx.cpp`, `tools/gamecore_human_fixture.cpp` |
| The clocks of threads against the clock on the wall | `tools/clock_sanity.fdg`, starts with `run.py` | `tools/batching-thread-clock-sanity.cpp` |
| Texts of a running game in the language of its player: which language, where a text is looked up, plural forms, tables | `engine/fledge/game_texts.fdg`, tests of tables `string_table_tests.fdg` | C++ of `engine/i18n/{Localization,GameLanguage,Translation,SourceStrings}.cpp`; `Localization` only holds the object |
| `nemi_meta_service` and `nemi_meta_validate`: the services of a game for a host, the check of their definitions | `tools/programs/fledge/meta_programs.fdg` | `tools/meta/{service_main,validate}.cpp` |
| The check of `asset-licenses.json` in `nemibuild` and in the tests | `tools/nemibuild/fledge/asset_licenses.fdg` | `checkLicenses` of `tools/nemibuild/main.cpp`, `tests/asset_license_audit.cpp` |
| The house of `demos/sound-rooms`: walls, doors, the walk, when things sound; the bench of `demos/melting`: its shapes, what a ray meets, how much is solid | `demos/shared/fledge/{house,bench}.fdg` | The same in `House.cpp` and `Bench.cpp` |

Readers of the rules of a game in `engine/fledge/game`, for the match in Fledge; nothing in C++ calls them. They share `rule_book.fdg` and give the
rules as the systems of the match hold them: `encounters_reader`, `arsenal_reader`, `direct_control_reader`, `commerce_reader`, `career_reader`,
`traffic_reader` (with services, citizens and gangs), `script_commands` ("commands"). `live_edits.fdg` and `rules_tuning.fdg` are the edits of a running match
for Studio. For the end of the port: reading takes 1.5 times as long as the C++ (traffic, 60,000 rules with their JSON: 1.27 s instead of 0.83 s).

## Ready, waits for its callers

- `engine/gameplay/Configuration.h`: gameplay_settings.fdg and gameplay_spec.fdg hold all sections, typed declaration order, defaults, validation and project results. Actor modes and library startup share the loaded settings. [Checks](../agent-handoffs/fledge-clients-gameplay-project.md).
- `engine/strategy/ZoneGraph.h`: `zone_graph.fdg` (validation, directed moves, unsigned command order, checkpoints and softlock proofs)

The [standalone presentation example](../agent-handoffs/fledge-world-library-app.md) runs outside the match.

- `examples/native/libraries/AppConsumer.cpp`: `game/library_app.fdg`, `app_screens.fdg`.

The [v8 headless installer](../agent-handoffs/fledge-apps-library-demo.md) uses these ports. Native consumers and the C++ fallback still need the example sources.

- `examples/native/libraries/LibraryDemo.cpp`: `game/library_demo.fdg`, `game/library_startup.fdg`.
- `examples/native/libraries/BotConsumer.cpp`: `game/library_bots.fdg`.
- `examples/native/libraries/ActionBotsConsumer.cpp`: `game/library_spawn.fdg`, `game/library_combat.fdg`, `game/library_senses.fdg`, `game/library_action_bots.fdg`, `game/library_objectives.fdg`, `game/library_weapons.fdg`, `game/library_narrative.fdg`, `game/library_interaction.fdg`, `game/library_cinematic.fdg`.
- `examples/native/libraries/SystemsConsumer.cpp`: `game/library_workshop.fdg`.
- `examples/native/libraries/Workshop.h`: `game/library_workshop.fdg`.
- `examples/native/libraries/CardsTurnsConsumer.cpp`: `game/library_cards_turns.fdg`.
- `examples/native/libraries/EncounterConsumer.cpp`: `game/library_encounter.fdg`.
- `examples/native/libraries/ProductionSurvivalConsumer.cpp`: `game/library_production_survival.fdg`.
- `examples/native/libraries/ProgressionConsumer.cpp`: `game/library_progression.fdg`.
- `examples/native/libraries/PuzzlesConsumer.cpp`: `game/library_puzzles.fdg`.
- `examples/native/libraries/VehiclesSportsConsumer.cpp`: `game/library_vehicles.fdg`.
- `examples/native/libraries/ToolkitConsumer.cpp`: `game/library_toolkit.fdg`, `runtime_toolkit.fdg`, `staged_value.fdg`.

- `engine/sim/CameraComponents.h`: `world_cameras.fdg` and `game/camera_scene.fdg` supply camera, output, update and texture dependencies for `camera_order.fdg`.
- `engine/sim/CameraSceneAsset.h`: `game/camera_scene.fdg` validates and publishes version 1 assets through `game/scene_hierarchy.fdg` and writes authored data.
- `engine/sim/CameraProjectLoader.h`: `game/camera_scene.fdg` reads the project camera file through `fs` at the caller's request.

- `engine/game/ObjectDeformation.h`: `game/object_deformation.fdg`, `game/deformation_reader.fdg` and `game/saved_parts.fdg` validate, publish and persist control snapshots.
- `engine/game/DeformationCollision.h`: `game/match_setup.fdg` and `game/deformation_collision.fdg` prepare bodies and sample directional and swept contact.

- `engine/game/StrategicDiplomacy.h`: `campaign_treaties.fdg` and `campaign.fdg` expose the treaty state and operations.
- `engine/game/StrategicDiplomacy.cpp`: `campaign_treaties.fdg` owns orders, trade, passage, validation, serialization and turn changes.
- `engine/game/RoutesData.cpp`: `routes_data.fdg`, `game/routes_data.fdg` and `game/route_setup.fdg` share route definitions, packets and geometry.
- `engine/game/Lanes.cpp`: `game/lanes.fdg` matches endpoints and orders lanes stably by absolute offset.
- `engine/game/GameQueries.h`: the standalone game stores optional rules in `core.rules` and uses the existing [query owners](../agent-handoffs/fledge-clients-route-queries.md).

- `apps/battle/HeroDuel.h`: `game/battle_duel.fdg` and `hero_duel.fdg` own setup, commands, state, rollback and results.
- `apps/battle/UnitBattle.h`: `game/battle_project.fdg` exposes the project, map overrides, patch and bot periods. Scripts use compiled rule bindings.
- `apps/battle/BattleLoad.h`: `battle_options.fdg`, `game/battle_load.fdg` and `game/battle_duel_host.fdg` expose the host, settings, metrics and reports for fixed lockstep.

- `examples/native/income/Income.cpp`: `game/resource_goal.fdg`, `game/native_system.fdg` and `game/project_modules.fdg` for the static and live settings.
- `examples/native/mechanics520/native/Workshop.cpp`: `game/workshop_module.fdg` in the project registry.
- `examples/native/mechanics520/WorkshopIntent.h`: `game/example_intents.fdg` selects among offered script commands.
- `examples/native/transmute/TransmuteIntent.h`: `game/example_intents.fdg` proposes a mass transfer. Execution remains with the command owner.
- `examples/native/universal_ai/native/DirectorDelivery.h`: `game/director_delivery.fdg` and the existing encounter gates.
- `examples/native/universal_ai_director/native/DirectorModule.h`: `game/director_module.fdg` stores and validates challenge and alliance progress.
- `examples/native/world_processes/WorldProcessesModule.cpp`: `game/process_module.fdg` in the project registry.
- `examples/native/world_processes/planet-demo/native/WorldProcessesModule.cpp`: the factory delegates to the demo's `project_native.fdg`. The optional physics host in `PlanetDemoModule.h` still requires native code.

- `engine/game/Strategic.cpp`: `campaign.fdg`, `game/strategic.fdg` and `game/strategic_match.fdg`.
- `engine/game/Strategic.h`: `game/strategic.fdg` and `campaign.fdg`.

- `engine/game/Tiles.cpp`: `tile_maps.fdg`, `game/tiles.fdg`, `game/tile_layers.fdg` and `game/battle_map.fdg`.

- `engine/game/Commerce.cpp`: `game/commerce.fdg`, `game/commerce_reader.fdg`, `game/town_setup.fdg` and `game/carrying_over.fdg`.
- `engine/game/Career.cpp`: `game/career.fdg`, `game/career_reader.fdg`, `game/town_setup.fdg` and `game/carrying_over.fdg`.

- `games/voxel-sandbox/native/Project.h`: `game/voxel_server.fdg`
- `games/voxel-sandbox/apps/server.cpp`: `game/voxel_server.fdg` and the voxel server Fledge entry point.

- `games/voxel-sandbox/native/VoxelSession.cpp`: `game/voxel_session.fdg`, `game/voxel_replication.fdg`
- `games/voxel-sandbox/native/VoxelSession.h`: `game/voxel_session.fdg`

- `games/bunker-wars/native/bw-ai/BwAI.h`: `game/bw_ai_profile.fdg`, `game/bw_ai_config.fdg`, `game/bw_ai_scripts.fdg`, `game/bw_ai_state.fdg` and `game/bw_ai_world.fdg` own the profiles, lookup, scripts, bot and battle state.
- `games/bunker-wars/native/bw-ai/BwAIInternal.h`: `game/bw_ai_controller.fdg`, `game/bw_ai_rank.fdg` and `game/bw_ai_commands.fdg` supply the update context, decisions and command hooks.
- `games/bunker-wars/native/bw-ai/BwAIFledge.h`: `game/bw_ai_world.fdg` supplies the project's battle rows directly to the typed planners in both numeric modes.
- `games/bunker-wars/native/bw-ai/BwAIModule.cpp`: the BW project's project_native.fdg installs the version-one module and project_ai.fdg registers the policy.
- `games/bunker-wars/native/bw-ai/BwAI.cpp`: `game/bw_ai_controller.fdg`, `game/bw_ai_worker.fdg`, `game/bw_ai_state.fdg`
- `games/bunker-wars/native/bw-ai/BwAIData.cpp`: `game/bw_ai_json.fdg`, `game/bw_ai_profile.fdg`, `game/bw_ai_scripts.fdg`, `game/bw_ai_config.fdg`
- `games/bunker-wars/native/bw-ai/BwAIScript.cpp`: `game/bw_ai_script_run.fdg`
- `games/bunker-wars/native/bw-ai/BwAIBots.cpp`: `game/bw_ai_bots.fdg`
- `games/bunker-wars/native/bw-ai/BwAISkills.cpp`: `game/bw_ai_skills.fdg`
- `games/bunker-wars/native/bw-ai/BwAIWorld.cpp`: `game/bw_ai_world.fdg`, `game/bw_ai_environment.fdg`, `game/bw_ai_commands.fdg`, `game/bw_ai_rank.fdg`

- `demos/selection-targeting/native/SelectionRules.cpp` uses `game/selection_rules.fdg` in standalone matches. Native project builds still link the factory.
- `demos/campaign-encounter/native/EncounterRules.cpp` uses `game/outpost_rules.fdg` in standalone matches. Native project builds still link the factory.
- `demos/fog-memory/native/FogTour.cpp` uses `game/fog_tour.fdg` in standalone matches. Native project builds still link the factory.
- `demos/order-upgrade/native/CourtyardRules.cpp` uses `game/courtyard_rules.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/action-rpg/native/GameRules.cpp` uses `game/wave_rules.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/city-builder/native/GameRules.cpp` uses `game/resource_goal.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/colony/native/GameRules.cpp` uses `game/resource_goal.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/idle/native/GameRules.cpp` uses `game/resource_goal.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/moba/native/GameRules.cpp` uses `game/wave_rules.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/survival/native/GameRules.cpp` uses `game/resource_goal.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/survivors/native/GameRules.cpp` uses `game/wave_rules.fdg` in standalone matches. Native project builds still link the factory.
- `examples/genres/rts/tower-defense/native/GameRules.cpp` uses `game/wave_rules.fdg` in standalone matches. Native project builds still link the factory.
- `examples/native/universal_ai/native/WaypointModule.cpp`: waypoint_module.fdg, waypoint_learning.fdg and waypoint_capture.fdg in `engine/fledge/game`. Native project builds still use the factory.
- `examples/native/universal_ai/native/WaypointModule.h`: waypoint_module.fdg in `engine/fledge/game`. Native project builds still use the factory.
- `examples/native/universal_ai/native/WaypointPolicy.h`: waypoint_module.fdg in `engine/fledge/game`. Native project builds still use the factory.
- `examples/native/universal_ai/native/CollectiveRoute.h`: waypoint_module.fdg and ai_experience.fdg in `engine/fledge/game`. Native project builds still use the factory.
- `examples/native/universal_ai/native/RouteAnalysis.h`: waypoint_analysis.fdg in `engine/fledge/game`. Native project builds still use the factory.
- `examples/native/universal_ai_director/native/DirectorModule.cpp` uses `game/director_module.fdg` in standalone matches. Native project builds still link the factory.
- `apps/battle/BattleLoad.cpp` runs in `game/battle_load.fdg` and `game/battle_duel_host.fdg` for both game hosts. Native callers still use the old code. The Fledge runner rejects invalid dimensions, clocks and float lockstep.
- `apps/battle/UnitBattle.cpp`: `game/battle_project.fdg`, `game/battle_map.fdg`, `game/battle_bot.fdg` serve the load host in `game/battle_load.fdg` and await the native callers
- `engine/data/AssetLicenses.h`: `asset_licenses.fdg` of nemibuild; the editor calls it still
- `engine/data/ProjectKeys.h`: `project_keys.fdg`
- `engine/data/SectionReader.h`: `section_reader.fdg`; for soft ground and heat
- `engine/meta/Backend.cpp`: `meta_client.fdg`
- `engine/meta/Client.cpp`: `meta_client.fdg`
- `engine/meta/Client.h`: `meta_client.fdg`
- `engine/meta/Service.cpp`: `meta_service.fdg`, `Service`
- `engine/game/LiveEdits.cpp`: `live_edits.fdg`, `rules_tuning.fdg`
- `engine/game/LiveRules.h`: `rules_tuning.fdg`
- `engine/game/TrafficCity.cpp`: `traffic_city.fdg`, `traffic_reader.fdg`
- `engine/game/TrafficGangs.cpp`: `traffic_gangs.fdg`, `traffic_reader.fdg`
- `engine/game/ModesData.cpp`: `modes_setup.fdg`
- `engine/game/MapRules.cpp`: `rules_ready.fdg`
- `engine/game/MechData.cpp`: `rules_ready.fdg`
- `engine/game/MechEconomy.cpp`: `story_setup.fdg`
- `engine/game/Triggers.cpp`: `story_setup.fdg`
- `engine/game/Sensors.cpp`: `sensor_setup.fdg`, `sensors.fdg`
- `engine/game/Skills.cpp`: `dungeon_setup.fdg`
- `engine/game/EnvironmentData.cpp`: `weather_setup.fdg`
- `engine/game/RaidData.cpp`: `raid_setup.fdg`
- `engine/game/SharedMatch.cpp`: `match_setup.fdg`, `shared_match.fdg`
- `engine/game/TrafficCommute.cpp`: `traffic_commute.fdg`
- `engine/game/TrafficPopulation.cpp`: `traffic_setup.fdg`, `traffic_population.fdg`
- `engine/game/TrafficRoads.cpp`: `traffic_roads.fdg`
- `engine/game/gen/MapGen.cpp`: `map_made.fdg`
- `engine/assets/ui/lib/meta.lua`: `engine/ui/fledge/menus.fdg`; goes with the Lua of games
- `engine/game/GroundMap.cpp`: `matter_setup.fdg`
- `engine/game/HeatMap.cpp`: `matter_setup.fdg`
- `engine/fluid/Liqua.h`: `liquid_world.fdg`
- `engine/fluid/LiquaData.h`: `liquid_plan.fdg`; the editor writes and previews volumes with it still
- `engine/fluid/LiquaEcs.h`: `liquid_world.fdg`
- `engine/fluid/LiquaFlip.h`: `liquid_world.fdg`
- `engine/fluid/LiquaFlood.h`: `liquid_world.fdg`
- `engine/fluid/LiquaFloodScene.h`: `liquid_plan.fdg`
- `engine/fluid/LiquaInstall.h`: `liquid_setup.fdg`
- `engine/fluid/LiquaLattice.h`: `lattice_world.fdg`
- `engine/fluid/LiquaLatticeEcs.h`: `lattice_world.fdg`
- `engine/fluid/LiquaNereid.h`: `liquid_world.fdg`
- `engine/fluid/LiquaZone.h`: `liquid_world.fdg`
- `engine/world/ground/GroundEcs.cpp`: `ground_world.fdg`
- `engine/world/ground/GroundEcs.h`: `ground_world.fdg`
- `engine/world/heat/HeatEcs.cpp`: `heat_world.fdg`
- `engine/world/heat/HeatEcs.h`: `heat_world.fdg`
- `engine/world/nereid/NereidFloodRouting.h`: `water_world.fdg`

## The start of a match

`engine/fledge/game/match_setup.fdg`: `begin(Wish)` makes a match (`match_run.Run`) out of the texts of the rules and of the map, ready for its
first step, with the systems of a step in their order and the parts that a save keeps by name. The parts are `*_setup.fdg` beside it; the rules themselves come from `rules_ready.fdg` (what extends, designs, the say of the map) and
`rules_match.fdg` (out of the rows of the readers). Nothing calls it before the host of a match is Fledge.

- Compared with the C++: the state of the whole match, word by word, after each of 21 parts and at the end, on every map of the 36 templates and of the games in
  `demos`, `examples` and `tests` that begins in C++ (108 maps, seed 7): the same.
- `matter_setup.fdg` is the heat ("heat") and the soft ground ("ground") of a map on `heat_world.fdg` and `ground_world.fdg`, `nature_setup.fdg` its nature
  ("physis") on `nature_map.fdg`. They live on the entities of the match (`g.world`) and are kept in saves by `persistent_ecs.part`.
  240 random maps with all three, 120 steps each: the checksum of the match after every step is that of the C++, or the refusal is the same. A tool that
  changes one component of a live entity (`Schema.put`) is refused for these parts: the editor does so only to components of the C++ match yet.
- As ever the air above matter that melts (`"climate"`) is looked up as if a cell of the climate were one metre wide: `kelvins` in `nature_setup.fdg` keeps
  what `HeatMap.cpp` does. Mending it changes maps that exist.
- `liquid_setup.fdg` is the liquid ("liqua") of a map: `liquid_plan.fdg` reads and builds its volumes, `liquid_world.fdg` moves them (steps, nozzles, drains, bodies,
  zones of particles, the way into NEREID and its flood), `water_world.fdg` holds the bodies of NEREID and the flood. Steps on the GPU (`liquid_steps.fdg`) come in
  through `Elsewhere` of `liquid_world.tick`; a match gives none yet.
- Not in it: `TransmuteBody` of a map; what Lua of a game does when it is loaded (hooks of fields); components of the client on
  things of the map (video, splats), which `Played.placed` is for; the systems of the water of seas on planets.
- A host with a world of its own (characters, blocks) is a function in `Wish.host`; it adds its systems itself.

## View scripts

How to write one: [scripting](../scripting.md#view-scripts-in-fledge).

- `tools/fledge/scripts.py` puts all scripts and the six modules into one program and compiles it to C: `engine/fledge/scripts/generated`,
  target `nemi_scripts`. It needs the compiler of `generated/VERSION`. Run it after a change of a script; `--check` tells whether it is due.
- `nemibuild` runs it for the scripts of a project and gives CMake the folder in `NEMI_SCRIPTS_DIR`. A demo of this repository needs no compiler.
- The game finds a script by a hash of its text. A text that was not compiled in is named in the log and does not run.
- `Host.h` lists the functions of the host once; `Host.c` calls them through a table, because on MSVC the scripts are a DLL.
- Several scripts and Lua scripts can run side by side. Without Lua scripts the match opens no Lua VM.

- `native.snapshot("module")` gives what a native module shows to this player (`NativeModule::viewSnapshot`). The tree stays in the host; a
  script holds numbers for places in it, which end with its call. Nothing is parsed or copied for parts that it does not read.
- `view.send("id", values, units)` takes the values in the order of the rules, not by name; a point is two of them.

Documents of a match: the values of `ui.set` are JSON in `engine/ui/MatchDocuments.cpp`, which RmlUi reads as the data model `script` without
Lua. `documents.fdg` is in the same program as the scripts, for every game, and decides which document shows. The Lua table `scriptui` and
`scripthost` of the UI Lua are gone; nothing in this repository used them.

Menus: `nemi_menus_fdg` is a library of its own (target `nemi_menus`). The profile, the history of screens and the shop live there, once for
scripts and the host. A game's Lua asks through `ui`, `profile` and `shop`, and its documents, `ui/main.lua` and hooks work as before.

- What asks leave in the memory of the library goes every 512 asks: the host takes the state as text, frees the whole memory and opens the menus
  again with it. 75 000 changes of a profile, saves and screens add nothing.
- The tables `profile.data` and what `profile.get` gives stay the same ones for Lua. When a game has one, the host compares it before each
  ask and passes on what the game changed in it.
- Values of the model `meta` that the menus own (`profile`, `params`, `menu`, `screen`, `shop`, `game`, `safe`, `safeStyle`) are JSON in the host.
  Keys of the game and `state` stay with RmlUi's Lua plugin, which adds them to the same model. `call`, `open`
  and `back` of documents come to the host: a function of the game's Lua goes first, then an action of the menus. They work without a Lua state.
- Numbers of a profile are 64-bit floats: whole ones are exact up to 2^53.

`fledge_game_menus` plays a game of the screen templates and one of the wizard kit, then the templates without a Lua state. Its arguments are the
old `meta.lua` and the folder of the old templates with scripts: then it compares each step and 400 clicks and events by chance with them.
Copies of the old templates in games do the same as before in the same order. The new templates look the same and leave the same profile; they
save it at most twice for a won match where the scripts did it four times or more. Microseconds, Linux x64, GCC, Release:

| | Templates | Old templates, Lua | Wizard kit | Lua |
| --- | --- | --- | --- | --- |
| A change of the profile | 12 | 27 | 50 | 65 |
| A screen and back | 27 | 32 | 66 | 72 |
| `ui.current()` and `profile.get` | 0.35 | 0.55 | 0.32 | 0.51 |
| A click on a tab of the shop with the next update | 99-128 | 101-123 | | |

The click by itself takes 1.6-2.0 us, 0.3 more than the script did; the update after it takes the rest.

The kit of the wizard: a game with `ui/wizard.json` whose documents have `menu="..."` gets `wizCur`, `wizLevels`, `wizUpgrades`, `wizDaily`, `wiz` and
`wizResult` from the menus. Games made earlier carry their own `wizard_meta.lua` and work as before. Its view scripts use `view.menu(action, values)`
and `view.data(name)` (actions and values of the menus), `view.translate(key)`, `game.idle` and `game.supply`, and `state.value(s, name)`: the table `state` of the simulation
scripts, read anew only when it may have changed. `scripts.py` puts the scripts of the kit into every build of the engine.

- 7500 clicks and events by chance leave the same profile, values and requests as the Lua before, once two faults of it are mended there too: the button
  that doubles a reward stayed after it had, and two clicks before the ad had answered gave the reward twice.
- A change of the profile takes 32 us (Lua 86), a screen and back 62 us (90), a frame of the hints 80 ns (283), of the tutorial 55 ns (130).
- The kit ships `tutorial.lua` and `meta_bonus.lua` as simulation scripts. The [compiled tutorial](../agent-handoffs/fledge-clients-wizard-tutorial.md) reads the step table emitted by the wizard.

`fledge_game_menus` compares the kit when its third argument is the folder of the old one.

Not there yet: most `game.*` queries, pictures and transforms in `view.draw`, `view.draw_ground`,
`entity_fx`, animation, paint layers, controls, progression, UI Lua (`ui/*.lua`), modules of a project's own, a changed script without a new
build. Those scripts stay Lua.

## Measurements and differences

`fledge_view_scripts` plays each demo; with a folder of the old Lua as its second argument it compares every request of the
two and their time. Requests are the same. One frame, Linux x64, GCC, Release:

| Script | Fledge | Lua |
| --- | --- | --- |
| orders, controls (no work in a frame) | 13-16 ns | 13-18 ns |
| distance | 37-47 ns | 416-511 ns |
| gallery | 32-40 ns | 48-59 ns |
| speech, while it speaks | 1.3 us | 7.8 us |
| community (three workers, links, journal) | 11-14 us | 26-34 us |

- Numbers that `speech` shows with two decimals round a tie up; Lua rounded it to even.
- A script has no budget of instructions: a loop without an end stops the game. Lua stopped the script.
- The memory of a script grows by about 14 bytes a frame, 3 MB in an hour at 60 frames, and is freed at the end of the match.

## Bunker Wars

[Standalone controller](../agent-handoffs/fledge-apps-bw-controller.md) now reads the project binding and supplies battle rows in Fledge. Native builds still need the old controller and ABI declarations. Compare both builds with [Twin Valleys](../agent-handoffs/fledge-sim-headless-bw.md) before deleting the native sources.

The game has a library of its own, `nemi_bunker_wars_fdg` (`games/bunker-wars/fledge`, target `nemi_bunker_wars_fledge`), as its player
is a native module and not a part of the engine. `BwAIWorld.cpp` reads the battle from the simulation and gives it as rows; the Fledge code
answers with orders, and `BwAI.cpp` and `BwAIBots.cpp` turn them into commands and keep the clocks and tasks of the players.

- 48 matches (four sets of rules, six pairs of players, two seeds) gave the same commands, the same saved states of the players every 20
  ticks and the same final checksum as the C++ before. So did 160 matches of Bishop and Ashley with random points, profiles and triggers,
  and 301 matches with random skills, effects and points, in which every skill that can fire did,
  and 300 matches with random triggers, openings, conditions for giving up and the test attack of map 11001.
- Kept as they were: Panic and IgnoreDefence never fire (they wait for an ally among the attackers, of whom only enemies are noted),
  IncreaseUnitsSpeed neither. BreakAllMagic looks for `buff` and `debuff` among the tags of types and not of statuses, so it fires
  only when a type has them too.
- The table of routes was made anew at every tick, because the module waited for `lanesDirty` to go, which nothing clears. Now it stays
  until the lanes change, and what a tower reaches is measured again when its range changes.

| Microseconds, x64, GCC, Release | C++ before | C++ with the table kept | Fledge |
| --- | --- | --- | --- |
| Both players, one tick | 475 | 54 | 51 |
| State of the map | 2.4 | 2.0 | 3.1 |
| Orders of AI6 | 179 | 10.8 | 6.1 |
| Matches of Bishop and Ashley, both players, one tick | 404 | 48 | 39 |
| Skills of one player, one tick (two sets of matches) | 1.5, 2.1 | | 1.6, 1.9 |
| Triggers of one player, one tick, on a map that has them | 0.50 | | 0.66 |

Still C++: the state of the players and how it is saved, what a skill does as read from the rules (`BwAISkills.cpp`) and the reader of the
settings (`BwAIData.cpp`).

## The demo anatomy-fps-spas

A library of its own as well, `nemi_anatomy_fdg` (`demos/anatomy-fps-spas/fledge`, target `nemi_anatomy_fledge`). Things have names:
`models.fdg` puts weapons, bodies and pieces together from the shapes of `shapes.fdg`, `arena.fdg` has the boxes of the yard, `surfaces.fdg`
the materials. `Drawn.cpp` turns what comes back into models, pictures and sounds of the engine.

- Pictures are the same bytes as before, corners the same numbers (one differs by 3e-8). Samples of sounds differ by at most 1 of 32 000,
  breaking glass by up to 6: its tones of thousands of turns were rounded before.
- `poses.fdg` gives moves of joints by number, `JointMoves.h` puts them on a pose. `doll.fdg` has the bodies for the physics,
  `walking.fdg` and `yard.fdg` the ways of three kinds of enemies and what stops them, `loose.fdg` what flies, `spatter.fdg` what comes off,
  `shots.fdg` and `armoury.fdg` the weapons. Rows of numbers lie in the structs of C++ and are changed there.
- `cuts.fdg` sorts the triangles of a skin into 14 zones and three pieces of each, `wounds.fdg` presses in, colours and cuts away the corners
  around a hit and places what lies on it, `things.fdg` has the ray at a pane or a wall, what flies from it and the lines around zones,
  `air.fdg` the sky and the lamps. The joints of zones have one list of names now; there were two that differed in shoulders, eyes and toes,
  which gave the same zones, as the joint above such a joint is in both.
- Random numbers are drawn one after another in the order of the text. The C++ before left the order to the compiler where a factor and a
  vector were both drawn, so with GCC its sparks and drops flew elsewhere; with Clang they are the same.
- An ask for the corners, triangles or parts of a thing makes it anew, as only one array comes back from a call.
- `fledge_anatomy` checks sizes, order of corners, the mean of pictures and sounds, and sums over poses, bodies, ways, what flies, shots, the
  weapons in the hands, cuts, wounds, what breaks, what a hit does, and the lines on the screen.

| Milliseconds, once at the start, x64, Release | C++ before | Fledge |
| --- | --- | --- |
| Pictures of the materials, 256x256 | 163 to 195 | 117 to 132 |
| Pictures of the yard | 42 to 48 | 22 to 25 |
| Pictures of the four weapons | 4.3 | 1.7, drawn once for all |
| Sounds | 12.8 to 14.1 | 10.0 to 11.7 |

| Microseconds a call, x64, Release (GCC) | C++ before | Fledge |
| --- | --- | --- |
| Pose of a person, of the machine | 1.25 to 2.0, 0.73 to 1.4 | 1.35 to 1.5, 0.81 to 0.84 |
| Step of who walks, moved out of boxes, a ray among 40 boxes | 0.16 to 0.20, 0.20 to 0.25, 0.35 to 0.44 | 0.21, 0.24 to 0.26, 0.41 |
| 40 sparks, 60 drops, 8 lumps | 0.7 to 1.1, 1.4 to 1.8, 0.7 to 1.1 | 1.2, 1.7, 1.0 to 1.2 |
| The weapon in the hands, a frame | 0.13 to 0.18 | 0.33 to 0.36 |

| Microseconds a call, x64, Clang on both sides | C++ before | Fledge |
| --- | --- | --- |
| A skin cut into zones, 1500 to 20 000 corners | 780 to 920 | 610 to 740 |
| Shoes fitted, lists of a skin by zone (once for an actor) | 96 to 116, 239 to 279 | 89 to 113, 248 to 305 |
| A wound in it, with the search for the place | 15.1 to 17.7 | 13.7 to 17.2 |
| A ray at the pieces of a pane or a wall | 4.1 to 4.4 | 3.4 to 4.4 |
| Zones moved with a body, their lines | 1.9 to 2.1, 9.2 to 10.3 | 1.9 to 2.4, 9.6 to 12.4 |

What is still slower there is the call itself, 0.03 to 0.05 a call: light calls (Fledge PR 87) take that away. A frame has some dozens of them.

- `hurt.fdg` has what follows a hit (limping, falling, how much comes off and how fast), `rules.fdg` the presets, free places, sounds of a knock
  and how things break, `frames.fdg` the matrices of what flies or lies, `screen.fdg` all lists of names, the lines of the panel and the marks in
  the middle of the screen. A line begins with a letter for its colour; `SpasDemoHud.h` only draws them.
- 480 drops and sparks of a frame take 8.3 microseconds, before 10.1.
- Kept as it was: joints whose name contains "ear" belong to the head, and so does "body.forearm.L" of the body without a model file.

Still C++: how ragdolls and shards are bound to the physics, the buttons of the panel, who appears, and the scripted runs.

The JSON files that the demo has inside itself come from the repository when CMake runs (`demos/anatomy-fps-spas/Presets.cmake`), no copy of
them is in the code any more. For a start without files beside the program the style of the buildings is now the one it has with them.

## Pictures of fire and smoke

`examples/spectrafx/flame_pictures.fdg` is one program for the thirteen that were there in C++: pictures, documents and measurements of the
fields of fire and smoke, over the modules `flame_*` of the engine themselves. `tools/fledge/run.py` starts a program that uses modules of the
engine. All pictures, documents and numbers are those of the C++ programs. They take as long, up to a fifth more or less.

## Place servers

Keys, tickets, connections and the replica are still C++. In 400 000 messages, a million visits and 1.5 million looks at a link by chance the answers
are those of the C++ before. The players without a person decide the same from the same random numbers, but draw them from
`random.Pcg` instead of `std::mt19937`: a run with the same seed goes other ways than before, now the same with every standard library.

| Nanoseconds, x64, GCC, Release | C++ before | Fledge | How often |
| --- | --- | --- | --- |
| Address of a connection | 68 | 42 | a connection |
| The first message, written and read | 66, 22 | 160, 37 | a connection |
| An answer of the gate; may it come | 1, 12 | 22, 30 | a connection |
| A look at the link | 2 | 28 | a frame of a client |
| What a player without a person does | 14 | 70 | a tick of each, only in load runs |

What is slower is the way from C++ into Fledge, 20-30 ns a call. It goes when the callers are in Fledge.

## The screen of a character game

Fledge gives marks (a rectangle, a ring, a text with its key) in one call for all that stands over the picture and one for the panel. In 20 000 states
by chance ImGui gets the same vertices, colours and order as from the C++ before; the wall of the zone is the same to 0.3 micrometres. One thing
differs: two clouds of smoke at one place cover the view once, not twice.

| Microseconds, x64, clang on both sides, Release | C++ before | Fledge |
| --- | --- | --- |
| Everything over the picture, two matches | 7.1, 7.2 | 7.4, 7.2 |
| Crosshair and weapon alone | 0.37 | 0.42 |
| The panel, two matches | 6.4, 5.1 | 6.7, 4.9 |
| Buttons on a touch screen | 1.4-1.5 | 1.0 |

## Hosted unit battles

[Battle script bindings](../agent-handoffs/fledge-clients-battle-bindings.md) verify ordered rules and map sources before allocating a match and give each attachment independent compiled rule state.

The [load loop](../agent-handoffs/fledge-clients-battle-load.md) uses the existing match server, clients and simulated datagrams. The [load command](../agent-handoffs/fledge-clients-battle-cli.md) selects the duel or a project in Fledge. The standalone CLI accepts `--rules` with `--rules-project` at build time and an optional `--rules-map`. The updated entry point still needs a built binary comparison for a scripted project.

The move of `apps/battle` is in progress. `game/battle_bot.fdg` queues the steering and taps of `RtsBattleGame::bot`. The timing, random stream and taps agree over 12,800 stationary pilot calls. The two-hero test covers steering. The [project and match stage](../agent-handoffs/fledge-clients-battle-project.md) covers project loading, match creation, rollback positions and results. The network host still owns submission. GPU-TWIN and SIMD exempt for the two scalar deadlines and ordered command appends. Steering uses the existing direct control system. See [battle bot](../agent-handoffs/fledge-clients-battle-bot.md).

## The duel of the battle network

`apps/battle/HeroDuel.h` keeps heroes and bullets as entities and gives them to Fledge as rows. 160 duels of 1 to 8 players, 192 000 ticks with bots and with
commands of any bits, have the checksums, events, places and reports of the C++ before; `fledge_hero_duel` keeps their sums. `engine/net/HeroInput.h`
stays C++ until the directly controlled heroes of the unit games are in Fledge; `hero_input.fdg` has all of it that the duel needs.

| Nanoseconds, x64, clang on both sides, Release | C++ before | Fledge |
| --- | --- | --- |
| A tick of the simulation with 2, 10 players | 375, 3600 | 495, 3570 |
| What a player without a person does, of 2, 10 | 121, 196 | 168, 222 |
| Who has won, 2, 10 players | 56, 96 | 46, 110 |
| A command | 14 | 39 |
| The line of a load run | 1250 | 700 |

What is slower is again the way into Fledge. [PR 87 of Fledge](https://github.com/chromealex/fledge/pull/87) makes it 4 to 8 ns for functions that only compute.

Stage 33, the small rules of `engine/gameplay`, ns each, C++ and then Fledge. To be made faster before 6.0.0:

| What | C++ | Fledge | How often |
| --- | --- | --- | --- |
| Cell of a place | 0.8 | 3.0 | a few for each building |
| May a building of 4 x 4 stand here | 12 | 67 | in a search for a place: hundreds. It goes when `MapGrid::areaBuildable` is in Fledge |
| Put two things into a bag of 10 stacks and take them out | 73 | 345 | when something is picked up |
| A frame of a touch screen with 5 buttons and 2 fingers | 161 | 520 | once a frame |
| Read the settings of a game | 400 | 96 000 | once at the start; most of it is reading the table |

A frame of the gamepad (`fledge_pad_cursor`: 360 000 frames with settings by chance, the same as before) takes 134 ns with 20 things on the screen, 62 in C++.

Files of the client: 60 000 files of ways and 60 000 of matches, good ones and ones with faults, are read and refused with the same words as before, and
what is written has the same bytes. A way of 1801 points takes 9.5 ms (C++ 18), a match of 60 MB is written in 20-25 ms (C++ 90) and read in as long as before.

## The small web demos

One library for all of them, `nemi_demos_fdg` (`demos/shared/fledge`, target `nemi_demos_fledge`). A scene is a file of its own (`softlock.fdg`,
`town.fdg`). It gets what the demo reads from its simulation as numbers and rows and gives back a list of solids of `solids.fdg`: seven times four
numbers for each, as `demo::Piece` lies in memory. `hills.fdg` makes the ground, `meshes.fdg` the shapes that the renderer has no maker for,
`plate.fdg` the plate of sprite-grid, `plants.fdg` what ecology and grown-trees show, `xr_room.fdg` the room of xr-room.
`demos/shared/build.sh` compiles the generated C for the web.

- 1500 steps of each of the 11 scenes with random buttons, three times: the lists are the same; in two of 16 500 pictures one thing that starts
  its way anew does so a frame earlier or later. Nine demos in scripted runs of up to 420 frames: the largest difference in a list is 4e-6, in
  shapes 6e-6.
- The ground takes its noise from the package `noise`, and its slopes from there too, not from four more heights around each corner: they
  differ by 0.0007 in the mean and 0.024 at most.
- The plate of `sprite-grid` (36 sheets with up to eight dents) and its painted picture are the same to the bit; so are 400 scripted frames
  of the hands in `xr-room`, 20 000 rays in its room, the pictures of its camera and depth, and the texts of its panels. Scripted native frames
  of sprite-grid, grown-trees, ecology and xr-room are the same to the pixel.
- `fledge_small_demos` checks the number of solids and a sum for every scene, shape and ground.

| x64, Release (GCC) | C++ before | Fledge |
| --- | --- | --- |
| The 11 scenes, one picture of each, microseconds | 52 to 64 | 39 to 45 |
| The ground, once at the start, milliseconds | 24.8 to 25.4 (102 to 129 with the noise of the package) | 23.7 to 31.8 |
| The plate of `sprite-grid` after a change, milliseconds | 0.48 to 0.53 | 0.46 to 0.48 |
| Its painted picture, once at the start, milliseconds | 16.8 | 15.6 |

Still C++: the simulations, texts and controls of the demos, and what puts lists into the renderer.

## The examples of breaking things

A library of their own, `nemi_wreck_fdg` (`examples/destruction/fledge`, target `nemi_wreck_fledge`). `tower.fdg` has the buildings, `joints.fdg`
which parts hold on to each other and what a joint bears, `car.fdg`, `gate.fdg`, `aim.fdg` the player, `picture.fdg` the rest of the picture.
`Rows.h` turns lists into rows and back.

- Four runs of the building with and without `--layout`: the same checksum and the same `--export` file, byte for byte, with up to 13 550
  pieces. 150 pictures of it and 60 of the gate are the same to the pixel. The start takes as long as before (1.41 to 1.51 s, 1.42 to 1.60 s).
- `fledge_wreck` checks a sum for every list.

Still C++: solids cut by planes and load paths come from the engine (`engine/destruction`), the run itself, `--export`, and the check of a
frame without some parts (`NEMI_SHATTER_ANALYZE`).

## Maps from a seed

`engine/fledge/{map_request,map_build,city_build,planet_build,map_maker}.fdg` read a request and write the document of the map; `engine/game/gen/MapGen.cpp`
answers their questions about a grid (is this cell free, how long is the way) and starts the match that shows how far apart players on a planet are.

- 20 000 random requests (flat maps, cities, planets, blocks `generate`, wrong settings) against the C++ before: the same documents and the same
  refusals, byte for byte. 12 000 sets of "before a match" as well.
- 5000 requests take 18.8 to 20.2 s, in C++ 20.0 to 21.5 s.
- `fledge_map_requests` checks a digest of 72 requests that the C++ gave.

## Progression, dead ends, campaigns

Times are from the Linux container, x64, old C++ against now; the same random documents went to both.

- Rules "progression": 122,000 documents, 39,000 of them sound, 0 differ, texts of errors included. 78 against 97 us each.
- Models of the check for dead ends: 13,500 maps, 0 differ. 61 against 69 us each.
- Campaigns: 72,000 documents, 37,000 campaigns with 2.7 million orders, saves and questions compared after each round, 0 differ; and 2,300 battles
  that were played as matches. A document with all its orders takes 1.41 against 1.57 ms.
- An order gets all of a campaign as one list of numbers and gives back what changed. If battles are played as matches, it stops at the first one without a
  result; the host plays it and gives the order again with the results so far.
- Differences of campaigns: numbers of all types of units are read when a campaign begins, so a broken one is refused there and not in the first save or
  battle. If a match cannot begin, the campaign stays as it was; before, the army had lost its move. Faults in "diplomacy" of a document come as
  `std::runtime_error`, with the same text.
- Slower than before, for the end of the port: all three, by an eighth to a quarter.

## Maps with planets

`engine/fledge/world_block.fdg` reads the block "world" of a map: the bodies, their corners with the seams between faces, the flags, levels and fields
of the cells, and where a position on a body is. `engine/game/Planets.cpp` puts it into the grid.

- 50,000 random maps, a third of them sound and the rest wrong in 20 ways: grid, bodies, places of units and texts of errors are the same, bit for bit.
- Slower than before, for the end of the port: a match set up from such a map takes 0.61 against 0.48 ms.
- Still C++ here: the sea, the bounds of a planet and the systems of a match.

## The command assetpipe

`tools/nemibuild/fledge/asset_command.fdg` (library `nemi_build_fdg`): the line, the order of steps, unpackers and all texts, for people and as JSON.
`tools/assetpipe/main.cpp` answers what it asks of packs and atlases.

- 9,300 random commands of all kinds against the program before, among them wrong lines, broken packs and split ones without a part: the same
  output, codes to end with and files, byte for byte. As fast as before, 8.5 ms a command.
- Not compared on Windows.

## Shaders for WebGPU

`nemi_glsl_webgpu_spv` is a program in Fledge that calls glslang through its C interface. `GlslangHost.h` is for Windows with MSVC, where the Fledge
code is a DLL.

- 1,100 random programs against the one before, among them 137 shaders of the engine, changed texts and wrong lines: the same SPIR-V, messages and codes
  to end with.
- Not run on Windows and macOS.

## Projects of older engines

- 30,600 random projects against the code before, 4,100 of them written to disk: the same reports, files and texts. The one difference: several links
  that are refused stand in the order of their names, not in that of the disk.
- As fast as before: 600 projects take 1.05 against 1.02 s.

## The house and the bench of the demos

- The house: 112,500 steps with walks, doors, coverings and rays, the same places, beats, gains and distances, bit for bit.
- The bench: 22,500 steps and 450,000 rays, the same cells, energies and counts. A step takes 0.85 ms as before.

## Texture atlases

- 27,000 random games with 65,000 pictures against the code before: the same pages, `atlas.json`, reports and warnings, byte for byte.
- Slower with many tiny pictures: 1,000 such games take 1.55 against 1.09 s. To speed up before 6.0.0.

## The MCP server

- 316 sessions of random lines against the code before, both with a workspace that only repeats its input: alone, with editors that answer, refuse, send
  rubbish, answer to other messages or break off, and with Studio started by the server. The same answers, messages to the editor and arguments.

## Files and textures of a build

- 2,100 random packs with 10,400 files against the code before, with a program in the place of both encoders that also fails and writes broken files: the
  same packs, reports, warnings and calls of the encoder, in the same time.
- Not run with the real astcenc and Compressonator.

## The pack of a build

`nemibuild` asks its C++ side for what it does not have: pictures of the atlas, sounds, packs on the disk, the import of models.

- 740 random games built with `--estimate` by the program before and by this one, with imports, atlases, sounds, split packs, protection and wrong
  settings: the same output, codes to end with and files, byte for byte. 502 of them gave a pack, 214 a split one, the others the same error. Protected
  packs are encrypted with a fresh key, so only their names were compared.
- Not run: a whole build of a game for a platform, Windows, macOS.

## Sounds of a build

- 8,200 random games with 15,700 sounds against the code before, among them broken and missing files: the same files, bank, reports and refusals, in the
  same time.

## Copies out of one mesh

`python3 tools/fledge/run.py --release OUT tools/renderbench/reinstance.fdg` makes the program for `optimize_sponza.py`.

- 900 random glTF files against the C++ before, 608 good and 292 wrong ones: the same glTF, data, audit and messages. Errors go to the
  standard output now, still with code 1.
- Not run with the candles of Sponza, which are not in the repository.

## Plants and rocks as files

`python3 tools/fledge/run.py --release OUT tools/terrain/plant_files.fdg` and the same with `rock_files.fdg` make the programs. Errors go to the standard
output now, still with code 1.

- 120 random calls for trees, bushes and tufts against the C++ before: the same meshes, places, reports and materials. Pictures without loss are equal
  after decoding. Rarely a number of a tuft differs in its last bit (at most 0.0000014), because the C compiler folds a power in one of the
  programs and not in the other; one value of a JPEG of grass then moves by up to 6 of 255.
- The old close-up of three species at once could read behind its atlas and break off; the new one leaves out what was never used, so `--materials`
  without the bark of a species is no error for `--levels macro`.
- 50 random packs of rocks, 1,459 files: the same, byte for byte.
- 5,000 random recipes for sheets of UI pictures, 4,360 of them sound, and the gallery of 100 buttons: pixels, parts, styles, manifests and errors are the
  same. 17 calls of `nemi_ui_sprites`: the same files, output and codes. 2,500 recipes take 83 s, before 80 s.
- `inspect_spfx`: 3,000 random files, a quarter of them damaged, with random options: the same output, codes and files. Bounds in the text for people have all
  their digits now. `human_fixture`: all 42 games of the repository below 30 MB, the same folders and errors.
- Texts of a game: 20,000 random games with random tables, some of them broken, languages, saved choices and values, 1,245,543 answers: the same. A text takes
  85 against 94 ns, one with a number 607 against 539 ns. The round trip of a translation gives the digest that the C++ had.
- `nemi_meta_service`: 9,600 random requests in 120 games, damaged ones too, the same answers and states, byte for byte; 2.4 against 3.6 s.
- Two species of trees take 2.23 against 2.18 s, two tufts 1.87 against 1.96 s, 16 rocks 0.04 against 0.03 s.

## Small programs that a build makes

`tools/programs/fledge` is one Fledge library with a program for each name; CMake makes a target of one with `nemi_fledge_program(target name)`. Other small
programs that packages or tests need go there too.

- 5,800 random meshes and as many scans (.ply, .splat, .aspl, glTF, broken ones, all options) against the C++ before: the same files, answers and
  codes. A scan of SPZ was not among them. `tools/models/test_autolod.py` passes with the new program.
- 1.6 million triangles: 2.6 against 2.6 s; the garden scan 0.09 against 0.10 s.

## Headless options

`engine/fledge/headless_options.fdg` parses the arguments of
`apps/headless/main.cpp`. The caller supplies the default project directory
and owns environment changes, file access and execution. Check the command
precedence and restore interval with `python3 tools/fledge/module_tests.py headless_options`.

## Headless match setup

`game/headless_project.fdg` opens a grid project at tick zero or restores
the initial match described by a replay header. The host supplies a reader
of complete paths. `game/headless_replay` retains playback and data checks.
Run `python3 tools/fledge/module_tests.py headless_project` for setup tests.

## Observed bot matches

`game/headless_playtest.fdg` writes observed runs, replay files, pictures and
summary pages for the headless driver. Exercise the file protocol with
`python3 tools/fledge/module_tests.py headless_playtest`.
For `--softlock`, the same entry point writes `softlock.json` and numbered
finding images from `game/headless_softlock.fdg`. The match and observer
both use `headless_project.prepare` to resolve rules and map assets.

## Generated headless maps

`game/headless_generate.fdg` stages the seeded request beside a recording
or in a temporary directory. The match setup owns generation. The CLI
reports the resulting map and saves it when `--gen-out` is set. Run
`python3 tools/fledge/module_tests.py headless_generate` for the file checks.

## Project rules for headless matches

Build with `--app headless --rules tests/fledge/rules/lab_rules.fdg --rules-project tests/checksums/games/lua_lab` to register the compiled rules for that
project. The module supplies `register(s: rule_scripts.Scripts)`. Only use a
module ported from the exact game scripts. A changed source invalidates the
binding. A generic build refuses scripted matches. Lua twin parity requires
the original native and Lua runtime and remains a native verification step.

## Headless path workers

`match_run.set_path_workers` selects the maximum number of additional
workers for unit path searches. Check paths, order and checksums with
`python3 tools/fledge/module_tests.py headless_workers`.

Headless matches, replay restores and both playtest runs use the CLI
setting. Zero keeps searches local. Automatic mode allows up to 15
additional workers and explicit counts are capped at 63. The runtime
schedules available threads. Each lane uses private scratch. Batches
smaller than four stay local and scratch size limits wider batches.
Grid caches are prepared before each batch and results are installed
in request order. Worker count stays outside the saved simulation.

## Voxel sandbox content

`game/voxel_content.read` takes composed rules and prepares the block
registry, world generator, block tick tables and game settings. Check the
conversion with `python3 tools/fledge/module_tests.py voxel_content`.

## Voxel player and mob saves

`game/voxel_roster` initializes players and stores the roster after the
world and scheduled updates. The checksum uses the native ordering.
Run `python3 tools/fledge/module_tests.py voxel_roster` for compatibility.

## Headless numeric mode

Use `--app headless --numeric-mode float` with `tools/fledge/build_battle.py`
or `-DNEMI_NUMERIC_MODE=float` with the standalone CMake target.
The default remains deterministic. Run `fledge_headless_cli` through CTest.
For a cross-check against the native float runner, pass `--numeric-mode float`
to `tests/tools/fledge_headless_interop.py` with both runners and skirmish.

Use one target architecture per build. CMake passes the target CPU to
Fledge so that a compiler running on another architecture cannot give
the game its own replay ID. Float replays require an identical build ID.

## Arena sample rules

`game/wave_rules.fdg` shares one implementation of the generated
ArenaRules in survivors, moba, action-rpg and tower-defense.
Run `python3 tools/fledge/module_tests.py wave_rules` to check the event
order, player commands and allowed state changes on restore.

## Universal AI director

The standalone game installs `ai_director_lab` through
`game/director_module.fdg`. The two factions spend their own grants from
`mind_turns` and request an alliance through the normal diplomacy command.
The encounter owner grants rest or allows a challenge. The project consumes
its events once and checks the spawn cell before issuing an attack.

Run `python3 tools/fledge/module_tests.py director_module` for native
checkpoints, save and rollback, wounded participants, occupied spawn cells,
refused alliances and rejected configurations. Persistent state includes the
shared budget, dispatch stamps, policy, observations, decisions, event cursor
and progress.

### Learned and social component persistence

`game/ai_policy_parts.fdg` registers the director, frozen model, learned
input and intent, social query and social intent. These use the native v1
layout even when a project has no actors of a given kind. Call `learned`,
`social` and `directors` once per required group during match setup.

Run `python3 tools/fledge/module_tests.py ai_policy_parts director_module`.
`tests/fledge/ai_policy_parts.cpp` produces the reference archive and hash
for five nonempty component pools. The tests also check invalid edits,
entity removal, unsigned action IDs and restoration.

## Waypoint analysis

With `decisionAnalysis` enabled, `game/waypoint_analysis.fdg` uses
`mind_turns` and `forecast` to predict the next move and summarize observed
outcomes. A timed-out move contributes no reward. The project verifies the
lane, actor, idle state and accepted move before reporting observations.

Run `python3 tools/fledge/module_tests.py waypoint_analysis` for five
native registry checksums, save and resume, observation freshness and the
per-action success estimate.

## Gather community story

Port the gather example's delivery history, quest and review scene using
the shared story, journal, dialogue and agent scheduling modules. Preserve
the independent event cursor and the three persistent component schemas.

`game/gather_story` takes the original deposit ordinals before the
budget pass and advances `game/gather_journal` once per tick. The first
repeated worker offers a quest. Three later deliveries complete it and
a subsequent deposit can open a review between the first two agents.
The speaker can acknowledge or discuss one of two nodes within the
current disclosure scope. The external adviser is outside this stage.
Run `python3 tools/fledge/module_tests.py gather_story` for the event,
save, restore and dialogue cases.

## Gather community reports

Connect confirmed deposits and SOCIETY samples to the shared rumours
owner. Preserve per-source watermarks, one-hop delivery and the previous
sample rule for utility. Cover the two native components, restored
provenance and the Intelligence channel in a dedicated module test.

`game/gather_reports` stores native intelligence and three source
watermarks per observer. Fresh messages travel through the strongest
eligible path for each root, with credibility reduced at every hop.
A grant can be spent even if disclosure fails. Slot utility uses the
prior SOCIETY sample and never changes reservations. Run
`python3 tools/fledge/module_tests.py gather_reports`.

## Optional gather dialogue advice

Port the opt-in single review request from CommunityStory.h. Preserve
the restricted facts, recheck current legal choices and owner revision,
and keep the same dialogue scorer and action gate on fallback or reply.
Exercise waiting, expiry, authorization changes and valid preferences.

`game/gather_story.enable_advice` attaches the single-attempt component
to the first worker only when dialogue advice is enabled. The request
contains trust, sociability and permitted firsthand success counts.
The story waits for a reply or expiry without spending a dialogue grant.
A permitted response adds 10,000 to one legal choice before local scoring.
The direct decoder cases in `gather_story_test.fdg` run offline. The
example's command ID overlaps the live-edit reservation in both hosts.

## Community host recording and replay

Port the offline file path in CommunityLlmHost.cpp through the shared
replay codec. Keep the local reply command filter, the 100,000 tick bound,
all checkpoint checks and the final checksum. Test file recording,
refusal and mismatch diagnostics without starting a transport.

`game/community_replay` records after successful ticks and writes the
executed commands from the match. Playback opens the recorded rules and
map through `community_session.make`, without initializing a spool.
An incompatible input or unexpected command returns 2. A wrong or
unvisited checksum returns 1. Run
`python3 tools/fledge/module_tests.py community_replay`.

## Mechanics520 physics bindings and actions

Port the opt-in Polaris, Resonance and Umbra workshop bindings and six
actions. Keep GameCore movement authoritative. Exercise sparse component
registration, movement order, save bytes and invalid commands against
the native workshop expectations.

`game/workshop_physics.install` registers only live, valid authored
components. `actions` places drive, pin and grip updates before movement
and clears residual guidance afterward. The existing `magnets`,
`resonance` and `umbra` policies calculate forces, threshold crossings and
foot support. Ground links refuse planetary surfaces, and magnetic
guidance requires synchronous movement. Run
`python3 tools/fledge/module_tests.py workshop_physics`.

## Historical workshop component saves

Check the six workshop physics schemas against the original fixed and
float saves at ticks 8, 13 and 31. Share the fixture reader with other
mechanics tests and compare the selected records byte for byte.

`tests/fledge/modules/workshop_chunks.fdg` checks the historical AVS5
header and locates the ordered 32-schema section before the final
checksum. Its `select` and `roundtrip` helpers operate on the caller's
schema subset. `workshop_archive_test.fdg` verified 36 physics records
across the six saves by comparing the bytes emitted by the ECS registry.

### Fog memory tour

Move the four timed steps of `demos/fog-memory/native/FogTour.cpp` into
`game/fog_tour.fdg`. Keep damage, fog memory and order admission in their
existing gameplay owners. Check the nine native save fields and the
two pairs of attack orders on the demo map.

The focused Valley test passed in fixed and float modes. It checks the
registered system with explicit scout position changes between vision
passes. Full travel time and the Hills map remain to be checked.

### AETHER transport in world_processes

Hydrate the standard gas cells, ducts and fluxes from resolved map
components. Reuse the AETHER transport kernel and compare the three v1
component archives, tick refusal and mass movement with the native
fixture. The optional PHYSIS stratification policy is a separate step.

`game/process_aether.fdg` installs `aether.transport` once when the map
contains a gas component. It accepts empty links for disabled items and
checks the full entity generation for populated links. Its four focused
fixed and float tests include native archive layouts, damaged loads,
stale references, a one-way valve and atomic rejection of overdraw.

### MORPH constraints in world_processes

Register the four v1 schemas even on an empty map when the suite enables
MORPH. Reuse the shared constraint kernel for springs, authored forces
and scheduled impacts. Check atomic updates, persistence and rejection
of stale node handles. The PHYSIS gravity policy requires a frame owner.

`game/process_morph.fdg` installs `morph.constraints` and archives the
node, spring, force and impact pools. Its host contact entry point
combines impulses on a single tick and rejects a conflicting schedule.
The five focused tests passed in both fixed and float modes.

### CROWD routes and local avoidance

Use the ordinary world_processes CROWD installer on maps without
Surface. Advance stored waypoint cursors before assigning slots and
moving agents, then expose the same live agent pool to IMPRINT. Test
route replacement, persistence and rejection of expired handles.

`game/process_crowd.fdg` installs `crowd.nav_routes` followed by
`crowd.avoidance`. The host supplies validated X,Z waypoint pairs
and a navigation revision through `assign_route`. All five focused
tests passed in fixed and float modes, including the final cursor when
no new goal remains and competition for a slot in reversed pool order.

### World process coordinate frames

Port the native Surface frame adapter using the existing GameCore
surface, vector and numeric owners. Check plane and planet distances,
the six cube faces, seam crossing and rejection of invalid body IDs.

`game/process_frame.fdg` accepts a plane when the Surface is absent.
On planets it rejects unused body bands before the clamping cell lookup
and reuses the canonical east, up and south directions. Three tests
passed in both numeric modes including a cross-face neighbor.

### Planetary GRANULAR fields

Select the Surface gravity adapter at installation. Resolve each enabled
field's current Transform at the tick, use the local PHYSIS acceleration
for settlement and preserve the existing mass and source archives.
Check seam-spanning vertical patches against the native planet fixture.

`process_granular.install` now registers one settlement system in either
mode. `surface_cell` and `surface_patch` expose the same radial section
geometry without changing terrain. The planetary checks and the flat
map save/rollback test passed in both numeric modes.

### Planetary CROWD reservations

Share map hydration with ordinary CROWD, register the three planetary
schemas and request movement through GameCore orders. Check reservation
across a face seam, body isolation, terrain passability, optional PHYSIS
support and bounded retries. Leave existing orders and movement intact.

`process_crowd_surface.install` adds `crowd.surface_slots` with the
agent, slot and preference archives. Position and movement stay with
GameCore. The optional support check samples PHYSIS and the terrain
normal at both endpoints. Three planetary and five flat checks passed
in fixed and float modes.

### Planet bank soil and erosion plans

Persist the spherical NEREID bank in cubic centimetres. Preview erosion
and deposition on a copy of the canonical Surface using the shared
shoreline policy, corner aliases and quantized triangle volumes.
Keep terrain publication in the host's completed-tick transaction.

`process_bank.install` registers `nereid.planet_bank_soil` v1.
`process_bank.plan` returns the next soil and optional candidate surface
without changing either live value. Four checks passed in fixed and
float modes, including exact cut/fill conservation at a cube corner
and a retry with a smaller volume budget.

### Planet forest policy

Port map override, ecology settings, flora scales and natural fall recipes from
WorldProcessesPlanetForestPipeline.h. Test these separately from placement and ticks.

`process_forest_config.effective` selects the whole document, including a
map's explicit null. `parse` uses `forest.good_species`, `world_papers.tree`
and `trees.recipe_size` to validate ecology and resolve ARBOR trunks.
Three focused tests passed in both fixed and float modes. Placement and
PHYSIS weather binding still belong to the installer.

### Planet forest ecology

Port the resource archive, initial state and staged spherical update with
`forest.step`. Check canopy, offspring, grass retirement and deadwood
delivery against the native ecology adapter.

`process_ecology.install` registers `terraweave.forest_ecology` v1 with
54-byte history or 75-byte lineage records. `advance` returns the next
ecology, land, root delivery and optional deadwood for publication together.
The focused fixed and float tests each passed four cases, including retry
of cross-body seed placement and retirement of inherited grass clumps.

### Planet consequence intents

Port the sorted v1 consequence archive and delivery of a capsule against
a stored root receipt. Check ARBOR sizing and basis conversion without a
native physics session.

`process_consequences.install` registers `worldprocess.planet_consequences`
v1. `deliver` commits the stored fall receipt with its capsule intent.
`resolve` uses the ledger's remaining mass for ARBOR. Four tests passed
in each numeric mode. Native motion updates remain outside this stage.

### Dedicated server options

Port the two-pass CLI in `apps/server/main.cpp` over the existing match host
settings. Check queue defaults and precedence using `apps/server/server.json`.
Keep parsing independent of any listener, key file or extension code.

`server_options.parse` reads the last complete configuration argument
through `match_host.load` before applying overrides and the default
1v1 queue. `control` returns the settings needed for a battle control
desk after the secure listener reports its port. The four focused cases
passed in fixed and float modes, with no network or key access.

### Reuse path masks and moving orders

Keep the flat and planetary masks read-only during a batch, refresh
dirty cells before dispatch, and reuse the output buffer on the
synchronous path. Check ongoing moves, blocked paths and lane parity
in the [path reuse tests](../agent-handoffs/fledge-clients-path-reuse.md).

### Avoidance workspace

Reuse the alliance table and cell grid across movement ticks of one game.
Verify separate games, team changes, grid resizing and restore with the
original short-match checksums.

`game_core.CoreScratch` now owns the dense cells, active owners and
alliance table used by `avoidance.move_agents`. In a short Lua Lab
seed 2 run with bots, RSS growth through tick 500 fell from 55,312 to
22,592 KiB. All eight sampled checksums through tick 600 matched.
Long-match memory growth remains open.

### Reuse movement rows across ticks

Keep agent capacity per game while rebuilding the active roster, entity
indices and requests in native iteration order on each movement step.
Verify membership changes, restore and checksum stability with
`avoidance_scratch_test.fdg`. Compare bounded headless memory growth
as described in [the agent buffer handoff](../agent-handoffs/fledge-clients-avoidance-agents.md).

### Pack ORCA inputs directly

Allocate six values per neighbour in one local array. Compare velocities
against the previous packing order as neighbour counts change in
`avoidance_scratch_test.fdg`. See [the solve handoff](../agent-handoffs/fledge-clients-avoidance-solve.md).

### Voxel projects without Lua twins

Follow GameCore setup for both `game` and `voxel` manifests during
`--lua-twin-parity`. Exercise a voxel world and a grid with the voxel
alias in [the baseline checks](../agent-handoffs/fledge-clients-voxel-twins.md).
A run without a compared twin must still fail.

### Read legacy twin tick functions

Parse the bounded Lua subset used by the income and pulse examples into
Fledge nodes. Validate the complete source before play. Check all three
tracked twin files, malformed syntax, unsupported operations and depth
limits in [the syntax handoff](../agent-handoffs/fledge-clients-twin-syntax.md).

### Parse native twin arrays

Represent `s.a` reads, indexed expressions, length, list literals and
whole-array assignments in the tick tree. Keep key limits and reject
unsupported writes as covered by [the array syntax checks](../agent-handoffs/fledge-clients-twin-arrays.md).

### Edit local copies of twin arrays

The hook importer supports length, indexed reads and dense integer edits of
local arrays. A write to the native state still requires whole-array assignment.
See [the copy checks](../agent-handoffs/fledge-clients-twin-copies.md).

### Resolve native state keys during a hook

The multi-hook importer can use expressions to select values or arrays in
`s.v` and `s.a`. It checks the resulting string against the 128-byte native limit.
See [native state keys](../agent-handoffs/fledge-clients-twin-keys.md).

### Iterate arrays in native twins

The multi-hook importer can iterate a local array, a state row, command
arguments or units, and the result of `game.players()` via `ipairs`.
See [the loop checks](../agent-handoffs/fledge-clients-twin-ipairs.md).

### Run integer loops in native twins

Imported hooks support inclusive numeric `for` loops with a signed step
and a scoped `break` in both numeric and `ipairs` loops.
See [integer loop checks](../agent-handoffs/fledge-clients-twin-ranges.md).

### Check the income twin and planet demo independently

Income ships `examples/native/income/income.twin.fdg`. The legacy sample
is now a comparison fixture under `tests/livepatch/twins/` and is excluded
from production progress. See [AUTO checks](../agent-handoffs/fledge-apps-income-fdg-auto.md).

[Source and runner checks](../agent-handoffs/fledge-clients-income-twin-cap.md)
cover the income twin's storage limit and the boundary of the planet installer's
optional single-authority physics mode. The [compiled Income callback](../agent-handoffs/fledge-clients-income-callback.md)
now handles the original and keeps edited sources in the importer.
The planet installer still needs an owner
for the optional forest physics authority.

### Bound conditional loops in native twins

Imported `while` and `repeat … until` loops share the invocation budget.
A repeat condition can read that iteration's locals. Nested breaks stop
the nearest loop. See [conditional loop checks](../agent-handoffs/fledge-clients-twin-loops.md).

### Call local functions inside imported hooks

Local functions capture lexical variables for one invocation. Calls bind
positional arguments, return a single result and share the instruction
budget. See [local function checks](../agent-handoffs/fledge-clients-twin-functions.md).

### Share functions across native twin hooks

Named helpers at file scope receive ordinary arguments or the state and
command tables of a hook. Preserve declaration order for local functions,
bind global helpers after parsing the file and prevent hidden mutable
state. See [file function checks](../agent-handoffs/fledge-clients-twin-file.md).

### Resolve immutable file constants before binding hooks

Local and global scalar declarations use the existing integer and fixed
operations during preparation. Initializers cannot read match data.
See [constant checks](../agent-handoffs/fledge-clients-twin-constants.md).

### Assign and return multiple values in imported hooks

Imported functions expand the last bare call in a value list. The hook
dispatcher still consumes only the first result. Check assignment order,
aliasing and missing values in [the multiple-result tests](../agent-handoffs/fledge-clients-twin-multiple.md).

### Pass variable arguments to imported functions

Support a final `...` parameter with a separate argument list for each call.
Check nil preservation, `select`, nested calls and the instruction budget
against [the variable argument tests](../agent-handoffs/fledge-clients-twin-varargs.md).

### Load groups of immutable file constants

Evaluate all initializers before publishing a group of local or global
bindings. Check missing values, discarded expressions and visibility in
[the grouped constant tests](../agent-handoffs/fledge-clients-twin-groups.md).

### Check local constants and nested blocks in imported hooks

Keep names inside `do … end` lexical and check assignments to `<const>`
bindings before installing hooks. Compare captures, shadowing and exits
with Lua in [the scope checks](../agent-handoffs/fledge-clients-twin-scope.md).

### Preserve simulation numbers during twin arithmetic

Apply the Lua fx arithmetic and comparison methods to mixed integer and fx
operands. Keep the simulation value through payment and convert to Q16 at
explicit raw boundaries. See [the scoped Income checks](../agent-handoffs/fledge-clients-twin-fx.md).

### Construct fx values and call numeric methods

Share the simulation fx API between file constants and live hooks. Compare
decimal input, rounding, helper functions and method dispatch with
[the original Lua bindings](../agent-handoffs/fledge-clients-twin-fx-api.md).

### Format fx values and concatenate Lua strings

Match the sandbox's address-free `tostring`, Q16 decimal formatting and
right-associative `..` expressions. Compare with
[the original string bindings](../agent-handoffs/fledge-clients-twin-text.md).

### Query a match and update player resources in imported hooks

Read the simulation seed, clock, player and economy snapshots. Compare
resource transfers, team queries and snapshot isolation against
[the original Lua game API](../agent-handoffs/fledge-clients-twin-economy.md).

### Resolve the final global hook

Check every imported hook body and evaluate each top-level initializer
before selecting the surviving callback. Cover replacement by a function,
a scalar or nil, declaration order and compiled fallback after reload
in the [redefinition checks](../agent-handoffs/fledge-clients-twin-redefine.md).

### Validate imported hook globals in native order

Evaluate the complete declaration list before checking retired hooks,
non-function globals and filter declarations. Keep compiled callbacks
when the chunk defines no hooks. Compare the [admission results](../agent-handoffs/fledge-clients-twin-admission.md)
with NativeLua and preserve the live edit checks.

### Import simulation sandbox conversions and math

Compare Script.cpp sbToNumber, openSimMath, sbPrint and the simulation
metatable restrictions with the [imported hook implementation](../agent-handoffs/fledge-clients-twin-base.md).
Exercise file constants, multiple results and the exact error stream in
both numeric modes.

### Validate the selected headless module before generation

Follow makeModule before reading generation inputs or overwriting a
recording’s map. Check rejection and precedence for [combined CLI
modes](../agent-handoffs/fledge-clients-headless-generation-guard.md).

### Sample imported hooks during normal matches

Honor NEMI_LUA_PROFILE and its period, threshold, line and split settings.
Preserve the C++ step boundaries and append folded stack files. Check
[profile output and limits](../agent-handoffs/fledge-clients-twin-profile.md)
without adding profiler state to simulation archives or checksums.

### Evaluate file constants with IEEE bit-pattern operations

Use the existing f32 and f64 implementations before binding a world.
Check result adjustment in declaration lists, nested calls and grid
queries against the [Lua reference](../agent-handoffs/fledge-clients-twin-ieee-constants.md).
Only scalar results may be captured by hooks.

### Locate runtime failures in imported Lua hooks

Carry source lines through tokenization, parsing and invocation. Compare
multiline failures, repeated diagnostics and headless parity output with
the [C++ Lua runtime](../agent-handoffs/fledge-clients-twin-locations.md).

### Match the native hook boundary

Check command copies, sparse local keys, array validation and deduplicated
diagnostics against NativeLua. Keep both original files pending while the
importer accepts only part of Lua. Record the [comparison and remaining
gaps](../agent-handoffs/fledge-clients-twin-bridge.md).

### Use the simulation RNG and report imported Lua hook output

Check shared RNG consumption and separate native twin stderr from the
normal script log. Compare values and byte separators against
[the original sandbox](../agent-handoffs/fledge-clients-twin-sandbox.md).

### Change gameplay modifiers and read traffic from imported Lua hooks

Preserve base deformation recipes for hooks even when contacts are disabled.
Check component replacement, deformation validation, junction lights and
incident reporting against [the C++ Lua API](../agent-handoffs/fledge-clients-twin-modifiers.md).

### Read script commands and player ability cards in imported Lua hooks

Check ordered command arguments, live cooldowns, ability availability and
match mode snapshots against [the C++ Lua API](../agent-handoffs/fledge-clients-twin-descriptors.md).

### Issue player commands from imported Lua hooks

Decode named command fields and use shared order, cast, side and outcome
operations. Check command packing, target validation and ownership against
[the native Lua hooks](../agent-handoffs/fledge-clients-twin-orders.md).

### Control units from imported Lua hooks

Check spawn, damage, ownership, buffs, movement, order snapshots and
vital signs through the [shared gameplay actions](../agent-handoffs/fledge-clients-twin-actions.md).
Compare against NativeLua on a loaded match.

### Read types, terrain and per-unit data in imported Lua hooks

Use the shared rules, map and trigger state for type information, terrain
queries and variables. Compare the NativeLua snapshot of entity data with
[the imported hook](../agent-handoffs/fledge-clients-twin-map.md).

### Query units in imported Lua hooks

Decode filters into the same unit queries used by compiled rules. Check
stable ordering, packed handles, snapshots and multiple return values
against [the native Lua API](../agent-handoffs/fledge-clients-twin-units.md).

### Read twin command hooks

Accept the four current NativeLua hook signatures in one bounded source.
Resolve parameter names per function and check the command fields against
`pushCommand`. Preserve the strict single-tick parser. See
[the command hook checks](../agent-handoffs/fledge-clients-twin-hooks.md).

### Live Pulse twin checks

Stage both original Pulse twins and exercise live edits, refusal,
rollback, replay, save and return to the compiled hooks. Run
`python3 -B tests/tools/fledge_headless_pulse.py --live` for both
numeric modes and both compiled versions. See
[the live data checks](../agent-handoffs/fledge-clients-pulse-live.md).
Check command-only twins that remove or zero the compiled period,
then restore a valid configuration through the native owner.

### Standard float headless builds

Use the same-architecture native save and resume comparison for the five
actor templates to extend the desktop default. Keep voxel and remaining
RTS templates gated on their own float results. Compare the RTS catalog
against the native runner with the same compiler target before expanding.

Run `python3 -B tests/tools/fledge_headless_float_catalog.py NATIVE_FLOAT FLEDGE_FLOAT TEMPLATES`
for the 30 standard RTS projects. Use --self-test to check just the comparison logic.

BW project interface. Check all public skill names in both directions
and validate the explicit installer, controller and battle data contracts
against the original BW headers and the compiled project acceptance.

### Compile the Income twin

Port the unedited example as an independent Fledge callback using the
script economy API. Match its file after line ending normalization,
keep edited Lua in the importer and check both paths against Income.cpp.

### Legacy command fallback in partial module overlays

Preserve the registered compiled script command and filter if a Lua twin
only supplies some handlers. Check read-only command declarations, the
mutable built-in command copy and the hook mask across linked versions.
Compare the script command refusal with the Lua source location.
See [fallback checks](../agent-handoffs/fledge-clients-native-fallback.md).

### Preserve copied NativeState arrays until writeback

Compare NativeLua arraysIndex and arraysNewIndex with Lua in both numeric
modes. Keep dense integer rows fast. Allow temporary mixed and sparse
edits through aliases, preserve direct writes to a throwaway copy and
report missing array errors after evaluating index expressions. Check
[writeback and iteration](../agent-handoffs/fledge-clients-twin-array-copy.md).

### Adjust arguments at the native hook boundary

Compare the four NativeLua hook signatures with short and extended
declarations. Pass only the remaining state, definition ID and command
to variadic hooks, pad extra named arguments with nil and restore the
call frame after failure. Keep the strict tick parser separate.
See the [hook argument comparison](../agent-handoffs/fledge-clients-twin-arity.md).

### Bind the last repeated hook parameter

Compare duplicate names and repeated underscores with Lua's reverse
local lookup in NativeLua hooks. Preserve argument positions for varargs
and nil padding, and check that hidden state or command parameters
cannot leak through an alias. See the [shadowing comparison](../agent-handoffs/fledge-clients-twin-shadow.md).

### Register hook functions by assignment

Import global hook assignments to anonymous functions or previously
declared helpers. Preserve declaration scope and source locations when
selecting the last binding. Exercise all four hooks, reset to nil,
live replacement and save/load against [NativeLua](../agent-handoffs/fledge-clients-twin-assignment.md).

### Capture locals when assigning NativeLua helpers

Support local function literals inside hooks and at file scope, preserve
function identity through aliases and resolve parallel hook assignments
in Lua order. Compare shadowing and captures against the original VM
in [local helper checks](../agent-handoffs/fledge-clients-twin-local-functions.md).

### Assign functions and scalar values in one list

Evaluate NativeLua initializers before publishing any destination.
Cover literal callbacks, file helpers, nil fallback, surplus expressions
and repeat assignments. Compare errors and hook results in both numeric
modes and check [execution costs](../agent-handoffs/fledge-clients-twin-mixed.md).

### NativeLua incomplete top-level statements

Compare refused parity reports with the original NativeLua loader and
LuaTwinParity formatter. Preserve both module labels and report the
physical source line for incomplete assignments. Check Lua statement
separators and the full runtime diagnostic of a mod tick. Check sorted twin
selection and refusal before the first tick in both numeric modes.
See [loader diagnostics](../agent-handoffs/fledge-clients-twin-refusal.md).
