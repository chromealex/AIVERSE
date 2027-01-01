# Fledge in the engine: sim

Complete last-standing roster admission, team queries and lobby countdown. Preserve transactional native batch rejection and test scoring against the old match owner. See [checks](../agent-handoffs/fledge-sim-last-match.md).

Complete [in-match perk ownership](../agent-handoffs/fledge-sim-perk-match.md). Compare validated player admission, starting events, selection, progress, stat queries and removal against Perks.h.

Reduce repeated capsule and hull queries within a single motor call. Preserve native contact, cast and push results across masks and scene changes. See [measurements](../agent-handoffs/fledge-sim-rigid-probes.md).

Connect the capsule motor to the Fledge Box3D scene and compare motion, support and pushes against Character.cpp. See [checks](../agent-handoffs/fledge-sim-rigid-walker.md).

Code: `sim`, `physics`, `physis`, `mechanics`, `fluid`, `cloth`, `cables`, `destruction`, `vehicles`, `neural`, `toolkit`, `animation`, `scene`, `libraries`, `plugins`. Rules: [Fledge in the engine](../fledge-in-engine.md).

| Part | In Fledge | It took the place of |
| --- | --- | --- |
| [Authored AI](../agent-handoffs/fledge-sim-ai-authored.md) | `game/ai_authored.fdg`, `game/authored_plans.fdg` | Read and write BehaviorData planning graphs, profiles, models and samples. Check shared budgets, pacing and query policies against the C++ owner. |
| [Settings revision range](../agent-handoffs/fledge-sim-staged-value.md) | `staged_value.fdg` | Compare native and Fledge safe commits through the last unsigned revision, including parser and validation failures and stale observers. |
| [Native offers](../agent-handoffs/fledge-sim-native-hot-offers.md) | `game/native_hot.fdg`, `game/native_code.fdg` | Apply platform gates before dispatch, retain folder diagnostics and revalidate module compatibility before state adoption. |
| [Native ABI validation](../agent-handoffs/fledge-sim-native-hot-abi.md) | `game/native_hot.fdg` | Check the versioned export, descriptor layout, compiler identity, module id and factory result in native order. Exercise static tables without loading libraries. |
| [Scenes without swept meshes](../agent-handoffs/fledge-sim-rigid-empty-sweep.md) | `rigid_step.fdg` | Skip per-body sweep preparation when the scene has no sweep components. Check transitions, sensor ends, motion and Release times against Scene.cpp. |
| [Gather and return dispatch](../agent-handoffs/fledge-sim-orders-workers.md) | `game/units.fdg` | Reduce redundant component reads and temporary storage during order dispatch. Keep queue isolation, ordered target selection and path barriers. Compare fixed, float and Release Skirmish. |
| [Order dispatch and melee slots](../agent-handoffs/fledge-sim-orders-hot.md) | `game/units.fdg` | Reuse the native direction table, skip unchanged patrol and attack-move orders, and avoid redundant copies while retaining path barriers and isolated queues |
| [Battle CLI numeric arguments](../agent-handoffs/fledge-sim-battle-numbers.md) | `battle_options.fdg`, `battle_commands.fdg` | Preserve signed decimal prefixes, narrowing and overflow at ticket, address and load boundaries, while keeping match identifiers and seeds unsigned |
| [Unit movement and ORCA](../agent-handoffs/fledge-sim-movement-hot.md) | `game/avoidance.fdg`, `game/dense_cell_lists.fdg` | Reduce per-agent storage and dispatch in the grid, neighbour ordering and integration while retaining the shared ORCA solver |
| [GameCore TRANSMUTE map](../agent-handoffs/fledge-sim-core-transmute.md) | `game/transmute_setup.fdg`, `game/transmute_map.fdg`, `game/match_setup.fdg` | Install authored body properties, shared commands, optional action budgets and lease expiry for standalone matches |
| [View-only demo eligibility](../agent-handoffs/fledge-sim-view-only.md) | `apps/headless/fledge/Default.cmake`, `tools/fledge/headless_data.py` | Select standalone headless for four checked-in projects whose only extension is a named view script, with native save comparisons and a build-time guard |
| [GameCore map and placement](../agent-handoffs/fledge-sim-core-map.md) | `game/game.fdg`, `game/game_core.fdg`, `game/match_setup.fdg` | Preserve the resolved match document and authored entity indices at setup, expose generated data to project modules and reject planet arrays for shared hosts |
| [Worker path searches](../agent-handoffs/fledge-sim-path-workers.md) | `game/map_grid.fdg` | Apply the native lane bound to two and three deferred searches, observe actual concurrent path solves and compare the mixed match with serial execution |
| [Voxel and HeroDuel registration](../agent-handoffs/fledge-sim-voxel-duel-services.md) | `game/voxel_match.fdg`, `game/battle_duel.fdg` | Nested VoxelHost and top-level HeroDuelModule lookup, command dispatch, rollback and save continuity |
| [Local PHYSIS permissions](../agent-handoffs/fledge-sim-field-permissions.md) | `game/field_permissions.fdg`, `game/nature_setup.fdg`, `field_changes.fdg` | Bind an opt-in module service and verify tick admission, conflicts and rollback against the live edit host. Record and verify the installed module name in scenario timelines |
| [Simulation owners and frame timing](../agent-handoffs/fledge-sim-module-services.md) | `game/system_registration.fdg`, `game/match_run.fdg`, `game/actor_run.fdg` | Typed module and explicit service lookup, isolation of nested hosts and automatic step capture for standalone main-thread frames |
| [Module callbacks and timing scopes](../agent-handoffs/fledge-sim-module-callbacks.md) | `game/match_run.fdg`, `game/actor_run.fdg`, `game/nature_setup.fdg` | Standalone actor commands, PHYSIS callbacks, simulation module dispatch, snapshot preparation, archived hash, frame admission and step timing for runs acquired during a frame |
| [Community host float replay checks](../agent-handoffs/fledge-sim-community-float.md) | `tests/tools/fledge_community_host.py`, `game/community_replay.fdg` | Compare native and Fledge Gather Lab records, enforce same-build float playback and preserve deterministic exchange |
| [Match write audit](../agent-handoffs/fledge-sim-match-audit.md) | `game/system_access.fdg`, `game/match_audit.fdg`, `game/actor_audit.fdg` | Check declared commands and systems against changes to live columns and resources in the derived and shared match scenarios |
| [Strategy authority session](../agent-handoffs/fledge-sim-strategy-session.md) | `game/actor_authority.fdg`, `game/actor_wire.fdg` | Deathmatch admission, acknowledged inputs, private character views and reconnect across a server restore |
| [Strategy demonstration](../agent-handoffs/fledge-sim-strategy-demo.md) | `examples/native/strategy/project_native.fdg`, `game/strategy_demo.fdg`, `game/strategy_state.fdg`, `game/strategy_wire.fdg` | Opt-in strategy_demo v4 typed project combining ten strategy libraries with headless commands and saves |
| [Script bit-pattern grids](../agent-handoffs/fledge-sim-script-ieee-grid.md) | `game/script_ieee_grid.fdg`, `script_ieee.fdg` | ScriptIeee point fields, walkability, burning and owner checks over the shared segment traversal |
| [Native code staging](../agent-handoffs/fledge-sim-native-hot-stage.md) | `game/native_hot.fdg` | NativeHotReload proposal validation, platform naming, candidate selection and byte checks before the host loader |
| [Standalone server and netbot](../agent-handoffs/fledge-sim-server-netbot.md) | `apps/server/fledge/main.fdg`, `tests/tools/fledge_server_netbot.py` | Loopback for ordinary listeners and one mixed UDP/WebSocket room through shutdown |
| [Lua Lab bench](../agent-handoffs/fledge-sim-lab-bench.md) | `game/lab_bench.fdg` | Start and tick handlers for all eight modes in `lua_lab/bench/scripts/bench.lua` |
| [Mobile battle test suite](../agent-handoffs/fledge-sim-battle-suite.md) | `tests/tools/fledge_battle_suite.py` | All 21 native battle scenarios, from ticket handling to frozen results |
| [Shared host access](../agent-handoffs/fledge-sim-registration-access.md) | `game/system_registration.fdg`, `game/actor_run.fdg`, `game/match_setup.fdg` | Command ownership admission, character declarations and result dependencies |
| [Completed step timing](../agent-handoffs/fledge-sim-step-timing.md) | `game/match_run.fdg` | Nested caller scopes for elapsed milliseconds, independent of bounded profiling |
| [Server match data and arbiter](../agent-handoffs/fledge-sim-server-arbiter.md) | `game/server_data.fdg`, `game/match_judge.fdg`, `game/battle_project.fdg` | Game directory snapshot, file diagnostics and complete command replay |
| [Heat and soft ground registration](../agent-handoffs/fledge-sim-matter-setup.md) | `game/matter_setup.fdg`, `heat_world.fdg`, `ground_world.fdg` | Optional map sections, declared access, initial walls and walker loads |
| [Netbot random stream](../agent-handoffs/fledge-sim-netbot-random.md) | `game/netbot_random.fdg`, `apps/netbot/fledge/main.fdg` | One MT19937-64 stream for the CLI rating identities and AI seat seeds |
| [Reliable transport and lockstep mode](../agent-handoffs/fledge-sim-lockstep-mode.md) | `lockstep_mode.fdg`, `net_channel.fdg`, `net_link.fdg` | Numeric admission at the server, client, peer and battle host, and ordered packet delivery |
| [Standalone server and bot parity](../agent-handoffs/fledge-sim-server-parity.md) | `game/server_session.fdg`, `game/match_judge.fdg`, `game/netbot.fdg` | Extension cleanup, default command recording and the registered bot turn |
| [Opt-in scene hierarchy](../agent-handoffs/fledge-sim-scene-hierarchy.md) | `game/scene_hierarchy.fdg`, `scene_tree.fdg` | ECS parent and transform columns, system registration, dirty updates and rollback |
| [Headless static module edits](../agent-handoffs/fledge-sim-static-code.md) | `game/twin_hook.fdg`, `game/match_run.fdg` | Native.cpp code owner for linked legacy modules, with replay ordering and save preflight |
| [Headless twin identity](../agent-handoffs/fledge-sim-twin-identity.md) | `game/twin_syntax.fdg`, `game/twin_tick.fdg`, `game/twin_hook.fdg` | NativeLua module IDs, per-source diagnostics and bounded reuse across live edits |
| [Simulation command and host contracts](../agent-handoffs/fledge-sim-headers.md) | `game/command.fdg`, `game/host_systems.fdg`, `game/native.fdg` | Live command equality, server seat changes, shared event IDs, grid targets and legacy state |
| [Headless map grid and fields](../agent-handoffs/fledge-sim-grid-host.md) | `game/map_grid.fdg`, `field_start.fdg`, `game/grid_fields.fdg` | Signed corners, field layer parsing, blocking, hooks and saves |
| [Gather Lab public snapshot](../agent-handoffs/fledge-sim-gather-presentation.md) | `game/gather_presentation.fdg` | CommunityPresentation spectator data and visibility checks |
| [Voxel host clock and public helpers](../agent-handoffs/fledge-sim-voxel-host.md) | `game/voxel_match.fdg` and player, action and roster modules | VoxelGame host access, action deadlines, motor step, daylight and archive helpers |
| [Bunker Wars headless comparison](../agent-handoffs/fledge-sim-headless-bw.md) | `tests/tools/fledge_headless_bw.py` | Twin Valleys bot commands, checksums and exchanged save files |
| [Bunker Wars battle view](../agent-handoffs/fledge-sim-bw-ai-world.md) | `game/bw_ai_world.fdg` | BwAIWorld route cache, points, players and groups in transit |
| [Bunker Wars AI profiles](../agent-handoffs/fledge-sim-bw-ai-profile.md) | `game/bw_ai_profile.fdg` | BwAIData profiles, attack timeouts and rank curves |
| [Project AI selection](../agent-handoffs/fledge-sim-project-ai.md) | `project_ai.fdg` and `game/match_setup.fdg` | GameCore policy selection after map generation, before setupMap |
| [Shared events and results](../agent-handoffs/fledge-sim-shared-result.md) | `tests/fledge/modules/shared_result_test.fdg` | Shared match death trigger, actor elimination and grid surrender |
| [Additional snapshot owners](../agent-handoffs/fledge-sim-shared-snapshot.md) | `game/match_run.fdg` | Simulation snapshot support for actor state coexisting with grid rules |
| [Community host command line](../agent-handoffs/fledge-sim-community-cli.md) | `apps/headless/fledge/community.fdg` | Gather Lab live mode, quoted spool paths and local replay checks |
| [Script state rollback](../agent-handoffs/fledge-sim-script-moment.md) | `game/script_moment.fdg` | ScriptStore, entity ScriptData, timers and area membership in Simulation snapshots |
| [Command cooldown rollback](../agent-handoffs/fledge-sim-order-moments.md) | `game/match_run.fdg` | Player ScriptCooldowns rows copied by Simulation snapshots |
| [Twin command ordering](../agent-handoffs/fledge-sim-twin-orders.md) | `tests/fledge/modules/twin_orders_test.fdg` | NativeLua command routing and ScriptEngine payment |
| [Legacy module snapshots](../agent-handoffs/fledge-sim-native-moment.md) | `game/match_run.fdg` | `Simulation::saveState` and `loadState` for NativeStore scalar and array maps |
| [Native configuration reload in saves](../agent-handoffs/fledge-sim-pulse-reload.md) | `game/native.fdg` and `game/match_run.fdg` | `Native.cpp` archive checks and `Simulation::reinstallLiveDataFromLog` for explicitly reloadable module configs |
| [Pulse project tests](../agent-handoffs/fledge-sim-pulse.md) | `tests/fledge/pulse/native/project_native.fdg` | Tests of both generated `PulseModule.cpp` versions on a project-specific build |
| [Headless actor and voxel templates](../agent-handoffs/fledge-sim-headless-six.md) | `apps/headless/fledge/Default.cmake` | Fresh supported deterministic builds of five actor templates and `voxel_sandbox` now select the standalone Fledge runner |
| [Garrison collector allocation](../agent-handoffs/fledge-sim-garrison.md) | `game/economy.fdg` | `sysGarrison` growth and route group cleanup in the former `engine/game/Economy.cpp` |
| [Network bot](../agent-handoffs/fledge-sim-netbot.md) | `game/netbot.fdg` and `apps/netbot/fledge/main.fdg` | `apps/netbot/main.cpp` lobby, match and computer players |
| [Forest capsule delivery](../agent-handoffs/fledge-sim-process-forest-delivery.md) | `game/process_forest_falls.fdg` and `game/process_consequences.fdg` | Physical receipt delivery in `WorldProcessesPlanetForestPipeline.h` |
| [Natural falls and spent wood](../agent-handoffs/fledge-sim-process-forest-falls.md) | `game/process_forest_falls.fdg` | `EvolvePlanetNaturalFalls.h`, `PlanetForestPendingDelivery.h` and `EvolvePlanetForestRetirement.h` |
| [Planetary forest placement](../agent-handoffs/fledge-sim-process-forest-placement.md) | `game/process_forest_placement.fdg` | `WorldProcessesPlanetForestPipeline.h` from map identity through root binding |
| [TerraWeave forest authority](../agent-handoffs/fledge-sim-process-forest-authority.md) | `game/process_forest_authority.fdg` and `nature_falls.Land` | `TerraWeaveEcsAuthority.h` v2 resource for planetary forests |
| [Planetary sediment transport](../agent-handoffs/fledge-sim-process-sediment.md) | `game/process_sediment.fdg` and `shore.leaves` | `NereidPlanetSedimentTransport.h` |
| [EVOLVE planetary regions](../agent-handoffs/fledge-sim-process-evolve-surface.md) | `game/process_evolve.fdg` and `game/process_frame.fdg` | `EvolveSurfaceRegions.h` and planetary placement in `WorldProcessesNativeModule.h` |
| [EVOLVE regions, pressures and weather](../agent-handoffs/fledge-sim-process-evolve.md) | `game/process_evolve.fdg` | `EvolveEcs.h`, `EvolvePhysisBridge.h` and flat `EvolveArea.h` |
| [SOCIETY and NPC reactions](../agent-handoffs/fledge-sim-process-society.md) | `game/process_society.fdg` and the shared pools in `game/gather_society.fdg` | `SocietyEcs.h` and `SocietyNpcTriggers.h` for standalone World Processes |
| [ECHO in World Processes](../agent-handoffs/fledge-sim-process-echo.md) | `game/process_echo.fdg` over `echo.propagate` | `EchoEcs.h` registration, hydration and persistence for standalone matches |
| [Border outpost](../agent-handoffs/fledge-sim-outpost.md) | `game/outpost_rules.fdg` over the shared GameCore message and capture actions | `demos/campaign-encounter/native/EncounterRules.cpp` in standalone matches |
| [Workshop time actions](../agent-handoffs/fledge-sim-workshop-time.md) | `game/workshop_time.fdg` over Chronos, Rewind, Parallax, Portals and the movement and building owners | `mechanics/project/TimeBindings.h`, `TimeActions.h`, pending the host switch |
| [Private AI worker spool](../agent-handoffs/fledge-sim-ai-llm-spool.md) | `game/ai_llm_spool.fdg` | `BehaviorLlmSpoolTransport.h`, pending the host switch |
| [Gather Lab strategy advice](../agent-handoffs/fledge-sim-gather-llm-strategy.md) | `game/gather_llm_strategy.fdg` over the shared request bridge | `CommunityLlmStrategy.h`, pending the host switch |
| [Gather Lab creative plans](../agent-handoffs/fledge-sim-gather-creativity.md) | `game/gather_creativity.fdg` over `plans.fdg` | `CommunityCreativity.h` and the plan history in `BehaviorCreativityEcs.h`, pending the host switch |
| [Gather Lab worker trials](../agent-handoffs/fledge-sim-gather-evolution.md) | `game/gather_evolution.fdg` over `strategies.fdg` | `CommunityEvolution.h` and the trial and population archives of `BehaviorEvolutionEcs.h`, pending the host switch |
| [HeroDuel ECS and rollback](../agent-handoffs/fledge-sim-battle-duel.md) | `game/battle_duel.fdg` over `hero_duel.fdg` | `apps/battle/HeroDuel.h` and HeroDuelGame of `BattleLoad.cpp`, pending the battle host switch |
| Heat and phases of matter | `heat.fdg` | `HeatField.cpp`, `HeatKernels.inl` |
| Soft ground: tracks, slopes, falls of snow | `soft_ground.fdg` | `SoftGround.cpp`, `GroundKernels.inl` |
| Soft bodies: jelly, rubber, clay | `soft_body.fdg` | `SoftBody.cpp` |
| LIQUA: particles | `liquid.fdg` | the solver in `Liqua.h` |
| LIQUA: lattice liquid with smoke | `liquid_lattice.fdg` | the steps in `LiquaLattice.h` |
| LIQUA: water with FLIP and APIC | `liquid_flip.fdg` | the step in `LiquaFlip.h` |
| LIQUA: surface for pictures | `liquid_mesh.fdg` | the marching cubes in `LiquaMesh.h`, the grid around a box, the vertices that a mesh uses |
| LIQUA: particles in and out, the zone of particles, the way to water bodies and floods, ground and bodies in the units of the solver, presets, reports | `liquid_hold.fdg` | the rules in `Liqua.h`, `LiquaZone.h`, `LiquaNereid.h`, `LiquaFlood.h`, `LiquaData.h`, `LiquaBox3D.h`, `LiquaEcs.h` |
| Cloth | `cloth.fdg` | the solver in `Cloth.cpp` |
| How often far cloths move | `cloth_lod.fdg` | the plan in `cloth/TemporalLod.cpp` |
| Soft block of foam or gel under the hand, on the processor and the GPU | `volume.fdg`, `compute/shaders/volume.fdg` | `VolumeStep.inc`, `VolumeMetal.h.in` |
| Destruction: debris that falls, rolls and topples, damage of a blast | `rubble.fdg` | the ticks in `Debris.h` |
| Destruction: loads and bending of a building | `bearing.fdg` | the solver in `Load.h` |
| Destruction: splitting of a part, solids of the pieces | `splinters.fdg` | `Split.h`, the cutting in `Shards.h` |
| PHYSIS: climate, wetness, seasons | `climate.fdg` | the ticks in `Physis.h`, `PhysisClimate.h` |
| PHYSIS: snow in columns, of equal and of unequal area | `snow.fdg`, `snow_volume.fdg` | `PhysisSnowpack.h`, `PhysisAreaSnowpack.h` |
| PHYSIS: fire, floods, quakes | `disasters.fdg` | the tick in `PhysisDisasters.h` |
| PHYSIS: wind, storms, gravity, loads on bodies | `winds.fdg` | `PhysisWind.h`, `PhysisStorm.h`, `PhysisGravity.h`, `PhysisForces.h` |
| PHYSIS: airs, banks of rain, fog and dust, lightning | `weather.fdg`, `lightning.fdg` | `PhysisWeather.h`, `PhysisLightning.h` |
| PHYSIS: tornadoes, fire whirls, waterspouts, debris, embers, scoured ground | `tornado.fdg` | the rules in `PhysisTornado.h`, `PhysisTornadoNature.h` |
| PHYSIS: tracks in the snow, loads of bodies on it, on planets and on flat ground | `snow_tracks.fdg` | the rules in `PhysisSnowContacts.h`, `PhysisSnowContactKernel.h`, `PhysisSnowContactFootprint.h`, `PhysisSnowNativeLoad.h`, `PhysisPlanarSnowContacts.h` |
| Characters: ground, air, ledges, ladders, walls, water, dashes, ropes, gliding | `locomotion.fdg` | the steps in `mechanics/Locomotion.h`, `LocomotionModes.h` |
| Close combat: blows, shapes that hit and are hit, dodging, guard, poise, the lock on a target | `combat.fdg` | the steps in `mechanics/Melee.h`, `CombatActions.h` |
| Attacks on an area that are shown before they strike | `telegraph.fdg` | the steps in `mechanics/Telegraphs.h` |
| What characters notice: sight, hearing, traces, news to allies, searching, disguises, places to hide | `senses.fdg` | the step in `mechanics/Senses.h` |
| Rounds of a match, points, wins, a zone that one team takes | `match_rounds.fdg` | the steps in `mechanics/Match.h` |
| Goals of a match: zones, a cart, lives, ways out, a bomb, gates, the clock, whom one watches | `objectives.fdg` | the steps in `mechanics/MatchObjectives.h` |
| Races over checkpoints: laps, order, the wrong way, starting again | `race.fdg` | the step in `mechanics/RaceCourse.h` |
| Perks: stats, choices, experience, checks of a definition, decks of a battle | `perks.fdg` | the rules in `mechanics/Perks.h`, `BattleDeck.h` |
| Supports of a structure (FRACTURE), power in a net | `supports.fdg`, `support_graph.fdg` | `world/FractureEcs.h`, `core/GraphSupportCache.h`, `core/GraphPowerAllocation.h` |
| Processes of the world: ECHO, AETHER, CIRCUIT, CROWD, EVOLVE, GRANULAR, IMPRINT, MORPH, SOCIETY | `processes.fdg` and a file with the name of each | `world/WorldProcesses.h`, `world/*Ecs.h` (their old place in `nemilib/world` leads there) |
| PHYSIS on the ECS: sleeping chunks, response of the ground, storms and fronts that drift, pictures of the fields, contacts and strain of nature, things that break | `climate_grid.fdg`, `climate_chunks.fdg`, `climate_drift.fdg`, `climate_picture.fdg`, `nature_touch.fdg` | `physis/PhysisEnvironment.h`, `PhysisStreaming.h`, `PhysisStorm.h`, `PhysisDiagnostics.h`, `PhysisNature*.h`, `PhysisFractureOutbox.h` |
| FRACTURE and SHATTER as systems on a world of Fledge | `fracture.fdg`, `shatter_world.fdg`, `world_saves.fdg` | waits for its callers, see below |
| Snow under what stands on it, on a flat map and on planets, and the snow of planets | `snow_prints.fdg`, `nature_prints.fdg`, `game/planet_snow_world.fdg` | waits for its callers, see below |
| PHYSIS authored field changes on the shared ECS, tracked map setup and queue replay, revisioned edit commands, remote admission and binary saves | `field_changes.fdg`, `game/nature_setup.fdg`, `tests/fledge/modules/field_changes_test.fdg`, `tests/fledge/modules/field_match_test.fdg` | tracked match setup shares the registry, both formats checked against C++ in fixed and float. Host scheduling remains opt-in, see [handoff](../agent-handoffs/fledge-sim-field-changes.md) |
| PHYSIS as systems on a world of Fledge: parts and saves, weather, snow, fires, storms, tornadoes, reading a map, questions in tiles, pictures | `nature_parts.fdg`, `nature_air.fdg`, `nature_world.fdg`, `nature_tornadoes.fdg`, `nature_map.fdg`, `nature_index.fdg` | waits for its callers, see below |
| What a map says about PHYSIS, edits of its fields | `climate_files.fdg`, `climate_edits.fdg` | `physis/PhysisProjectConfig.h`, `Physis*Assets.h`, `PhysisFieldChangePlan.h`, `PhysisFieldRuntime.h` |
| What the eye gets of the weather: fronts, funnels, hurricanes, lightning, clouds, rain | `seen_weather.fdg` | `world/PhysisWeatherPresentation.h`, `PhysisSkyBridge.h` |
| Plants that nature broke, where its pictures look, the wind for plants and water, rules of a map for them | `plant_falls.fdg`, `nature_places.fdg` | `world/PhysisNatureFallHost.h`, `PhysisNaturePresentation.h`, `PhysisNatureRuntimeConfig.h`, parts of `PhysisNatureRuntime.h` |
| Plates that answer to shots, the item of a station | `plates.fdg` | `mechanics/EcsReactiveTargets.h` |
| Magazines, shots of a tick, windups and recoveries, health that grows back | `weapon_clock.fdg` | the rules in `mechanics/EcsTimedMechanics.h`, `EcsWeaponLaunchSystems.h`, `AttackTiming.h` |
| Hits handed on (NEXUS), exact transfers (TRANSMUTE) | `trades.fdg` | the rules in `mechanics/EcsDamageSystems.h`, `EcsTransmute.h` |
| Tones that break things and their way through a building; shadows that carry | `resonance.fdg`, `umbra.fdg` | `mechanics/Resonance.h`, `world/ResonanceLinks.h`, `mechanics/Umbra.h`, `UmbraSupport.h` |
| Snow on planets | `planet_snow.fdg` | `world/PhysisPlanetSnow*.h` |
| Statuses of an actor: slow, held, stunned, burning | `status_rules.fdg` | the rules in `mechanics/StatusEffects.h` |
| When bosses come, what a boss does | `boss_schedule.fdg`, `boss_brain.fdg` | the steps in `mechanics/BossSchedule.h`, `BossEncounter.h` |
| What characters remember, feel and want | `memories.fdg`, `temper.fdg`, `small_talk.fdg` | `nemilib/BehaviorMemory.h`, `BehaviorPersonality.h`, `BehaviorDialogue.h` |
| Groups with a leader, offices, customs, rumours, stories | `teams.fdg`, `offices.fdg`, `culture.fdg`, `rumours.fdg`, `tales.fdg` | `nemilib/BehaviorGroup.h`, `BehaviorOrganization.h`, `BehaviorCulture.h`, `BehaviorIntelligence.h`, `BehaviorEmergentStory.h` |
| Learning, strategies, forecasts, how hard a match is | `habits.fdg`, `strategies.fdg`, `forecast.fdg`, `tension.fdg` | `nemilib/BehaviorLearning.h`, `BehaviorCapture.h`, `BehaviorEvolution.h`, `BehaviorPrediction.h`, `BehaviorCounterfactual.h`, `BehaviorAdaptive.h` |
| What a group knows, places to go, the budget of thinking | `whereabouts.fdg`, `attention.fdg` | `nemilib/BehaviorContext.h`, `BehaviorAdmission.h` |
| What a character does next: plans to a goal, tasks, behaviour trees, several plans, whose turn it is | `plans.fdg`, Fledge's package `planning`, `attention.fdg` | `nemilib/BehaviorPlanning.h`, `BehaviorHtn.h`, `BehaviorRuntime.h`, `BehaviorCreativity.h`, `BehaviorSimulationLod.h` |
| The clock of a world: weekdays, shifts of work, needs, errands; weather for its look | `daybook.fdg`, `showers.fdg` | `nemilib/systems/Calendar.h`, `WeatherTimeline.h` |
| Houses, structures of games, buildings with rooms, bridges: boxes, meshes, levels of detail | `box_house.fdg`, `house_told.fdg` and the other `house_*.fdg` | `toolkit/BuildingGen.h`, `BuildingStyle.h`, `BuildingStructure.h`, `BuildingStructureGraph.h`, `BuildingFeatureGenerator.h`, `BuildingInteriorGrammar.h`, `BridgeGenerator.h`, `archon/` |
| Pictures of walls and signs, lifts, ways through the rooms of a building | `house_surface.fdg`, `house_sign.fdg`, `building_lift.fdg`, `building_route.fdg` | `toolkit/BuildingSurfacePattern.h`, `BuildingCirculationRuntime.h` |
| Files of building styles, buildings with rooms, bridges and houses; what a style changes about a house | `style_file.fdg`, `recipe_file.fdg`, `file_kit.fdg`, `house_usual.fdg` | the readers in `toolkit/BuildingStyle.h`, `BuildingGen.h`, `archon/buildings/FunctionalRecipeReader.h`, `archon/bridges/BridgeTypes.h` |
| Bodies in layers: blows, wounds, fractures, limbs that come off, repairs; shots and blasts; profiles from files | `anatomy.fdg`, `anatomy_hits.fdg`, `anatomy_file.fdg` | the passes and checks in `nemilib/mechanics/anatomy` |
| Survivors in the weather, populations, plants that grow again, animals that graze, hunt and flee | `life_body.fdg`, `ecology.fdg`, `animals.fdg` | the rules in `nemilib/mechanics/Survival.h`, `Ecology.h`, `EcologyResources.h`, `EcologyAnimals.h` |
| Pipes with pressure, rooms with heat; herds and taming | `pipes.fdg`, `herds.fdg` | the steps in `nemilib/mechanics/UtilityNetworks.h`, `HerdsTaming.h` |
| Carrying and throwing, pushing, ropes, doors, platforms that move, things that break | `handling.fdg` (what they share), `carrying.fdg`, `pushing.fdg`, `ropes.fdg`, `door_moves.fdg`, `platforms.fdg`, `breaking_things.fdg` | the rules in `nemilib/mechanics/Carry.h`, `Push.h`, `Ropes.h`, `Doors.h`, `Platforms.h`, `Breakables.h`, `InteractionConfig.h`, `PhysicalCommon.h` |
| Boats and aircraft | `boats.fdg` | the steps in `nemilib/mechanics/Watercraft.h` |
| What people of a settlement are to each other, the politics of a city, buses by a timetable, quests, matches of heroes | `relations.fdg`, `city_politics.fdg`, `transit.fdg`, `quests.fdg`, `hero_match.fdg` | the rules in `nemilib/mechanics/ColonistRelations.h`, `CityPolicy.h`, `TransitSchedules.h`, `QuestJournal.h`, `HeroMatch.h` |
| Things with rolled properties and gems, elements that react, promises | `items.fdg`, `oaths.fdg` | the rules in `nemilib/mechanics/ItemAffixes.h`, `nemilib/systems/Oath.h` |
| What a group works on, who of it does what and where they stand | `squads.fdg` | the rules in `nemilib/bots/ObjectivePolicy.h`, `SquadRoles.h` |
| What a shot goes through, explosions, throws and where to aim | `shots.fdg` | the rules in `nemilib/mechanics/Ballistics.h` (`traceLayers` asks the world and stays C++) |
| Magazines, heat, charging, parts of a weapon | `feeds.fdg` | the rules in `nemilib/mechanics/WeaponMods.h` |
| Bots in a fight, hand to hand and with a gun | `duels.fdg` | the rules in `nemilib/bots/ActionBotCommon.h`, `MeleeBot.h`, `RangedBot.h` |
| Jobs that wait for places: runs, comparison, search for the best plan, trials | `workflows.fdg` | the rules in `nemilib/process` |
| Cutscenes: clocks of the world, quick keys, scenes with their runs, reading their files | `time_domains.fdg`, `quick_events.fdg`, `scene_rules.fdg`, `scene_runs.fdg`, `scene_file.fdg`, `rule_files.fdg` | the rules in `nemilib/mechanics/Cinematic*.h` |
| Reading rules from files: perks, vehicles, tracks and races, blows, encounters with bosses, weapons, doors and other things, goals, ball games, senses, stories, the last one standing, animals, blocks and their worlds, gear, regions that stay awake | `rule_rows.fdg`, `rule_reader.fdg`, `rule_perks.fdg`, `rule_cars.fdg`, `rule_fights.fdg`, `rule_things.fdg`, `rule_games.fdg`, `rule_worlds.fdg` | the readers in the `*Data.h` of `nemilib/mechanics`, `engine/mechanics` and `engine/toolkit`; the way in is `engine/data/fledge/RuleRows.h` |
| Reading plans and stories from files: behaviour plans with what a bot knows and weighs, profiles, samples, stories with scenes, layers of prestige | `rule_minds.fdg`, `rule_tales.fdg` | the rules in `nemilib/BehaviorData.h`, `nemilib/mechanics/NarrativeSceneData.h`, `prestige/PrestigeData.h` |
| Sensors and devices: adverts of Bluetooth sensors, profiles, frames, links, who is in which room | `beacons.fdg`, `beacon_files.fdg`, `beacon_rooms.fdg` | the rules in `nemilib/devices/*.h` |
| Worlds of blocks in a save: chunks packed and read back, work of the ticks | `voxel_saves.fdg`, `exports/live.fdg` | C++ of `toolkit/voxel/VoxelPersistence.h` and `toolkit/voxelticks/VoxelTicksPersistence.h` |
| Worlds of blocks: ground, caves, ores, trees, light, faces, saved pieces, liquids and falling blocks, rays | `voxel_maker.fdg`, `voxel_light.fdg`, `voxel_faces.fdg`, `voxel_files.fdg`, `voxel_ticks.fdg`, `voxel_ways.fdg` | the rules in `toolkit/voxel`, `voxelgen`, `voxellight`, `voxelmesh`, `voxelticks` |
| Last one standing: circle and zone, fire, crates, the flight and the jump, who is down, out or first | `last_field.fdg`, `last_table.fdg` | the rules in `mechanics/laststanding` |
| Hidden cards and zones, seals, decisions made at once | `secret_rules.fdg` | the rules in `nemilib/mechanics/SecretState.h` |
| A race from the start to the results | `race_session.fdg` | the rules in `mechanics/RaceSession.h` |
| Files of LIQUA volumes, maps with zones and floods, and writing them back | `liquid_file.fdg` | the readers and writers in `fluid/LiquaData.h` and `LiquaFloodScene.h` |
| Files of things that break and their settings, and writing them back | `wreck_file.fdg` | the readers and writers in `destruction/Asset.h` |
| Doors that lead into one another, seams of the world, rewinding, copies of time, forced perspective, signs | `portals.fdg`, `rewind.fdg`, `chronos.fdg`, `parallax.fdg`, `sign_glyphs.fdg` | the rules in `mechanics/PortalsRewind.h`, `Parallax.h`, `portals-rewind/*.h`, `systems/Glyph.h` |
| SHATTER: chunks, bonds, hits, blasts, splits, loads, falling pieces, as systems of the ECS | `shatter.fdg`, `shatter_loads.fdg`, `shatter_fall.fdg` | the stages in `destruction/Destruction.h` |
| Ball games: rules, how a team stands, the player of the machine | `sports.fdg`, `sports_team.fdg` | the rules in `nemilib/mechanics/SportsRules.h`, `SportsFormation.h`, `nemilib/bots/SportsBot.h` |
| Production while nobody plays, prestige in layers | `growth.fdg`, `prestige.fdg`, Fledge's package `bignum` | `nemilib/strategy/Offline.h`, `mechanics/prestige/PrestigeLayers.h` |
| How mobs behave: wandering, hunting, fleeing, keeping apart | `mobs.fdg` | the step in `mechanics/MobBehaviour.h` |
| Buildings that break: blows, blasts, what holds up what, pieces that fall | `structures.fdg` | the step in `mechanics/StructureDestruction.h` |
| Wounds, bleeding, illnesses and their cure | `wounds.fdg` | the step in `mechanics/WoundsDisease.h` |
| Trains: timetable, blocks of a line, stops | `rails.fdg` | the step in `mechanics/Railways.h` |
| Damage of vehicles by zones, seats, grip of roads | `vehicle_harm.fdg`, `vehicle_seats.fdg`, `road_grip.fdg` | the steps in `mechanics/VehicleDamage.h`, `VehicleSeats.h`, `VehicleSurfaces.h` |
| A driver of a race that a machine plays, the line of a course | `race_driver.fdg` | the step in `bots/RaceBot.h` |
| Relations, treaties and deals between factions, advice for a machine | `diplomacy.fdg` | the rules in `mechanics/Diplomacy.h` |
| Which act or offer a machine chooses | `ai_choices.fdg` | the choices in `mechanics/AiSocialPolicy.h` |
| MIMIC: motion from video, cleaning of a track, its lifting into space, feet that stand, poses of a body and fingers, faces, pictures for the network | `capture_track.fdg`, `capture_lift.fdg`, `capture_feet.fdg`, `capture_pose.fdg`, `capture_face.fdg`, `capture_picture.fdg` | the steps in `animation/capture/` |
| MIMIC as a whole: takes, clips for a rig, what finds a person in a picture, live cameras and videos, kernels | `capture_take.fdg`, `capture_rig.fdg`, `capture_eye.fdg`, `capture_net_eye.fdg`, `capture_live.fdg`, `capture_gpu.fdg` | nothing yet, `animation/capture/` waits for its callers |
| Cloth as things with a state: sleep, many at once, copies of equal ones, the GPU, drawing, a soft block on the GPU | `cloth_state.fdg`, `cloth_batch.fdg`, `cloth_gpu.fdg`, `cloth_view.fdg`, `volume_press.fdg` | nothing yet, `cloth/` waits for its callers |
| SHATTER around its systems: files of things that break, a trial for tools, solids of pieces for the eye, what goes over a network, news of PHYSIS, buildings of boxes, the GPU | `wreck.fdg`, `wreck_shards.fdg`, `wreck_view.fdg`, `wreck_links.fdg`, `wreck_gpu.fdg` | nothing yet, `destruction/` waits for its callers |
| Guided motion: the way of the root, targets for hands and feet, poses on the way to others, how far a clip misses | `motion_path.fdg`, `motion_director.fdg` | the plan and the frames of `animation/director/` |
| Files of guided motion, of clips for editing, of tools that make motion, and of motion from video | `motion_file.fdg`, `motion_clip_file.fdg`, `capture_file.fdg` | the readers and writers in `animation/director/`, `animation/capture/` |
| Changes of whole poses: a pose that takes over smoothly, bones moved by physics, a pose on another skeleton, where a root goes, marks of a clip, shares of work | `pose_change.fdg`, `pose_other.fdg`, `root_motion.fdg`, `work_shares.fdg` | the numbers of `animation/*.h` of that name |
| Figures that move as others, feet on uneven ground, lips that talk, runs along walls | `figure_map.fdg`, `lipsync.fdg` (was a package in `libraries/fledge`), `traversal.fdg` | the numbers of `nemilib/animation/*Retarget.h`, `LipSync.h`, `animation/LocomotionPresentation.h`, `TraversalPresentation.h` |
| Figures: overlays of clips with sections and marks, the controls of a face, the settings and the layout of the network that finds people | `montage.fdg`, `face_rig.fdg`, `capture_net.fdg` | the rules in `AnimationMontage.h`, `FacialControlRig.h`, `capture/NeuralPoseEstimator.h` |
| Walking by a network: its note, what it is asked, examples, what it changes | `neural_walk.fdg` | the numbers of `director/NeuralLocomotionProvider.cpp` |
| Meshes that move fast or change their shape and must not pass through each other within a tick | `mesh_sweep.fdg` | `SceneMeshSweep.inl`, `MeshSweep.inl`, `MeshImpact.inl` in `engine/physics` |
| What the scene of rigid bodies lets in: bodies, meshes, pushes, first hits of rays, the pull of weather and magnets, boxes that are new or gone | `body_rules.fdg` | the rules in `physics/Scene.cpp`, `PhysisBox3D.h`, `PolarisBox3D.h`, `StaticBoxBindings.h` |
| Scenes of rigid bodies: their JSON, the checks of bodies and joints, the last impulse that ends impacts of meshes | `body_scene_file.fdg` | the readers and checks in `physics/World.cpp`, `Scene.cpp`, `JointJson.h`, `MeshImpactLimit.h` |
| Orbs of experience that fly to who collects them | `pickups.fdg` | the step in `mechanics/XpPickups.h` |
| Summons with points, pity and rates | `summons.fdg` | the rules in `mechanics/Summons.h` |
| Vehicles: wheels with gears, tyres and springs, tracks, hovercraft, aircraft | `vehicle.fdg` | the steps in `VehicleControllers.h` |
| SYNAPSE: the kernels of neural networks | `neural.fdg` | `NeuralOps.h`, `NeuralQuant.h` |
| SYNAPSE: ONNX files and plans | `neural_model.fdg`, `neural_onnx.fdg`, `neural_plan.fdg` | `OnnxReader.cpp`, the planner of `NeuralSession.cpp` |
| SYNAPSE: pictures for image networks, files of training examples | `neural_picture.fdg`, `neural_examples.fdg` | `NeuralImage.cpp`, `NeuralDataset.cpp` |
| SYNAPSE: a network that is ready to run, on the processor or the GPU, with plans that depend on numbers; pictures through a network; entities that decide by one | `neural_session.fdg`, `neural_gpu.fdg`, `neural_filter.fdg`, `neural_policy.fdg` | wait for their callers: `NeuralSession`, `GpuNeural.h`, `NeuralImage`, `NeuralPolicy` |
| Models from documents: parts, joints, meshes, materials, bakes, fur, clips, report; the inspector | `document_*.fdg`, `model_shape.fdg`, `model_build.fdg`, `model_paint.fdg`, `model_scene.fdg`, `model_inspect.fdg` | `Document.cpp`, `Parts.cpp`, `Generators.cpp`, `Joints.cpp`, `MeshOps.cpp`, `TextureBake.cpp`, `Inspector.cpp` of `libraries/modeling` |
| Questions about models: measures, bodies and joints of physics, room of a joint, pieces, snapping, placing, picking, drags, strokes, weights, clips, copies | `scene_tools.fdg`, `model_measure.fdg`, `model_motion.fdg`, `model_break.fdg`, `model_place.fdg`, `model_recipes.fdg` | `Describe.cpp`, `Collision.cpp`, `Joints.cpp`, `Fracture.cpp`, `Destruction.cpp`, `Edges.cpp`, `Viewport.cpp`, `Recipes.cpp` of `libraries/modeling` |
| Bones of figures: their paths and roles, profiles of figures, checked figures, bodies that fall and the pose they give, tracks of a root | `figure_roles.fdg`, `figure_fall.fdg`, `root_track.fdg` | the rules in `HumanoidProfile.h`, `HumanoidRetarget.h`, `GenericRetarget.h`, `RagdollAsset.h`, `RootMotionBaker.h` of `nemilib/animation` |
| The way of a figure by the steps in its clips, the part of a clip that is over, processor or graphics card, work of a graph, new marks; montages as documents; wishes of a clip to a motor | `clip_rules.fdg`, `montage_file.fdg`, `root_motor.fdg` | the rules in `LocomotionPresentation.h`, `AnimationPhaseTransfer.h`, `AnimationBackendPolicy.h`, `AnimationWorkPolicy.h`, `AnimationActionEdges.h`, `AnimationAssetLoader.h`, `EcsRootMotionSystems.h` |
| Models as files: GLB, packages of the catalog with their pictures, clips from graphs | `glb_model.fdg`, `model_pack.fdg`, `model_moments.fdg` | `Export.cpp`, `AssetPack.cpp`, `Clips.cpp` of `libraries/modeling` |
| Streets: the net of roads, curved roads, drivers, ways on foot | `traffic.fdg` | `mechanics/Traffic.h` |
| Wide roads for large vehicles, a way around a jam (package graphs) | `traffic_ways.fdg` | `mechanics/traffic/TrafficRoutes.h` |
| Scenes of a story: lines, choices, people, consequences | `story_scenes.fdg`, `keyed.fdg` | the rules in `nemilib/mechanics/NarrativeScenes.h` |
| Small stories: places, choices, facts | `small_stories.fdg`, `keyed.fdg` | `mechanics/Narrative.h` |
| Kicks, spread and projectiles of hand weapons | `small_arms.fdg` | `mechanics/Weapons.h` |
| Pedals from keys and sticks | `vehicle.fdg` | `mechanics/VehicleDrive.h` |
| Promised parts of a stock | `stock.fdg` | `toolkit/Reservations.h` |
| What a mind remembers to have seen, what a bot is told of it | `sightings.fdg` | `nemilib/systems/Perception.h`, `nemilib/bots/SensesPerception.h` |
| Actions one after another, what may be done with something | `stages.fdg` | `nemilib/systems/Sequence.h`, `Interactions.h` |
| Treaties that machines offer each other | `treaty_offers.fdg` | `mechanics/AiTreatyPolicy.h` |
| Rests between waves | `wave_rests.fdg` | `mechanics/EncounterPacing.h` |
| Pairs of magnets (many at once: the kernel `polaris.fdg`) | `magnets.fdg` | `mechanics/Polaris.h` |
| Pieces of the ground of planets for the physics, digging | `planet_tiles.fdg` | `nemilib/world/PlanetTerrain*.h`, `GranularPlanetSoilGeometry.h` |
| Whose turn it is to work in a tick | `entity_turns.fdg` | `nemilib/world/WorldProcessEntityBudget.h` |
| Lamps and tyre marks of cars | `car_lights.fdg` | `nemilib/mechanics/vehicle-fx/` |
| Places of things that are free, the best first | `smart_places.fdg` | `nemilib/BehaviorSmartObjects.h` |
| A whole fight of a scripted hero with a boss | `boss_fight.fdg` | `nemilib/mechanics/EncounterScenario.h` |
| Points of the ways of crowds, places on planets for agents | `crowd_ways.fdg` | `nemilib/world/CrowdRoutes.h`, `CrowdSurfaceSlots.h` |
| Who had a thing, what witnesses say about it | `forensics.fdg` | `nemilib/world/SocietyForensics.h` |
| What rain, wet ground and warmth do to a region | `climate_links.fdg` | `nemilib/world/EvolvePhysisBridge.h` |
| On the ground of planets: does gravity hold a thing, layers of grains, the nearest weather, shade, seeds, how trees lean and lie | `planet_sites.fdg` | `nemilib/world/SurfaceGravitySupport.h`, `GranularSurfaceField.h`, `PlanetProcessGeometry.h`, `EvolvePlanet{RootClimate,ForestEcology,NaturalFalls}.h` |
| Traces of those who move, on the plane and on planets | `trails.fdg` | `nemilib/world/ImprintTrails.h`, `ImprintSurfaceTrails.h` |
| Switches and things of circuits | `switches.fdg` | `nemilib/world/CircuitDevices.h` |
| Regions as rectangles on the plane and on planets, the drift of water between cells | `region_places.fdg` | `nemilib/world/EvolveArea.h`, `EvolveSimulationLod.h`, `EvolveSurfaceRegions.h`, `EvolvePlanetNutrients.h` |
| What people do once they know something | `society.fdg` | `nemilib/world/SocietyNpcTriggers.h` |
| Flames that take oxygen and give smoke; gases that rise and sink; the pull on grains and soft bodies | `aether.fdg`, `local_pull.fdg` | `nemilib/world/AetherPhysisBridge.h`, `AetherPhysisStratification.h`, `WorldProcessGravity.h` |
| Banks that water takes or feeds; buildings that lose their footing; where clay, loose ground and characters stand; wires along the ground; what weather leaves for plants; dead trees that are used up | `planet_steps.fdg` | `nemilib/world/NereidPlanetBankErosion.h`, `FracturePlanetFoundation.h`, `MorphPlanetModelFrame.h`, `PlanetCharacterGravityFrame.h`, `PlanetGranularPhysicalFrame.h`, `CircuitSurfaceWiring.h`, `EvolvePlanetEcologySampling.h`, `EvolvePlanetForestRetirement.h` |
| Shots without physics, bounces; areas shown on the ground | `homing_shots.fdg`, `area_marks.fdg` | `engine/mechanics/EcsKinematicProjectileSystems.h`, `EcsProjectileSystems.h`, `TelegraphDecals.h` |
| Loads of bodies on snow | `snow_loads.fdg` | `engine/world/PhysisSnowBox3D.h` |

What is left of these files holds the memory of a field and calls the functions. Their `io` layouts did not change, so saved
games open.

## Measured

Linux, x64, Release, GCC. New code is built for the plain x64 (SSE2); the old code of heat and of the ground chose AVX2 at run time.
`Fixed` and `Float` are the two numbers of the simulation.

| Work | Before | Now |
| --- | --- | --- |
| Heat, conduct, 96x32x96 cells | 0.95 ms, 1.16 ms with SSE2 | 0.83 ms |
| Heat, settle, 96x32x96 cells | 1.23 ms | 0.6 ms |
| Soft ground, one step, 512x512 cells | 0.28 ms, 0.59 ms with SSE2 | 0.55 ms (0.30 ms with `--wide`, not in the build yet) |
| Soft ground, one press of a foot | 9.4 us | 8.4 us |
| Soft body of 10x10x10 cells, one tick | 6.2 ms | 6.8 ms (6.5 ms with https://github.com/chromealex/fledge/pull/80) |
| 97,680 liquid particles: a drain, the limit, a sum over all, the zone moves | Fixed 135, 214, 6610, 678 us; Float 56, 170, 6640, 572 us | 389, 440, 6130, 566 us; 285, 383, 6240, 405 us: tune the drains, the region is asked anew for each particle |
| The ground under a liquid, 80 x 42 x 80 samples | Fixed 0.67 ms, Float 0.23 ms | 1.06 ms, 0.68 ms: tune |
| 4000 liquid particles, one step | Fixed 11.8 ms, Float 5.7 ms | 10.1 ms, 6.0 ms |
| Liquid on a lattice of 48x48x48, one step | Fixed 81 ms, Float 40 ms | 28 ms, 22.5 ms |
| Smoke on the lattice, one step | Fixed 45 ms, Float 19 ms | 11 ms, 10 ms |
| FLIP, 4096 particles, one step | Fixed 0.39 ms, Float 0.24 ms | 0.29 ms, 0.24 ms |
| APIC, 4096 particles, one step | Fixed 1.54 ms, Float 1.09 ms | 1.41 ms, 0.87 ms |
| Surface of 1000 particles on 33x33x29 samples | 178 to 257 ms | 7.7 to 11.3 ms |
| Cloth of 24x24 cells, one tick | 0.37 ms | 0.375 ms |
| Debris, 2000 bodies among 1000 boxes, one tick | 10.5 ms | 4.6 ms |
| Loads of a building of 4000 chunks | 1.46 ms | 1.01 ms |
| Split of 32x32x32 cells between 32 sites | 2.6 ms | 1.6 ms |
| PHYSIS, worlds of a random test with all parts | 197 to 236 ms | 213 to 246 ms |
| PHYSIS, 2500 ticks of tornadoes in random worlds | Fixed 84 to 521 ms, Float 194 to 369 ms | 81 to 332 ms, 107 to 237 ms |
| PHYSIS, 30 random worlds with tracks in the snow | 168 to 310 ms | 156 to 218 ms |
| One step of a character, all ways of moving mixed, called from C++ | 0.230 us | 0.224 us |
| Senses, one tick of 16, 64, 256 watchers and as many targets | Fixed 0.09 ms, 0.38 ms, 3.7 ms | 0.06 ms, 0.32 ms, 3.0 ms |
| Two shapes that hit or miss | Fixed 0.37 us, Float 0.45 us | 0.32 us, 0.27 us |
| Whom a blow hits among 1 to 60 bodies, called from C++ | 0.54 us | 0.92 us: the shapes of the bodies are copied on the way to Fledge |
| One tick of the lock on a target, of an attack on an area | 0.236 us, 0.168 us | 0.259 us, 0.191 us |
| One tick of a blow, of a dodge, guard or poise, called from C++ | 0.067 us, 0.033 us | 0.117 us, 0.048 us: the way from C++, which ends with the C++ |
| One tick of a goal of a match, called from C++: zone, clock, bomb, cart | 0.02 us, 0.001 us, 0.01 us, 0.01 us | 0.10 us, 0.04 us, 0.06 us, 0.07 us: the call itself, which ends with the C++ |
| One tick of the lives of 64 players, of who watches whom among 12 | 1 | 1 to 1.1 times as long |
| One tick of a race of up to 8 racers, with the checks of a random test | 1 | 1.15 to 1.2 times as long |
| One step of a vehicle, all kinds mixed, called from C++ | 1 | 1.26 times as long: the way from C++, which ends with the C++ |
| One decision of a driver in traffic | 1 | 0.67 times as long |
| Perks: stat of 12 perks, open an offer, select | 0.14 us, 3.1 us, 0.14 us | 0.13 us, 4.0 us, 0.36 us |
| A summon, the view of a banner, one tick of 200 orbs | 0.42 us, 0.07 us, 2.1 us | 0.80 us, 0.14 us, 2.9 us: the way from C++ |
| 60 ticks of statuses, of a boss schedule, 120 ticks of a boss, 60 ticks of a mob, with the checks of a random test | 22 us, 23 us, 48 us, 50 us | 32 us, 46 us, 70 us, 51 us: the way from C++ |
| A tick of a whole fight with a boss | 9.0 us | 4.7 us |
| Ways of a crowd, a place on a planet: one agent | 101, 1420 ns | 82, 1200 ns |
| Layers of grains on a planet: one cell, one cell with its top | 0.68, 3.7 us | 0.71, 2.9 to 3.9 us |
| Does gravity hold a thing | 55 ns | 59 ns: the way from C++ |
| Traces, things and switches of circuits: one of 4 | 51, 24, 32 ns | 36, 14, 29 ns |
| The same: one of 2000 | 188, 25, 200 ns | 21, 3.0, 3.6 ns |
| Traces on a planet: one of 300; a region at a place | 1.43, 0.42 us | 1.05, 0.44 us |
| Triggers of news, fires in gas, layers of gas: one of 4 | 29, 29, 420 ns | 15, 31, 341 ns |
| The same: one of 2000 | 31, 24, 311 ns | 6.7, 8.9, 222 ns |
| Shots without physics: one of 4, one of 2000, one alone | 14, 11, 4.5 ns | 30, 16, 20 ns: to speed up |
| A circle on the ground, 48 parts, two layers | 2.2 us | 1.6 us |
| 40 ticks of a building that breaks, with the checks of a random test | 657 us | 261 us |
| 60 ticks of wounds, 120 of trains, with the checks of a random test | 133 us, 56 us | 176 us, 66 us: the way from C++ |
| Damage, seats, grip of a vehicle, a random test of each | 30 us, 26 us, 12 us | 50 us, 36 us, 15 us: the way from C++ |
| 60 decisions of a race driver on its own course | 102 us | 79 us |
| 50 rounds of diplomacy with advice, 60 choices of acts and offers | 160 us, 46 us | 227 us, 57 us: the way from C++ |
| Longest ways on foot in a city | 4.8 ms | 3.4 ms |
| Soft blocks, 300 random tests | 150 ms | 116 ms |
| Network, product of matrices 256x256, plain and turned | 2.4 ms, 16.1 ms | 1.5 ms, 2.9 ms |
| Network, convolution 3x3, 1x1, with steps of 2, by channel, transposed | 29.3 ms, 12.0 ms, 13.7 ms, 1.9 ms, 9.3 ms | 20.0 ms, 11.9 ms, 7.2 ms, 1.1 ms, 4.5 ms |
| Network, softmax, resize, transpose of 262 thousand numbers | 0.88 ms, 2.3 ms, 0.88 ms | 0.84 ms, 0.16 ms, 0.25 ms |
| Network, whole numbers: product of matrices 128x128, convolution 3x3 | 2.2 ms, 17.4 ms | 0.48 ms, 5.5 ms |
| Puzzles, solvers: flood, pipes, tiles, blocks | 11.6, 153, 31.3, 881 us | 6.4, 90, 22.2, 164 us |
| Puzzles, solvers: packing, numbers, sokoban (A*), (breadth first) | 29.4, 11.4, 35.9, 312 us | 7.0, 8.1, 7.9, 62 us |
| Puzzles, match-3: a move, a hint | 3.2, 7.2 us | 2.8, 6.0 us |
| Puzzles, one move: pipes, blocks, tiles, numbers, packing | 0.24, 0.21, 0.13, 0.49, 1.63 us | 0.32, 0.31, 0.14, 0.59, 1.89 us |
| Turns, begin (12 to 200), end, queue | 7.2, 0.60, 0.37 us | 1.9, 0.36, 0.34 us |
| Card stack: deal, play, pass, shuffle, turn, view | 3.8, 1.86, 2.7, 4.3, 1.8, 1.8 us | 3.6, 0.72, 0.84, 0.95, 0.38, 0.73 us |
| Factories, a step | 5.1 us | 1.6 us |
| Rhythm: advance, press, begin, check | 0.83, 1.24, 0.49, 0.19 us | 0.54, 0.91, 0.57, 0.29 us |
| Runs: generate, claim, finish, travel | 7.1, 4.4, 3.3, 3.6 us | 2.9, 0.53, 0.46, 0.51 us |
| Card game: setup, step, actions, view | 10.9, 6.7, 3.2, 3.2 us | 8.3, 2.7, 2.0, 2.5 us |
| Card game, a choice of the bot | 43 us | 6.9 us |
| Card game: game of a view, value, faults, library file | 2.7, 0.09, 1.6, 6.7 us | 3.2, 0.25, 1.9, 15 us |
| Tactics: cells in reach of a unit, over storeys too | 14.2, 17.7 us | 8.3, 8.8 us |
| Tactics: a turn, actions, view, a round of orders | 7.1, 4.7, 3.3, 11.8 us | 1.6, 3.1, 1.7, 7.5 us |
| Tactics, a choice of the bot | 77 us | 9.6 us |
| Tactics: line, shot, cover, sight, distance | 0.16, 0.26, 0.15, 0.08, 0.03 us | 0.19, 0.29, 0.09, 0.09, 0.06 us |
| Tactics: check of a state, scenario file | 0.23, 8.8 us | 0.38, 19 us |
| Settlement: a tick with 12 people, with 30 to 80 | 3.6, 20.2 us | 3.7, 13.4 us |
| Settlement, a tick of the planner, small and large | 0.37, 0.46 us | 0.79, 1.27 us |
| Settlement: check of a state, files of laws, planner, grid | 0.41, 13.0, 9.6, 6.7 us | 0.81, 22.9, 15.7, 11.0 us |
| Power grid: a tick with 14 parts, with 50 to 600, what is connected | 1.2, 91, 10.0 us | 0.80, 32, 8.0 us |
| Jobs: a worker takes one, with a condition | 0.040, 0.041 us | 0.061, 0.068 us |
| Minds: remember, recall, what to expect of somebody | 0.17, 0.24, 0.29 us | 0.14, 0.20, 0.22 us |
| Minds: a goal of up to 8, of 60 to 130, a line of a dialogue | 0.28, 2.4, 0.29 us | 0.28, 2.0, 0.29 us |
| Minds: a group of up to 9, larger, an office, a story | 0.55, 2.5, 0.44, 0.55 us | 0.48, 1.7, 0.40, 0.44 us |
| Minds: learning from examples, 40 and 300 | 10.1, 13.1 us | 6.3, 5.7 us |
| Minds: 300 to 2000 places, influence of 200 | 65, 72 us | 19, 20 us |
| Minds: a forecast of up to 4 actions, of up to 32 | 0.37, 1.8 us | 0.41, 2.2 us |
| Minds: a feeling, a fitness, the director, a grant | 0.047, 0.072, 0.054, 0.044 us | 0.063, 0.099, 0.069, 0.063 us: the way from C++ |
| Plans: to a goal with up to 12 actions, with 20 to 60, tasks | 0.83, 1.76, 0.81 us | 0.81, 1.39, 0.79 us |
| Plans: a behaviour tree of up to 20 nodes, of 60 to 300 | 0.13, 0.66 us | 0.16, 0.72 us |
| Plans: a decision by a goal, tasks, a tree | 0.46, 1.18, 0.31 us | 0.48, 0.68, 0.30 us |
| Plans: several good ones, whose turn it is among 3000 | 0.95, 0.92 us | 1.02, 0.59 us |
| Plans: state of an action, a look at the distance, a check of a sequence | 0.030, 0.032, 0.052 us | 0.051, 0.051, 0.095 us: the way from C++ |
| Plans to a goal while a debugger looks on | 1.11 us | 1.37 us |
| 700 ticks of production at once, small and large | 720 us, 273 ms | 317 us, 233 ms |
| Prestige: check of the layers, add to a value, gain, prestige | 1.26, 0.28, 0.97, 2.5 us | 1.62, 0.53, 0.81, 1.8 us |
| One tick of 64 survivors, of one | 5.2 us, 0.13 us | 5.1 us, 0.23 us: the way from C++ |
| One tick of populations and of plants in 8 regions with 8 kinds | 7.5 us, 2.3 us | 5.1 us, 2.3 us |
| One tick of up to 64 animals, of 4 | 18.0 us, 0.78 us | 14.4 us, 0.94 us |
| One tick of 40 pipe nodes, of 40 rooms, of 4 herds with up to 40 animals | 31.9 us, 10.3 us, 17.3 us | 9.3 us, 5.7 us, 8.3 us |
| One tick of 40 ropes, of an aircraft, of a boat with 40 blocks | 109 us, 0.27 us, 0.78 us | 86 us, 0.24 us, 0.75 us |
| One idle tick of 40 doors, 40 things to push, 40 platforms | 3.1 us, 1.9 us, 3.7 us | 2.7 us, 1.7 us, 4.6 us |
| One idle tick of 40 carried things, 40 things that break; with work in it | 1.1 us, 1.1 us; 6.7 us, 5.0 us | 2.1 us, 1.8 us; 6.8 us, 6.2 us: the maps of the state become rows and back, about 20 ns for a thing |
| One tick of a single thing: carried, pushed, a door, a platform, one that breaks | 0.06, 0.04, 0.08, 0.10, 0.07 us | 0.22, 0.12, 0.17, 0.22, 0.20 us: the way from C++ |
| One tick of a settlement of 40 people, a city of 80 lots, 40 lines of buses, 40 quests, 41 heroes | 10.3, 3.6, 61, 11.9, 9.5 us | 3.3, 2.9, 35, 6.8, 6.9 us |
| The same with 2 people, 4 lots, 2 lines, 2 quests, 3 heroes | 0.34, 0.42, 0.65, 0.83, 0.69 us | 0.78, 0.61, 1.04, 0.69, 0.83 us: the way from C++ and the maps of its state |
| One tick of a ball game with 6, 22 and 50 players | 0.30, 1.00, 2.34 us | 0.38, 0.68, 1.21 us |
| One decision of the machine for a team of 3, 11 and 25 | 3.1, 9.7, 21.1 us | 2.9, 8.4, 18.5 us |
| Jobs that wait for places, small and large plan: one run | 6.8, 56 us | 4.1, 21 us |
| The same: comparison; search; trial | 83, 937; 79, 1044; 71, 705 us | 29, 236; 26, 252; 22, 174 us |
| A bot hand to hand, 2 and 12 around it | 0.26, 0.36 us | 0.25, 0.39 us |
| A bot with a gun, 2 and 12 around it | 0.14, 0.26 us | 0.17, 0.28 us |
| Where to aim at somebody who moves; one throw | 0.44; 0.22 us | 0.28; 0.20 us |
| An explosion among 4 and 24 | 0.17, 0.86 us | 0.21, 1.1 us |
| A shot through 1 and 6 layers | 0.05, 0.12 us | 0.11, 0.22 us: the way from C++ |
| A tick of a magazine, of a charge | 0.02, 0.01 us | 0.04, 0.03 us: the way from C++ |
| Parts of a weapon: put one on; all stats, small and large | 0.06, 0.16; 0.12, 0.37 us | 0.11, 0.40; 0.17, 0.55 us: maps of C++ to rows |
| A thing: roll, a new affix, another affix, new values, its stats, check | 0.44 to 1.4, 0.13 to 0.33, 0.30 to 0.61, 0.09, 0.17, 0.07 us | 0.43 to 1.2, 0.20 to 0.48, 0.29 to 0.60, 0.17, 0.23, 0.12 us: the way from C++ |
| Elements on 4 and 24 targets | 0.35, 2.1 us | 0.49, 2.3 us |
| A squad of 4 and 24: roles and places, choice of an objective | 0.33, 1.96 us; 0.10, 0.36 us | 0.32, 1.53 us; 0.16, 0.45 us |
| Promises: accept, settle, check | 0.03, 0.04, 0.005 us | 0.035, 0.06, 0.013 us: the way from C++ |
| Errands of 400 people for a day, those that begin now | 1.57, 0.042 us | 1.67, 0.092 us |
| Clock, shift, next shift, need, weather | 0.003, 0.003, 0.003, 0.001, 0.035 us | 0.025, 0.018, 0.020, 0.018, 0.064 us: the way from C++, which ends with the C++ |
| 448 bridges of all kinds | 146 ms | 114 ms |
| 214 structures, with their coarser meshes | 482 ms | 324 ms |
| 224 buildings with rooms asked for, 103 of them fit | 47 ms | 41 ms |
| 224 houses from boxes: plans, outsides | 2.4, 102 ms | 2.3, 73 ms |
| Walls and signs: 76 surfaces with 128 or 256 points, 24 signs | 201 ms | 43 ms |
| 600 buildings: 3600 ways through the rooms, with the making of the buildings | 9.9 ms | 7.4 ms |
| 5600 files of styles, most of them spoiled: the 1607 good ones | 147 ms | 132 ms |
| 3698 recipes of buildings, 24361 bridges | 25 ms, 35 ms | 24 ms, 34 ms |
| 10151 houses from boxes; 80000 times a style on a house | 11.6 ms, 6.2 ms | 13.5 ms, 10.7 ms (the cost of a call) |
| Body of about 10 zones: check, step with blows, step without | 0.68, 3.7, 1.5 us | 0.72, 4.4, 1.5 us |
| Body of about 10 zones: shot, blast, box around it | 10.3, 2.3, 0.69 us | 4.6, 2.2, 0.66 us |
| Body: profile from a file, one ready layer, how a blow goes along a bone | 38.6 us, 1, 29 ns | 38.6 us, 34, 84 ns (the cost of a call) |
| SHATTER, 800 chunks: a tick without events (4 stages), loads after a change, the same with shared load and bending | 8.5, 344, 562 us | 1.2, 76, 215 us |
| SHATTER, 800 chunks: 200 hits, a blast with splits, 512 bodies begin, a tick of 512 bodies | 17, 11400, 1200, 519 us | 5, 8650, 1840, 478 us |
| Doors: 64 bodies at 8 doors, one body, a point through a seam, a body through a seam | 10.7 us, 189, 24, 587 ns | 22.6 us, 510, 54, 919 ns |
| Rewinding: record, preview, review, 600 frames checked; doubles: record, step | 65, 65, 527 ns, 46.2 us; 15, 27 ns | 98, 80, 590 ns, 10.8 us; 38, 41 ns: the way from C++ |
| Lifts: 127 thousand orders and ticks | 11.5 ms | 16 ms: the way from C++ for each |
| A person who walks through the shapes of the world: step, step in turned axes, sweep | 3.48, 3.61, 1.44 us | 3.56, 3.67, 1.24 us |
| Motion from video, 600 frames, written, read | 11.6 ms, 3.6 ms | 9.5 ms, 2.2 ms |
| Points of a network as joints, one frame | 0.02 us | 0.48 us: tune |
| Picture of 512x512 made twice as large, compared | 28.2 ms, 0.62 ms | 16.0 ms, 0.34 ms |
| 4000 training examples written, read | 0.68 ms, 0.07 ms | 0.67 ms, 0.61 ms: tune the reading |
| File of a guided motion read, written | 1.9 us, 5.4 us | 2.8 us, 7.3 us: tune |
| 1500 scenes of rigid bodies read, made and moved for 8 ticks as World, as Scene | 107.7 ms, 114.9 ms | 116.3 ms, 109.2 ms |
| 400 scenes of meshes with `meshCCD` moved for 8 ticks | 592 ms | 443 ms |
| Overlays of clips, controls of a face (1500 and 3000 random ones) | 9.1 ms, 24.0 ms | 10.6 ms, 23.6 ms |
| 20000 settings of the network that finds people read | 22.9 ms | 43.6 ms: tune |
| 600 notes of walking networks read, their examples made | 7.3 ms | 9.9 ms: tune |
| Models: brushes on a mesh, ways of joints | 15 ms, 2.0 ms | 11 ms, 3.2 ms: tune the joints |
| Models: details baked into textures, elements of a mesh | 46 ms, 23 ms | 38 ms, 53 ms: tune the elements |
| Models: 1200 generated shapes; fur as texture and as tufts | 145 ms, 380 ms | 147 ms, 426 ms |
| Models: 500 random descriptions with changes and cuts | 1577 ms | 1548 ms |
| Models: a picture as a model, views and likeness | 937 ms | 932 ms |
| Models: 600 random volumes, cables, letters, logos and outlines | 1.8 s | 2.2 s: tune the volumes |
| Models: all documents of `examples/modeling` | 8 to 14 s | 7.0 s |
| Models: 4000 whole documents with their files, pictures and the inspector | 19.8 s | 13 to 17 s |
| Models: 600 GLB files; 4000 descriptions, 60 pictures and 12 whole packages; 200 samples and clips (each with its models built) | 3.4 s, 1.7 s, 2.2 s | 2.5 s, 2.0 s, 1.9 s |
| Models: 2000 questions of tools (bodies, pieces, snapping, drags, strokes, clips, joints) | 10.4 s, of it joints 8.8 s | 11.6 s, of it joints 9.8 s |
| Models: one pick on the picture, a snap | 0.03 ms, 0.08 ms | 0.11 ms, 0.15 ms: tune, the whole model is handed over for each |

The temperature of one cell costs a call (0.06 us), so code that reads many takes `HeatField::temperatures()` once.

The liquids work with both numbers of the simulation, `Fixed` and `FloatReal` (`real.fdg`); vectors are in `space.fdg`. Still C++: the
search for neighbours of the particles, the steps on the GPU, components and what walks over them, as they stand on the ECS and on NEREID.

The small ticks (character, blows, vehicles, drivers, perks, summons) are measured with the compiler of
https://github.com/chromealex/fledge/pull/86; the one in `generated/VERSION` is a little slower until it is raised.

## Processes of the world

Microseconds for a tick, C++ and Fledge, with 4,000 cells (CROWD 1,500 people, GRANULAR 16 fields of 128 x 128): IMPRINT 2880 and 411, EVOLVE 1015 and 92, SOCIETY 2312 and
107, CROWD 3005 and 1665, ECHO 3595 and 1226, CIRCUIT 1235 and 164, GRANULAR 2780 and 2345, MORPH 2603 and 541, AETHER 2555 and 860. FRACTURE with 10,000 members at rest
2065 and 268, with a bond that breaks 2650 and 348; power in a net of 10,000 at rest 1237 and 536. They were slow because each tick sorted copies of all rows and made a
`std::map` of them; `ecs.row` finds the row at once, and rows are sorted only when their order can be seen in the result and they are not in order already.

A step works on a copy of its rows (`engine/core/Staged.h`), so one that is refused leaves the World as it was.

## PHYSIS on the ECS

Microseconds, C++ and Fledge, with 3,000 things of nature and a grid of 256 x 256: contacts 1599 and 264, strain 177 and 81, the outbox of what broke 48 and 8, what waits in it
6.3 and 2.0, sleeping chunks 3.8 and 2.1, active cells 324 and 311, a picture of a field 1652 and 744, one of the wind 7850 and 836, tiles of a picture 2356 and 1646, 4,096
questions about the surroundings 154 and 135, storms 12.9 and 3.2. A planet with 2,400 cells of snow: beginning 1700 and 1200, a tick 1080 and 880. A plan for 2,000 fields 490
and 510.

A frame of the weather for the eye 1.78 and 2.45, of the sky 1.62 and 1.54, of nature with 64 x 64 cells 567 and 536, the wind for plants 7.91 and 7.93.

A tone through a building of 1,000 members 251 and 149 microseconds; projecting a shadow 26 and 23 nanoseconds, being carried by it 58 and 44.

## Box3D

Box3D is a package of the Fledge repository, `packages/box3d` (pull request 149 there), not a module here. The same bits as `third_party/box3d` without joined multiply
and add. `third_party/box3d` stays until its last caller has moved. What was compared: docs/agent-handoffs/fledge-box3d-package.md.
Slow for now, to be tuned at the end (600 steps, seconds, C scalar / SSE / Fledge): grid mesh 0.027 / 0.013 / 0.069, wave mesh 0.037 / 0.019 / 0.104, 120 bodies on a
plate 0.304 / 0.176 / 0.417. One thread only.

## Ready, waits for its callers

- `engine/mechanics/laststanding/Standings.h`: `last_table.fdg` and `game/actor_standing.fdg` handle roster admission, results, scoring, atomic elimination and ranking. [Checks](../agent-handoffs/fledge-sim-last-match.md)
- `engine/mechanics/laststanding/Lobby.h`: `last_table.fdg` handles admission thresholds, cancellation, countdown, start and bot fill. [Checks](../agent-handoffs/fledge-sim-last-match.md)

- `engine/mechanics/Perks.h`: `perks.fdg`, `game/perks.fdg`, `game/progression_loading.fdg` and `game/progression_setup.fdg` cover definitions, admission, stat changes, experience, offer decisions and removal. Native library and persistence users still include the header. [Comparisons](../agent-handoffs/fledge-sim-perk-match.md)
- `libraries/include/nemilib/BehaviorData.h`: `game/ai_authored.fdg`, `game/authored_plans.fdg`, `rule_minds.fdg`
- `libraries/include/nemilib/app/Scenario.h`: `app_scenario.fdg`
- `libraries/include/nemilib/app/Session.h`: `app_session.fdg`
- `libraries/include/nemilib/app/MatchBridge.h`: `app_match.fdg`
- `libraries/include/nemilib/app/Binding.h`: `app_screens.fdg`
- `libraries/include/nemilib/app/Screens.h`: `app_screens.fdg`
- `libraries/include/nemilib/app/Theme.h`: `app_screens.fdg`
- `libraries/include/nemilib/app/Lifecycle.h`: `app_screens.fdg`

- `engine/sim/SystemRegistration.h`: `game/system_registration.fdg`, `game/match_run.fdg`, `game/match_setup.fdg`, `game/actor_run.fdg`, `game/field_permissions.fdg`, `game/battle_duel.fdg`, `game/timeline.fdg`
- `examples/native/strategy/Strategy.cpp`: `game/strategy_demo.fdg`, `game/strategy_state.fdg`, `game/strategy_wire.fdg`, `examples/native/strategy/project_native.fdg`
- `examples/native/strategy/Definitions.h`: `game/strategy_state.fdg`, `game/strategy_wire.fdg`

- `engine/game/HeatMap.h`: `game/matter_setup.fdg`, `game/nature_setup.fdg`, `heat_world.fdg`
- `engine/game/GroundMap.h`: `game/matter_setup.fdg`, `ground_world.fdg`

- `engine/net/Reliable.h`: `net_link.fdg`, `net_channel.fdg`, `net_end.fdg`, `net_udp.fdg`, `net_air.fdg`
- `engine/net/LockstepMode.h`: `lockstep_mode.fdg`, `game/match_peer.fdg`, `game/match_client.fdg`, `match_host.fdg`, `net_tickets.fdg`

- `engine/sim/SceneHierarchy.h`: `scene_tree.fdg`, `game/scene_hierarchy.fdg`, `ecs_world.fdg`
- `engine/sim/SceneHierarchySystem.h`: `game/scene_hierarchy.fdg`, `game/match_run.fdg`, `game/system_access.fdg`

- `engine/sim/Command.h`: `game/command.fdg`, `game/live_command.fdg`, `game/replay.fdg`, `game/match_letters.fdg`, `match_bytes.fdg`
- `engine/sim/HostSystems.h`: `game/host_systems.fdg`, `game/shared_match.fdg`, `game/actor_host.fdg`, `people_places.fdg`
- `engine/sim/NativeState.h`: `game/native.fdg`, `game/native_fields.fdg`, `game/match_run.fdg`

- `engine/game/MapGrid.cpp`: `game/map_grid.fdg`, `game/battle_map.fdg`, `game/ground_setup.fdg`, `map_cells.fdg`, `map_ways.fdg`
- `engine/game/GridFields.cpp`: `game/grid_fields.fdg`, `game/grid_field_setup.fdg`, `map_fields.fdg`
- `engine/game/GridFieldData.cpp`: `game/outside.fdg`, `rules_fields.fdg`, `field_start.fdg`, `map_fields.fdg`

- `examples/native/universal_ai_gather/native/CommunityPresentation.h`: `game/gather_presentation.fdg`

- `games/voxel-sandbox/native/VoxelGame.cpp`: `game/voxel_match.fdg`, `game/voxel_actions.fdg`, `game/voxel_player.fdg`, `game/voxel_roster.fdg`, `game/voxel_turns.fdg`, `game/voxel_stream.fdg`, `game/voxel_nav.fdg`, `game/voxel_mobs.fdg`
- `games/voxel-sandbox/native/VoxelGame.h`: `game/voxel_content.fdg`, `game/voxel_world.fdg`, `game/voxel_match.fdg`

States and saves of fights, matches, ways to move, trains, stories and of a body carried by a shadow (`*_states.fdg`, `shadow_rider.fdg`): old and new ran the same
1,200 random matches in each number mode, about 125,000 ticks; answers, states, events, sums and every byte of the saves were equal. The old code refused by not
changing anything; here a step says `false` or `none`, and the state stays as it was.

The old C++ and the new Fledge got the same random liquids and a device that writes down every call and sometimes refuses one: the same calls, bytes and
particles in both number modes (six seeds in fixed point, two in float, 720 runs with emitters, bodies, ground, lack of room and refusals). It has not run on a real GPU yet. `liquid_draw.fdg` the same way: five seeds, 1,300 runs with pictures, meshes, settings and refusals.

Networks: 17 of `tests/neural/fixtures` with four settings and random numbers give the same bits as `NeuralSession` on the processor, and the same calls and
bytes to a device that runs the kernels on the processor, sometimes refuses a call and sometimes gives back a wrong bit (340 cases; 2 differ on purpose: after
a refusal `GPU` asks the device again instead of going to the processor in silence). Entities with networks are the same in both number modes.

Turns of characters to think, their plans with the look of a debugger, and groups with a board, a plan and offices: 1,500 random worlds of 30 ticks (1.45 million
lines), the same answers and the same bytes of every save after every tick, also with damaged saves, budgets of older versions and settings that make no sense
(`tests/fledge/lab_minds/compare.sh turns_plans_groups`).

Hits, weapons, shots, a shooting range, impacts in order, bags and the motion of characters as systems on `ecs_world.fdg`: 1,800 random matches in each number
mode (about 55,000 ticks), the same components, queues, saves, sums and calls after every tick, with damaged saves and settings that make no sense.

Properties that bodies exchange, statuses of an actor, buildings that break, factions with treaties, and what an author writes about a body: 900 random runs in each
number mode (about 60,000 steps), the same answers, states and saves after every step, with damaged saves and orders that make no sense.

- `engine/neural/GpuNeural.h`: `neural_gpu.fdg`
- `engine/neural/NeuralDataset.cpp`: `neural_examples.fdg`
- `engine/neural/NeuralDataset.h`: `neural_examples.fdg`
- `engine/neural/NeuralImage.cpp`: `neural_filter.fdg`
- `engine/neural/NeuralImage.h`: `neural_filter.fdg`
- `engine/neural/NeuralModel.h`: `neural_model.fdg`
- `engine/neural/NeuralOps.h`: `neural.fdg`
- `engine/neural/NeuralPolicy.cpp`: `neural_policy.fdg`
- `engine/neural/NeuralPolicy.h`: `neural_policy.fdg`
- `engine/neural/NeuralRow.cpp`: `neural_model.fdg`
- `engine/neural/NeuralRow.h`: `neural_model.fdg`
- `engine/neural/NeuralSession.cpp`: `neural_session.fdg`
- `engine/neural/NeuralSession.h`: `neural_session.fdg`
- `engine/neural/OnnxReader.cpp`: `neural_onnx.fdg`
- `engine/neural/OnnxReader.h`: `neural_onnx.fdg`
- `engine/animation/AnimationPlayback.h`: `anim_play.fdg`
- `engine/animation/AnimationActionEdges.h`: `anim_ways.fdg`
- `engine/animation/AnimationBudgetPolicy.h`: `anim_world.fdg`
- `engine/animation/AnimationJobScheduler.h`: `anim_world.fdg`
- `engine/animation/AnimationMontage.h`: `anim_montage.fdg`
- `engine/animation/AnimationWorkPolicy.h`: `anim_world.fdg`
- `engine/animation/EcsAnimationSystems.h`: `anim_world.fdg`, `anim_stage_trial.fdg`
- `engine/animation/FacialControlRig.h`: `anim_face.fdg`
- `engine/animation/LocomotionPresentation.h`: `anim_ways.fdg`
- `engine/animation/ModelPoseRetarget.h`: `anim_other.fdg`
- `engine/animation/MotionWeave.h`: `anim_world.fdg`
- `engine/animation/MotionWeaveScheduler.h`: `anim_world.fdg`
- `engine/animation/MotionWeaveSourceBridge.h`: `anim_sources.fdg`
- `engine/animation/MotionWeaveTelemetry.h`: `anim_sources.fdg`
- `engine/animation/MotionWeaveWorkers.h`: `anim_world.fdg`
- `engine/animation/PhysicalPoseBlend.h`: `anim_world.fdg`
- `engine/animation/PoseInertialization.h`: `anim_world.fdg`
- `engine/animation/TraversalPresentation.h`: `anim_ways.fdg`
- `engine/animation/director/ClipBake.h`: `motion_maker.fdg`
- `engine/animation/director/ExternalMotionProvider.h`: `motion_maker.fdg`
- `engine/animation/director/GpuMotionEval.h`: `motion_gpu.fdg`
- `engine/physics/Character.h`: `capsule_walk.fdg` and `rigid_walker.fdg` expose capsule settings, packets, state, pushes and oriented movement.
- `engine/physics/Character.cpp`: `rigid_walker.fdg` answers the motor through the Box3D package on a live `rigid_scene`. Native callers stay on the faster bridge.
- `engine/physics/MeshPairCompute.h`: `mesh_pair_gpu.fdg`
- `engine/physics/StaticBoxBatch.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxBindings.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxEcs.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxPersistence.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxReference.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxRestoreBarrier.h`: `rigid_boxes.fdg`
- `engine/physics/StaticBoxSimulation.h`: `rigid_boxes.fdg`
- `engine/physics/Scene.h`: `rigid_scene.fdg`
- `engine/physics/Scene.cpp`: `rigid_scene.fdg`
- `engine/physics/SceneSweep.cpp`: `rigid_step.fdg`
- `engine/physics/MeshSweep.h`: `rigid_step.fdg`
- `engine/physics/SceneFile.h`: `rigid_files.fdg`
- `engine/physics/SceneFile.cpp`: `rigid_files.fdg`
- `engine/physics/World.h`: `rigid_world.fdg`
- `engine/physics/World.cpp`: `rigid_world.fdg`
- `engine/physics/PolarisBox3D.h`: `rigid_forces.fdg`
- `engine/physics/PhysisBox3D.h`: `rigid_forces.fdg`
- `engine/physics/NexusImpulse.h`: `rigid_forces.fdg`
- `engine/physics/StaticBoxScene.h`: `rigid_forces.fdg`
- `engine/physics/MeshImpactLimit.h`: `rigid_files.fdg`
- `engine/physics/PhysicsComponents.h`: `rigid_world.fdg`
- `engine/destruction/DestructionDebris.h`: `rigid_forces.fdg`
- `engine/animation/director/MotionPath.h`: `motion_maker.fdg`
- `engine/animation/director/MotionProvider.h`: `motion_maker.fdg`, `motion_trial.fdg`
- `engine/animation/director/MotionSequence.h`: `motion_maker.fdg`
- `engine/animation/director/NeuralLocomotionProvider.cpp`: `motion_net.fdg`
- `engine/animation/director/NeuralLocomotionProvider.h`: `motion_net.fdg`
- `engine/animation/director/StubMotionProvider.h`: `motion_maker.fdg`
- `engine/animation/capture/CaptureSkeleton.h`: `capture_take.fdg`
- `engine/animation/capture/LandmarkSets.h`: `capture_file.fdg`
- `engine/animation/capture/LandmarkJson.h`: `capture_take.fdg`
- `engine/animation/capture/FaceJson.h`: `capture_take.fdg`
- `engine/animation/capture/FaceCapture.h`: `capture_take.fdg`
- `engine/animation/capture/TrackCleanup.h`: `capture_take.fdg`
- `engine/animation/capture/FootContacts.h`: `capture_take.fdg`
- `engine/animation/capture/Lifting.h`: `capture_take.fdg`
- `engine/animation/capture/PoseSolver.h`: `capture_rig.fdg`
- `engine/animation/capture/FingerSolver.h`: `capture_rig.fdg`
- `engine/animation/capture/PoseImage.h`: `capture_net_eye.fdg`
- `engine/animation/capture/PoseEstimator.h`: `capture_eye.fdg`
- `engine/animation/capture/NeuralPoseEstimator.h`: `capture_net_eye.fdg`
- `engine/animation/capture/LiveCapture.h`: `capture_live.fdg`
- `engine/animation/capture/CaptureVideo.h`: `capture_live.fdg`
- `engine/animation/capture/GpuCapture.h`: `capture_gpu.fdg`
- `engine/animation/capture/GpuPoseImage.h`: `capture_gpu.fdg`
- `engine/cloth/Cloth.h`: `cloth_state.fdg`, `cloth_batch.fdg`, `cloth_trial.fdg`
- `engine/cloth/Cloth.cpp`: `cloth_state.fdg`, `cloth_batch.fdg`
- `engine/cloth/ClothColoring.h`: `cloth_gpu.fdg`
- `engine/cloth/ClothGpu.h`: `cloth_gpu.fdg`
- `engine/cloth/ClothGpu.cpp`: `cloth_gpu.fdg`
- `engine/cloth/ClothRender.h`: `cloth_view.fdg`
- `engine/cloth/ClothRender.cpp`: `cloth_view.fdg`
- `engine/cloth/TemporalLod.h`: `cloth_batch.fdg`
- `engine/cloth/TemporalLod.cpp`: `cloth_batch.fdg`
- `engine/cloth/Volume.h`: `volume_press.fdg`
- `engine/cloth/Volume.cpp`: `volume_press.fdg`
- `engine/cloth/Xpbd.h`: `cloth.fdg`
- `engine/fluid/GpuLiqua.h`: `liquid_gpu.fdg`
- `engine/fluid/GpuLiquaFlip.h`: `liquid_gpu.fdg`
- `engine/fluid/GpuLiquaFlood.h`: `liquid_gpu.fdg`
- `engine/fluid/GpuLiquaLattice.h`: `liquid_gpu.fdg`
- `engine/fluid/GpuLiquaMesh.h`: `liquid_gpu.fdg`
- `engine/fluid/GpuLiquaSurface.h`: `liquid_gpu.fdg`
- `engine/fluid/LiquaGpuStep.h`: `liquid_steps.fdg`
- `engine/fluid/LiquaRender.h`: `liquid_draw.fdg`
- `engine/fluid/LiquaRender.cpp`: `liquid_draw.fdg`
- `engine/mechanics/GpuUmbra.h`: `mechanic_gpu.fdg`
- `engine/mechanics/GpuResonance.h`: `mechanic_gpu.fdg`
- `engine/mechanics/GpuPolaris.h`: `mechanic_gpu.fdg`
- `engine/mechanics/EcsMechanicSystems.h`: `ecs_world.fdg`
- `engine/mechanics/EcsDamageSystems.h`: `hit_points.fdg`
- `engine/mechanics/EcsTimedMechanics.h`: `flying_shots.fdg`
- `engine/mechanics/EcsWeaponLaunchSystems.h`: `flying_shots.fdg`
- `engine/mechanics/EcsProjectileSystems.h`: `flying_shots.fdg`
- `engine/mechanics/EcsKinematicProjectileSystems.h`: `flying_shots.fdg`
- `engine/mechanics/EcsHitscanSystems.h`: `hitscan.fdg`
- `engine/mechanics/EcsSweepQuerySystems.h`: `hitscan.fdg`
- `engine/mechanics/EcsHitscanResolutionSystems.h`: `hitscan.fdg`
- `engine/mechanics/EcsReactiveTargets.h`: `shooting_range.fdg`
- `engine/mechanics/EcsOrderedImpactSystems.h`: `impact_queue.fdg`
- `engine/mechanics/EcsLocomotionSystems.h`: `motion_world.fdg`
- `engine/mechanics/EcsTransmute.h`: `transmute.fdg`
- `engine/mechanics/EcsTransmuteLease.h`: `transmute.fdg`
- `engine/mechanics/EcsTransmuteBody.h`: `transmute.fdg`
- `engine/mechanics/EcsTransmuteHost.h`: `transmute.fdg`
- `engine/mechanics/TransmuteDocument.h`: `transmute_document.fdg`
- `engine/mechanics/StatusEffects.h`: `actor_statuses.fdg`
- `engine/mechanics/StructureDestruction.h`: `broken_buildings.fdg`
- `engine/mechanics/Diplomacy.h`: `foreign_affairs.fdg`
- `engine/mechanics/AiTreatyPolicy.h`: `foreign_affairs.fdg`
- `engine/mechanics/AiSocialPolicy.h`: `foreign_affairs.fdg`
- `engine/mechanics/Locomotion.h`: `motion_world.fdg`
- `libraries/include/nemilib/BehaviorBudgetEcs.h`: `mind_turns.fdg`
- `libraries/include/nemilib/BehaviorSimulationLodEcs.h`: `mind_turns.fdg`
- `libraries/include/nemilib/BehaviorEcs.h`: `mind_plans.fdg`
- `libraries/include/nemilib/BehaviorIdentity.h`: `mind_plans.fdg`
- `libraries/include/nemilib/BehaviorTraceEcs.h`: `mind_plans.fdg`
- `libraries/include/nemilib/BehaviorBlackboardEcs.h`: `mind_groups.fdg`
- `libraries/include/nemilib/BehaviorGroupEcs.h`: `mind_groups.fdg`
- `libraries/include/nemilib/BehaviorOrganizationEcs.h`: `mind_groups.fdg`
- `libraries/include/nemilib/runtime/Bounded.h`: `runtime_toolkit.fdg`
- `libraries/include/nemilib/runtime/HotReload.h`: `staged_value.fdg`
- `libraries/include/nemilib/runtime/WorkBudget.h`: `runtime_toolkit.fdg`, `game/recurring_work.fdg`
- `libraries/include/nemilib/runtime/StateDiff.h`: `game/library_toolkit.fdg`
- `engine/mechanics/Melee.h`: `combat_states.fdg`
- `engine/mechanics/CombatActions.h`: `combat_states.fdg`
- `engine/mechanics/Weapons.h`: `small_arms.fdg`
- `engine/mechanics/Match.h`: `goal_states.fdg`
- `engine/mechanics/MatchObjectives.h`: `goal_states.fdg`
- `engine/mechanics/LocomotionModes.h`: `locomotion_states.fdg`
- `engine/mechanics/Railways.h`: `rail_states.fdg`
- `engine/mechanics/Narrative.h`: `story_states.fdg`
- `engine/mechanics/Persistence.h`: `state_saves.fdg`
- `engine/mechanics/PolicyCommon.h`: `state_saves.fdg`
- `engine/mechanics/UmbraSupport.h`: `shadow_rider.fdg`
- `engine/mechanics/Locomotion.h`: `locomotion_states.fdg`
- `libraries/include/nemilib/mechanics/EcsImpactQueueSystems.h`: `impact_queue.fdg`
- `libraries/include/nemilib/mechanics/EcsInventorySystems.h`: `carried.fdg`
- `engine/physis/Physis.h`: `nature_world.fdg`
- `engine/physis/PhysisIntegration.h`: `nature_world.fdg`
- `engine/physis/PhysisClimate.h`: `nature_world.fdg`
- `engine/physis/PhysisEnvironment.h`: `nature_world.fdg`
- `engine/physis/PhysisStreaming.h`: `nature_world.fdg`
- `engine/physis/PhysisDisasters.h`: `nature_world.fdg`
- `engine/physis/PhysisForces.h`: `nature_world.fdg`
- `engine/physis/PhysisNatureStress.h`: `nature_world.fdg`
- `engine/physis/PhysisNatureSampling.h`: `nature_world.fdg`
- `engine/physis/PhysisFractureOutbox.h`: `nature_world.fdg`
- `engine/physis/PhysisFractureDelivery.h`: `nature_world.fdg`
- `engine/physis/PhysisSnowpack.h`: `nature_world.fdg`
- `engine/physis/PhysisWind.h`: `nature_air.fdg`
- `engine/physis/PhysisStorm.h`: `nature_air.fdg`
- `engine/physis/PhysisGravity.h`: `nature_air.fdg`
- `engine/physis/PhysisWeather.h`: `nature_air.fdg`
- `engine/physis/PhysisLightning.h`: `nature_air.fdg`
- `engine/physis/PhysisPresentation.h`: `nature_air.fdg`
- `engine/physis/PhysisTornado.h`: `nature_tornadoes.fdg`
- `engine/physis/PhysisTornadoNature.h`: `nature_tornadoes.fdg`
- `engine/physis/PhysisAutoInstall.h`: `nature_map.fdg`
- `engine/physis/PhysisWeatherAssets.h`: `nature_map.fdg`
- `engine/physis/PhysisFieldAssets.h`: `nature_map.fdg`
- `engine/physis/PhysisTornadoAssets.h`: `nature_map.fdg`
- `engine/physis/PhysisSpatialIndex.h`: `nature_index.fdg`
- `engine/physis/PhysisDiagnostics.h`: `nature_index.fdg`
- `engine/physis/PhysisDebugPalette.h`: `nature_index.fdg`
- `engine/physis/PhysisSceneGeometry.h`: `nature_index.fdg`
- `engine/physis/PhysisAutoInstall.cpp`: `nature_map.fdg`
- `engine/world/FractureEcs.h`: `fracture.fdg`
- `engine/destruction/Destruction.h`: `shatter_world.fdg`
- `engine/destruction/Asset.h`: `wreck.fdg`, `wreck_trial.fdg`
- `engine/destruction/Preview.h`: `wreck.fdg`, `wreck_trial.fdg`
- `engine/destruction/Shards.h`: `wreck_shards.fdg`
- `engine/destruction/Net.h`: `wreck_view.fdg`
- `engine/destruction/Adapters.h`: `wreck_links.fdg`
- `engine/destruction/GpuDestructionDebris.h`: `wreck_gpu.fdg`
- `engine/destruction/GpuDestructionLoad.h`: `wreck_gpu.fdg`
- `engine/destruction/GpuDestructionSplit.h`: `wreck_gpu.fdg`
- `engine/destruction/Debris.h`: `rubble.fdg`
- `engine/destruction/Load.h`: `bearing.fdg`
- `engine/destruction/Split.h`: `splinters.fdg`
- `engine/physis/PhysisAreaSnowpack.h`: `snow_volume.fdg`
- `engine/physis/PhysisPlanarSnowContacts.h`: `nature_prints.fdg`
- `engine/physis/PhysisSnowContactFootprint.h`: `snow_prints.fdg`
- `engine/physis/PhysisSnowContactIntegration.h`: `snow_prints.fdg`
- `engine/physis/PhysisSnowContactKernel.h`: `snow_tracks.fdg`
- `engine/physis/PhysisSnowContacts.h`: `snow_prints.fdg`
- `engine/physis/PhysisSnowNativeLoad.h`: `snow_tracks.fdg`
- `engine/world/PhysisPlanetSnowBridge.h`: `game/planet_snow_world.fdg`
- `engine/world/PhysisPlanetSnowContacts.h`: `game/planet_snow_world.fdg`
- `engine/world/PhysisPlanetSnowIntegration.h`: `game/planet_snow_world.fdg`
- `engine/world/PhysisNaturePresentation.h`: `nature_frame.fdg`
- `engine/world/PhysisNatureGrass.h`: `nature_frame.fdg`
- `engine/world/PhysisWeatherPresentation.h`: `nature_eye.fdg`
- `engine/world/PhysisSkyBridge.h`: `nature_eye.fdg`
- `engine/world/PhysisNatureFallHost.h`: `nature_falls.fdg`
- `engine/world/PhysisTerraWeaveFallBridge.h`: `nature_falls.fdg`
- `engine/world/PhysisNatureRuntime.h`: `nature_runtime.fdg`
- `engine/world/PhysisNatureRuntimeConfig.h`: `nature_places.fdg`
- `engine/world/PhysisNatureFxHost.h`: `nature_runtime.fdg`
- `engine/world/PhysisNatureAudioHost.h`: `nature_runtime.fdg`
- `engine/world/PhysisNatureCues.h`: `nature_cues.fdg`
- `engine/world/PhysisTornadoCues.h`: `nature_cues.fdg`
- `engine/world/NereidPhysisWindBridge.h`: `nature_runtime.fdg`
- `engine/world/fledge/NatureView.cpp`: `nature_frame.fdg`
- `engine/world/fledge/SeenWeather.cpp`: `nature_eye.fdg`
- `engine/world/fledge/NatureFalls.cpp`: `nature_falls.fdg`

PHYSIS above: one program held the old C++ simulation and the new world, gave both the same random options or maps, pieces, places and questions, and compared all
saved bytes, moves, damage and answers after every tick: about 700 worlds in fixed point and in float, no difference. `nature_map.fdg` gives the fields of a map with
`trackedFields` to whoever keeps the list of runtime fields (`PhysisRuntimeFields.h`), which has not moved. Times were not taken.

What a client sees of nature and the plants that wind breaks, the same way: 308 random worlds in both number modes, some 7,000 ticks, with frames, weather for the
eye, clouds, all calls to effects, voices, plants, water and sky, the ledger of falls, repairs, bodies that a lab program made up, and damaged saves. No difference.
One was left out: a camera at a place that is not a number, where the C++ asked the C library what is undefined. Hosts give `nature_runtime.fdg` their effects,
voices, scenery and sky as functions; the owner of the land gives `nature_falls.fdg` its plants. Still in C++: putting the built-in sounds into a bank
(`addPhysisNatureSounds`), it goes with the bank, and `PhysisNereidNatureBridge.h`, which waits for the water contacts of NEREID.

FRACTURE and SHATTER the same way: 230 random worlds (walls with children, bonds, hits, blasts, splits, bodies, poses from outside, answers to news, entities that
vanish, parts of saves with broken bytes) in both number modes, some 9,000 ticks: the same saves and answers. `world_saves.fdg` has the parts of a save for all
worlds of Fledge.

Snow and tracks in it the same way: 320 random worlds in both number modes (flat maps with sleeping parts, planets and moons, wrong weather, wrong loads, cells that
are gone, broken saves), all bytes of the saves and all answers after every tick equal.

## SYNAPSE session checks on macOS arm64

The CPU session test runs 17 ONNX fixtures with four option sets and five inputs per set. On macOS arm64 the original C++ and Fledge
agree on all 17 cumulative checksums. The final one differs from the original test reference. The test selects the
[measured C++ sequence](../agent-handoffs/fledge-sim-neural-macos-arm64.md) only for that target. All other targets keep the
existing final checksum. The inference code and floating-point flags are unchanged.

## Headless path and crowd measurements

The [headless actor runner](../agent-handoffs/fledge-sim-headless-actor-map.md) resolves explicit `--map`
paths with the native filesystem join rules. Manifest files and collision assets still use the project reader.

`game/headless_bench.fdg` uses the match's grid, navigation mesh, flow fields and simulation clock to run
`--bench-paths`, `--bench-nav` and `--bench-group` from `apps/headless/main.cpp`. Wall-clock measurements are diagnostics.
See [comparison with the native executable](../agent-handoffs/fledge-sim-headless-bench.md).

## Replay diagnostics

`game/headless_desync.fdg` captures the sections of a replay at a chosen tick and compares reports with
`desync.fdg`. The same replay checks and match state feed playback and diagnostics.
See [native report checks](../agent-handoffs/fledge-sim-headless-desync.md).

## Slow places left for the end of the move

- [Rigid walker](../agent-handoffs/fledge-sim-rigid-walker.md) still takes 1.98 to 3.56 times the original C++ per tick in nine arm64 Release scenes. Keep native callers on their current path. Profile query traversal and shape casts in the package before changing that choice.
- [Application sessions](../agent-handoffs/fledge-world-app-session.md) took 3.83 ms versus 1.67 ms for 100000 short scenarios and 0.438 ms versus 0.429 ms for a long session. [Staged values](../agent-handoffs/fledge-sim-staged-value.md) took 0.246 ms versus 0.214 ms for 200000 updates. These are isolated measurements.

- `neural_session.fdg` runs each step on one thread; `NeuralSession` splits large ones over the pool of the host (`SessionOptions::workers`). The language lets
  the parts of a `parallel for` write only what is their own, so the kernels of `neural.fdg` have to write into a list of the part first. Not measured yet.

- `anim_world.fdg` plays the figures of a stage through `run: fn(int, fn(int))` of the host; without one (`in_turn`) on one thread, where `AnimationJobScheduler` used the pool of
  the engine. A `parallel for` may not change what the figures keep. Not measured yet.

The owner decided on 2026-12-29 to move the rest first and to tune afterwards, before 6.0.0. Now divided by before:

- Most of these are small calls, where the way from C++ to Fledge costs more than the work. They get faster by themselves once the caller is Fledge too: clock and
  weather up to 1.9, amounts of prestige 1.9, single moves of puzzles, wounds 1.3, due errands 2.2, items through a pack 1.8, equipping 1.7 to 2.3, demand of a small
  process 2, carrying with idle hands 1.8, one survivor 1.8, style on a house 1.7, whom a blow hits 1.7, summons 1.9, orbs 1.4, lifts 1.4.
- Larger ones: prestige layers 1.3, tactics (line, shot, reading files 2.2), card game (actions, faults, reading a library 2.2), colony (claim 1.5, plan 2 to 2.7, reading 1.8),
  care of vehicles 1.2 to 1.6, races 1.2, diplomacy 1.4, plans as trees 1.24, exchange of minds 1.14, a body under blows 1.14, box houses from files 1.17, ball games with
  few players 1.2.
- Wires along the ground of a planet: 1.26 for 4 nodes (1.18 and 1.49 microseconds), 1.13 for 1000.
- Cutscenes: a step of a small scene 1.65 (1.0 to 1.7 microseconds), checking a library 1.25, reading its file 1.35, judging one key 1.6, starting one 2.1.
- Reading the rules of a file, once when a game loads: 1.0 to 1.8 for whole files (vehicles 17.1 and 17.5 microseconds, an encounter 21 and 34, blocks 9.4 and 14.4), 2 to 4.5 for
  very small ones (a race 0.13 and 0.35), up to 18 for a file of one or two numbers or an empty one (0.01 and 0.13).
- Reading plans and stories, in nanoseconds, C++ and Fledge: a set of plans 7052 and 7147, one plan 1339 and 2019, a profile 950 and 1117, weights 1105 and 1905, samples
  1418 and 2139, a pace 1090 and 1662, places 862 and 1101, stories 28273 and 32424, 35831 and 37350, prestige 4904 and 6222.
- Devices, nanoseconds, C++ and Fledge: a frame 10675 and 15197, an envelope 4714 and 10279, one to send 1603 and 4724, readings 1422 and 4025, one sighting in a room
  130 and 1525.
- Worlds of blocks, 348 pieces, milliseconds: the ground 84 and 54, light 165 and 74, but faces 55 and 76 to 102, 200 steps of liquids 2.7 and 6.5 to 10, faces after an edit
  8.7 and 12.5 to 21.
- Last one standing, nanoseconds: the same for steps of players; the order of all 210 and 1599, one place against the circle 3 and 23 or the zone 10 and 29, a place in the
  flight 1 and 26.
- Secrets, nanoseconds: what a player sees of 120 cards 20772 and 11449, the check of a whole state 852 and 3347, moving a card 42 and 62, a seal 1314 and 760.
- Races from the start to the results: pedals of 8 cars 2927 and 2808, a step 1712 and 1756.
- Files of LIQUA, nanoseconds: reading a full pool 2517 and 4682, a lake 1096 and 2194, a flood 1769 and 3639, a small one 557 and 972; writing 10683 and 14785, 4687 and 7108,
  5602 and 10186, 2283 and 3932. Files of destruction, reading and writing: 15238 and 20199, 24207 and 27711, 3549 and 5825; settings 812 and 1826.
- PHYSIS: reading a map 74 and 120 us, whether a field of an edit is sound 0.044 and 0.075 us, colours of 4,096 points 48 and 70 us.
- PHYSIS: a frame of the weather for the eye 1.78 and 2.45 us, the rules of a map for its pictures 0.21 and 0.64 us.
- Small steps of mechanics, nanoseconds: a plate 9 and 15, a hit on it 2 and 16, a tone 8 and 14, a weapon in a tick 23 and 46.
- Stories, microseconds: a tick of a scene in which nothing happens 0.17 and 2.2, one with a command 3.1 and 12.3 (the story and the state cross the border at each
  call), the check of a story 4.4 and 3.6. Small stories: what may be chosen 0.05 and 0.78, a choice 1.46 and 2.24.
- Attacks, nanoseconds: a windup 1.8 and 5.1, a rest 1.8 and 12.
- Small mechanics, nanoseconds: a kick 0.5 and 11, a spread 2 and 18, a projectile 44 and 74, a stick 3 and 11, a question to a stock with 20 tickets 147 and 585, keeping and
  giving back 116 and 628, a sighting of 16 45 and 113, the worst of 16 40 and 71, a tick of a sequence 2 and 30, a menu of 8 125 and 363, what a bot is told of 12 targets 224
  and 537. The lists cross the border at each call; it goes away with the C++ that calls.
- What an edit of a cell of a planet touches, nanoseconds: 138 and 578. Digging 4700 and 6800; turns of 256 entities 1260 and 2330; a lamp 4 and 24, a step of a wheel 10
  and 23. Faster: pieces around a place 40 cells wide 2580 and 520 microseconds, 32 free places 11 and 0.9 microseconds.
- SHATTER: the beginning of many bodies at once (1.5 times), adding chunks one by one (1.25 times). Doors: 64 bodies at 8 doors (2.1 times).

## Differences

- In the float mode what is not a number is refused by the checks of settings and states, as the C++ did: ask `real.in_range` and `real.at_most`, not
  `!(x<low)&&!(high<x)`, which is true of it. Where the C++ asked only for what lies outside (`x<low||x>high`: the state of a moving body, recoil, the grip of a
  road), it still passes.
- Baked textures: a ray that meets an edge of two triangles at the same distance may take the other triangle than the C++ took. One texel in 4000 random documents.
- A rule file with several faults may be refused for another of them than before. With one fault the text is the same.
- In a file of LIQUA a number with an exponent, one that is too large and a fault of a flood come back as the text of an error with its place (`liqua.volumes[0]: ...`);
  before, some of them came out as an exception.
- A whole number in the profile of a device that is too large is a `ProfileError`; before it was a `JsonError`.
- The small C++ helpers for adverts (`iBeacon`, `eddystone`, `btHome`, `FrameProfile::decode` and the like) are in `beacons.fdg` and `beacon_files.fdg` and have no C++ name any more.
- Kept as it was: an ore or a tree that starts at a negative x or z never comes out in a world of blocks (32-bit addition without a sign in the C++). To mend it would change
  worlds that exist: the two conditions `x0<0||z0<0` in `voxel_maker.fdg`.
- A whole number in a prestige file that is too large comes back as the text of an error; before, `prestigeFromJson` let the exception through.
- A boss whose attack in progress is unknown (a broken save) gets no rest after it; the C++ threw an exception.
- An unknown kind of a wound or an illness in a broken save is refused; the C++ threw an exception.
- A cutscene whose saved state sends somebody to a mark that the scene does not have goes on without the mark; the C++ threw `std::out_of_range`.
- `confirmSummon` that refuses leaves the points as they are; before it wrote an empty record of points.

- `HeatField` and `GroundField` have no choice of a SIMD backend any more: there is one code.
- A soft body that is thrown stops 1 km from the corner of the field. The C++ ran over the end of its numbers there and could
  loop for ever. Up to that place the numbers are the same.
- Files of bridges: spans, seeds and triangle counts beyond any whole number (1e20 written out) become the largest allowed value; the C++ had an
  undefined result.
- The graph of a building must be mutual: if chunk A names B as a neighbour, B names A. A graph that does not is refused; the C++ took it
  and gave loads without a meaning.
- Wind, storms and gravity are gathered from the world once (`windRows`, `gravityRows`) and then asked for many places, instead of a walk
  through the world for each place. `advanceWith` gives the forcing of up to 256 cells in one call; `forcingAt` and `stormForcingAt` are gone.
- `planSnowTransfer` and `applySnowTransfer` are gone: the drift between columns is a part of the tick of the snow.

- `StormEvent`, `TornadoTrack`, `TornadoNature` and `NatureCarriable` begin with their numbers, in the order of `tornado.fdg`, so the rules
  work on them in place. Saves keep their order.
- A burning spot of a map (`applyIgnition`) with a radius of more than 512 cells lights the grid; before it lit nothing.

- `stepColony` gives `nullopt` and leaves the state as it was when laws or a state name something that is not there; before it threw
  `std::out_of_range` halfway. Settlement files with a number such as `00` are refused.

- `advanceOffline` works with the amounts and not with a matrix for all amounts, so it also gives a result where only that matrix would have had more than 4104 digits.
- `planDailyErrands` takes the engine's `Random` and no other generator.

- Structures: a thin plate over a body whose lower edge is square and whose upper one has cut corners is left out. The C++ took corners from behind the end of
  a list there.
- `generateBuilding` gives `nullopt` when the door has no place on any side; the C++ divided by zero.

- A whole number beyond 64 bits in the profile of a body (`AnatomyJsonReader`) is told with its place, as "value out of range"; the C++ said that
  the integer is out of range without a place.
- Files of motion and of motion from video: numbers that are not finite are written as 0; the C++ wrote `nan`, which no reader took. A file of points that is
  refused gives an empty track without a name of its kind. `readHandFrame` is gone, as nothing called it.
- Pictures for networks and files of training examples of more than 2 GB are refused. The sizes in a PPM must be plain digits.
- Trials of things that break (`wreck.fdg`): the `checksum` is that of what a save would hold, the C++ one was that of a whole `Simulation`, so the numbers differ. A
  file that is not JSON says "not JSON" without the place. A building that finds no room leaves behind what was made of it until then, as in C++.
- Cloth in Fledge: grids with the same traits are the same grid, so cloths of two of them can share a step too. The cloths that move are taken in their order (the C++
  took them in the order of hashes, which had the address of the grid in them). A step makes new lists for places and speeds, so that many can be solved at once.
- MIMIC in Fledge: the kinds of eyes are a list of the host and not a global one; a kind with a known name is always refused, also the same one again. A video or
  a camera gives pictures as RGBA. A film that fails gives only its error, not what was found before.
- MIMIC: `smoothTrack(track, settings)` smooths all joints; `smoothJoint` is gone.
- Scenes of rigid bodies: the whole file is read before the first body is made, so a fault of a later body is told before one that only Box3D can find in an
  earlier body. The turn of the frames of a distance joint is no turn at all; before it was four zeros.
- Meshes with `meshCCD`: where several pairs of triangles meet at the same time and equally near to the middle, the one with the lowest numbers counts; before it
  was the one that a tree of Box3D gave first. With the same choice in the old code all numbers are the same.
- The network that finds people: settings that are not a finite number, or are written in hexadecimal, count as 0.
- SHATTER: when a chunk splits that has several bonds to one neighbour and more than 16 neighbours, its bonds go over in the order of the World. The C++ sorted them with
  `std::sort`, so among equal neighbours the order was that of the library.

## Loops that become SIMD

The C compiler makes SIMD of a Fledge loop when the bounds checks can leave it: the innermost `for x in a..b`, an index that is the
loop variable plus something that does not change, the array in a local variable, the reads outside of `unchecked(...)` and only the
arithmetic inside. `_pair` in `heat.fdg` and `_move` in `soft_ground.fdg` are examples.

Only few arrays may be in such a loop (up to four or five), as GCC gives up on more places that could overlap. So `heat.fdg` takes the
neighbours two at a time.

A choice in such a loop must not have the arithmetic behind it: write `1.0-min(1.0, a)` rather than a way out at 1 (`rest` and `spike` in
`real.fdg`). Fetch what lies scattered in one loop and do the roots and divisions in the next one (`_press` in `liquid.fdg`).

Do not take big arrays from the system at each call: 0.4 ms for the two of `conduct`. Work with a few rows (`soft_ground.fdg`), or let the
caller keep them.

Sums that belong together stay in the registers with `f32x4` of the module `simd`: `_tile_wide` in `neural.fdg` holds 32 sums in eight
vectors. With `f32x8` GCC works on single numbers.

A small function that is called at several places and for every item often stays a call. Write its lines into the loop, or call it at one
place (`step` in `liquid_flip.fdg`).

A loop with several arrays has one long condition in the C, and GCC then takes the fast copy of the loop for a rare case and makes no
SIMD of it. `tools/fledge/generate.py` marks these conditions as likely.

## Project ECS rollback

Cover components and resources installed by project modules outside the
built-in world snapshot. Use the existing schema readers after restoring
entities, both for ordinary moments and on the first write to a shared one.
Check the checksum after rewind and after rejecting a damaged save.

Native presentation callbacks. Follow Native.cpp in registration order,
separate typed viewer authorization from legacy state, isolate snapshots
and candidate metadata, and keep the first component owner authoritative.

Headless actor streaming. Compare ActorRunner.h and makeContentReader.
Check relative content paths and cap reads at 32 MiB for collision assets.
Test valid paths, traversal and size boundaries in actor_content.

Headless actor streaming on disk. Compare the native and Fledge CLI with
one collision cell in a loose project, a stored pack and a local split pack.
[The disk check](../agent-handoffs/fledge-sim-actor-content-disk.md) must
prefer packed bytes to a corrupt loose cell during play and verification.

Actor authority snapshots. Extend [the wire records](../agent-handoffs/fledge-sim-actor-wire-objects.md)
to projectiles, loot and vehicles. Compare bytes to Session.cpp and exercise
visibility limits, invalid records, changes and removals through the delta channel.

Actor authority views. Add [the local standing and racing fields](../agent-handoffs/fledge-sim-actor-wire-views.md)
to the global record through the existing match views. Compare the original
authority's per-seat bytes on the actor match fixtures and check malformed counts.

Actor locomotion over protocol 6. Keep [the full body](../agent-handoffs/fledge-sim-actor-wire-modes.md)
private to its owner. Verify the C++ records, remote wall running and grapple
poses, life and seat visibility, and refusal of malformed mode records.

Shared arena grid records. Use the existing visibility and nearest-object
selection, match the C++ packet budget and verify [entity and solid body
records](../agent-handoffs/fledge-sim-actor-wire-grid.md). Check shared
damage through the shared match setup with one project reader.

Client prediction in non-streamed arenas. Keep a replica host, reconcile
structure colliders from accepted views and run the existing motor with
unacknowledged inputs. Verify [client motion](../agent-handoffs/fledge-sim-actor-prediction.md)
against the shared authority before and after removing a wall.

Streamed collision for client prediction. Prepare both predicted and confirmed
regions via the existing actor land loader. Verify [prediction at the coverage
edge](../agent-handoffs/fledge-sim-actor-prediction-stream.md) and walk the
streamed example through the doorway and into the wall.

Classic protocol 6 snapshots. Reuse existing character, entity and round
codecs, preserve vector order, and feed the same client reconciliation path
as deltas. Verify [classic packets](../agent-handoffs/fledge-sim-actor-wire-classic.md)
against the native encoder including sparse traversal and malformed tails.

Shared combat and path workers. Follow the [shared arena fixture](../agent-handoffs/fledge-sim-shared-crowd.md)
for 240 guards, changing worker counts and rollback. Exercise projectile,
blade, grenade, body, character type and save checks against native results.

Commander seats in deterministic shared arenas. Send a full match and
tick commands using the protocol 6 [commander channel](../agent-handoffs/fledge-sim-actor-commander.md).
Test joining during play, identity checks, restarts on checksum mismatch,
walker release and commander silence. Keep streamed and persistent maps out.

Full [shared triggerlab](../agent-handoffs/fledge-sim-shared-triggerlab.md)
with both system families. Compare command order, scripted grid AI, actor and
grid results, save replacement, rollback and replay with the native scenario.
Include the real typed car and road_race template plus the remaining
visibility and isolated host checks in the same verification.

### ORCA constraint storage

Reuse velocity constraints within each worker and use scalar intermediates
in the shared CPU solver. Compare against the pre-switch movement benchmark
and the existing packed solver results in fixed and float modes.

### Match compute device changes

Check synchronous ORCA and LIQUA availability together on host changes.
An asynchronous render device may serve only ORCA. Check failure, detachment
and replacement against GameCore::setCompute before migrating live substeps.
See [device checks](../agent-handoffs/fledge-sim-match-compute-device.md).
