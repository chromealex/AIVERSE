# Fledge: people, actors and the regions they own

Store the queue, ledger and cold payloads in the ECS registry. Exercise shared snapshots, retries and idle ticks. See [checks](../agent-handoffs/fledge-actors-region-snapshots.md).

Capture grouped ownership changes in the same transaction journal as individual moves. Verify actor restart frames against native matches. See [checks](../agent-handoffs/fledge-actors-region-reconcile.md).

Stage ledger decoding, deliver bounded revision pages and capture changes through explicit reversible transactions. See [checks](../agent-handoffs/fledge-actors-region-mutations.md).

Share spatial collider generations and staged publication over world_solids. Verify stream residency and stale writes against native worlds. See [checks](../agent-handoffs/fledge-actors-spatial-world.md).

Process saved activation requests through the shared controller at a structural barrier, with reference admission and ordered retries. See [checks](../agent-handoffs/fledge-actors-region-lifecycle.md).

Register the shared cold resource, marker and optional anchor with persistent ECS and verify ownership on load. See [checks](../agent-handoffs/fledge-actors-region-cold-load.md).

Park typed region payloads at the tick barrier, update them in stable order and restore or retire whole groups through the ECS. See [checks](../agent-handoffs/fledge-actors-region-dormancy.md).

Share the bounded RegionColdStore archive with actor saves and validate versioned payloads before replacing sleepers. See [checks](../agent-handoffs/fledge-actors-region-cold.md).

Preflight dirty region groups and publish decoded marks and move requests only after validation. See [checks](../agent-handoffs/fledge-actors-region-pending.md).

Give the threaded cell fixture a distinct result type so unrelated fallible ECS integer factories remain local in combined tests. See [checks](../agent-handoffs/fledge-actors-cell-worker-test.md).

Earlier stages of this part are in [world.md](world.md). Times are microseconds with gcc on Linux, the C++ before and now.

- [Voxel mobs](../agent-handoffs/fledge-actors-voxel-mobs.md) use the player motor with their own height and speed. Spawn checks and best-first paths read resident blocks and light. The roster owns all saved state.
- Who owns what in the regions of the world (`region_book.fdg`) is the same to the bit: random things that come, go and move, transactions, saves,
  changes since a revision (`tests/fledge/region_book.cpp`). The rows lie in three lists of `RegionEntityLedger`, so a copy of a World copies lists and
  not trees: 10,000 things come in 1164 instead of 2987, a copy takes 25 instead of 953, 1000 things move in 135 instead of 597.
- The look over all owners at the end of a tick (`region_owners.fdg`) is the same to the bit in random matches of five kinds, with cars that people
  sit in, handles that are used again, saves and broken ids (`tests/fledge/region_owners.cpp`). A tick with 20 people and 500 things takes 60 to 200
  instead of 180 to 610.
- `find` of the ledger points into a list: a record stays where it is only until the next change.
- Regions that rest (`region_rest.fdg`: who wakes, what may rest, which entity has which lasting id, who belongs to a car) are the same to the bit in random
  matches, crews and lists of ids (`tests/fledge/region_rest.cpp`). A tick of a match with 1000 things takes 1304 instead of 2819, the lists of 10,000 ids 317
  instead of 4556.
- `RegionLifecycleRuntime.h` now schedules the shared controller. The ECS registry holds all three resources and detaches only the ones acquired for writing.
- The rules of a match (`match_config.fdg`) give the same values, texts of errors and asked keys for 60,000 random documents
  (`tests/fledge/match_config.cpp`). Slower: one reading of a full document takes 44 instead of 37.
- What somebody changes on a digital person by hand (`people_edits.fdg`: files of weights, joints, shapes and ways of the face, lists of changes, the
  description of the window) gives the same documents and texts of errors on 45,600 random ones (`tests/fledge/people_edits.cpp`), in about the same time:
  a list of changes 84 instead of 73, 65,536 weights are read in 33.8 ms instead of 30.9 and written in 33.3 ms instead of 41.2.
- How a person is shown (`people_show.fdg`: settings of a preview and of the quality, the way between faces, soft edges of hair cards, coarse levels) is the
  same to the bit on random settings, materials and models (`tests/fledge/people_show.cpp`). Levels take as long as before. Slower: a step between faces
  with its shapes 3.6 instead of 1.8, the edges of a set of cards 5.3 instead of 3.5, a document of settings 5.3 instead of 4.1.
- The map of a match (`match_map.fdg`: walls, turned boxes, starts, ladders, places for the bomb, loot, cars, houses with things in them, surfaces) gives
  the same worlds and texts of errors for 20,000 changed maps, and the look over a match before it is saved or taken in (`match_saved.fdg`) says the same
  of 30,000 matches with wrong values (`tests/fledge/match_map.cpp`). A small match starts in 230 instead of 262. Slower: a save of a match with four
  people and 12 ticks of history takes 79 instead of 66, as the match is written into a list of numbers first.
- The pass that finds the triangle under the pointer (`sculpt_ids.fdg` behind `SculptGpuIdPass`) sends the card the same buffers, kernels and draws and
  refuses the same on 18,000 random looks with wrong values and a card that fails at any call (`tests/fledge/sculpt_ids.cpp`). When one buffer cannot
  be made, the others are not asked for any more. A look at 80,000 triangles takes 2.0 to 2.2 ms with the corners from the processor and 3.7 with those
  from the card, on a card that does nothing.
- The kernels that move a face (`face_card.fdg` behind `GpuActorStream`, `GpuMorphDeformer`, `GpuMorphMeshStream` and `GpuMorphSharedAsset`, which keep one
  row of numbers each, `FaceCard.h`) see the same buffers, numbers and order on 6000 random scenes with two people, wrong values, lost frames and a card
  that fails at any call, as Metal, Vulkan and GLES (`tests/fledge/face_card.cpp`). Without a fence on Vulkan a refusal now gives its reason, before it
  was silent. A face of 50 shapes on 20,000 vertices takes 0.48 instead of 0.48 on Metal and 0.94 instead of 0.82 on Vulkan, on a card that does nothing.
- The moving parts of buildings (`house_panes.fdg`, `lift_passage.fdg`, `room_sight.fdg`, the stairs in `building_route.fdg` and the orders of lifts in
  `lift_frames.fdg`): boxes of doors, gates, windows and roofs that slide, doors and floors of lifts, ways over stairs, cells of the mesh of ways that a
  box touches, the way out of a lift, passengers that ride, rooms one sees through doors. They are the same to the bit in both kinds of numbers for 400
  houses, 24,000 views and 1500 rides (`tests/fledge/house_panes.cpp`). Slower: a place or the halves of a door take 0.05 instead of 0.002, as each is
  a call now; the rooms one sees 3.7 instead of 2.9.
- Tiles of a large ground (`ground_stream.fdg`: which stay loaded; `sparse_ground.fdg`: which a brush makes, which are flat, how fine each is drawn;
  `authored_ground.fdg`: heights and slopes of tiles that somebody made; `snow_cover.fdg`: how snow on them looks) are the same to the bit on 3000 ways of
  eyes, 600 painted grounds, 24,000 places and 4000 tiles with snow (`tests/fledge/ground_tiles.cpp`). 1600 tiles in sight take 266 instead of 1399. Slower: a
  plan for one eye 1.7 instead of 1.3, for 32 eyes 66 instead of 39; which of 1600 tiles are flat 40 ms instead of 25; a tile of 33 corners for the eye 153
  instead of 71 (the triangles are made twice); one height 0.055 instead of 0.022, a slope 0.47 instead of 0.16, the parts of a rectangle 5.5 instead
  of 1.2, snow of a tile 5.5 instead of 3.6.
- A forest (`forest_wind.fdg`: wind at a place and how a tree leans; `owned_ground.fdg`: which part of the ground has its trees from the forest and which
  from the far picture; `forest_view.fdg`: which plants one sees after some were cut, fell, died or grow again, groups of the same tree and level, the
  nearest tree, trees in a rectangle, squares around the eye, the box around a square) gives the same as before in 3000 winds, 6000 grounds, 600 pictures
  and 3000 steps of 12 forests with wrong values among them (`tests/fledge/forest_view.cpp`). What is known of single plants lies in rows in order now
  (`TerraWeaveForestPlants.h`); a single change among very many moves the rows behind it. The nearest tree takes 0.40 as before. Slower: what one sees of
  9400 plants 2014 instead of 1295, groups of 20,000 plants 2226 instead of 1141, trees in 20 m 2.2 instead of 1.1, how a tree leans 0.036 instead of 0.028,
  the wind at a place 0.055 instead of 0.034.
- How trees are drawn (`forest_draw.fdg`: where each stands, how it turns and leans, its branches, how bright its crown is, colours of the seasons, which
  squares are left out of the shadows; `wind_sway.fdg`: the numbers that the shaders of the wind get) is the same to the bit in 6000 frames with wrong trees
  among them, 60,000 winds and 4000 lists of squares (`tests/fledge/forest_draw.cpp`). 2000 trees with parts that the card bends take 268 instead of 298.
  Slower: 2000 trees with branches 1594 instead of 1317, 2000 cards 513 instead of 462, the wind of one crown 0.021 instead of 0.016.
- What a large ground has to do when it changes or the eye moves (`ground_tasks.fdg`: tiles that a change touches, tiles to build now or later, IDs kept
  for fine snow, the highest and lowest point of a tile and the box around it, grass near the eye) is the same to the bit in 90,000 random cases with wrong
  ones among them (`tests/fledge/ground_tasks.cpp`). Slower: a change on 256 tiles 2.8 instead of 0.6, a step of the eye over 256 tiles 36 instead of 14,
  400 pieces of grass 20 instead of 5, the heights of a tile 10 instead of 2.6 (each height is a call).
- People whom the computer leads through a house (`house_walker.fdg`: doors, stairs and lifts of generated houses; `house_rider.fdg`: a lift that somebody
  made) ask the same questions in the same order in 6000 random lives, 420,000 steps in all. The same to the bit are also news about changed houses,
  linked rooms, cells of a map that a change touches (`house_links.fdg`), ground to stand on (`house_ground.fdg`), pieces of a house and what stays up
  (`house_damage.fdg`), cabins of lifts and the corners of models (`lift_frame.fdg`), all in `tests/fledge/house_people.cpp`. A step of a walker takes
  1.7 instead of 1.8. Slower: a step of a rider 0.31 instead of 0.27, news to eight owners 0.14 instead of 0.10, a house to break 7.4 instead of 7.0.
- Doors, gates, roofs and lifts that move in the world (`house_doors.fdg`: what a step does with their boxes and how it puts them back, going on after a
  match was loaded, ground that they take away, whether those who ride go along with the cabin; `house_orders.fdg`: the order of what a house does in one
  tick) give the same as before in 300 houses with 40 ticks each, 100 lifts with 60 and 150 lifts that somebody made with 30, with commands that are wrong,
  bodies in the way, boxes that somebody else changed and owners that refuse among them (`tests/fledge/house_moves.cpp`). Slower: 24,000 ticks of slabs
  60 ms instead of 37, the same with two leaves and the ground around them 594 instead of 411, 24,000 ticks of lifts 54 instead of 34, of made lifts 147
  instead of 141.
- Shores, trees that fall, food in the water of old saves and news about the land (`shore_banks.fdg`, `fallen_tree.fdg`, `wood_split.fdg`,
  `land_news.fdg`) give the same as before on 400 random lands with water, 2400 falling trees with their bodies in a physics scene, 300 plans to split
  cells, 4000 mouths of rivers and 3000 packets of news, bad ones among them (`tests/fledge/land_moves.cpp`). Faster: 400 lands 21 ms instead of 69, as
  the water over a corner is looked up once and not five times; 300 plans 3.7 instead of 17.6. Slower: 4000 searches for the nearest water 5.8 ms
  instead of 3.0, 3000 checks of packets 1.9 instead of 1.2, 2400 falling trees 4.6 instead of 3.8.
- Pieces of a world as they are loaded, bridges in rivers and news about doors (`world_tiles.fdg`, `bridge_water.fdg`, `leaf_news.fdg`) give the same as
  before on 1000 lists of areas, boxes and heights, 3000 pieces of ground with a model on them, 1500 rivers with a bridge and 4000 changes of doors
  (`tests/fledge/world_pieces.cpp`), and a world with a forest and one with models give a graphics card the same. Faster: 3000 pieces of ground 4.0 ms
  instead of 23.3. Slower: 1000 lists 12.2 ms instead of 9.1, 1500 rivers 5.4 instead of 5.1, 4000 changes of doors 0.9 instead of 0.6. Different from
  before on purpose: a model of a world may do without `.batching.json` and `.wind.json` next to it. Until now such a piece of the world was refused, so
  `examples/world/streamed` showed nothing.
- **Papers of a world** (`world_papers.fdg`, `meadow_papers.fdg`): what the JSON of a world says about its files, the walls and ground of a piece, its
  forest, horizon and meadows, with the same complaints about wrong ones. Compared with the C++ before on 600 worlds, 400 pieces, 4000 trees, 2000
  forests, 1500 horizons and 4000 meadows and grasses (`tests/fledge/world_papers.cpp`). Meadows 28 ms instead of 111. Slower: worlds 13.5 instead of
  9.1, pieces 7.3 instead of 4.7, trees 7.0 instead of 4.2, horizons 57 instead of 45. A world is read once, when it is opened.
- **A match of people as a whole** (`engine/fledge/game/actor.fdg` with `actor_host`, `actor_people`, `actor_gear`, `actor_rules`, `actor_play`,
  `actor_shots`, `actor_houses`, `fnv_sum`): how it begins out of rules and a map, keys, shots with and without a program, things, cars without a type,
  blades, rounds, the bomb, houses, units and buildings of a grid, and the checksum, all in Fledge without C++. 216 matches of nine kinds (51763 ticks
  with random keys) give the checksum and the events of the C++ before after every tick, with fixed point. A record of twenty-three short ones of all kinds stays as a test:
  `tests/fledge/modules/actor_match_test.fdg`. The last one standing (`actor_standing.fdg`: circle, places under fire, crates, the flight in,
  places of the teams) was compared by 72 more matches, 16634 ticks. Not in it yet: regions and streaming; their files in `engine/actor` stay until then.

## Cars and races in a match of people

- `game/actor_vehicles.fdg`: seats, the ground under each wheel, walls and other cars, keys of the driver, races; `game/vehicle_files.fdg` and
  `game/race_files.fdg` read cars, surfaces, tracks and rules of races. `game/vehicle_host.fdg` has the steps of cars and races for any host: what a
  host knows of its world comes in as a `Binding`. `game/vehicle_systems.fdg` is the same tied to the grid, to be replaced by it. A parked car
  sleeps only at a speed of exactly nothing: the square of a small one is nothing too in fixed point.
- [Authored damage zones and tracks](../agent-handoffs/fledge-world-match-vehicle-damage.md)
  now load through `game/vehicle_files.fdg`. The library consumer applies hits
  with `game/vehicle_damage.fdg`. Collision admission uses the shared
  [race respawn queries](../agent-handoffs/fledge-world-race-positions.md) in `game/vehicle_race.fdg`.

## Players of the computer that think

- `game/actor_bots.fdg`: settings (`bots`), rooms of the houses out of the solids (`bot_ways.fdg`, `nav_mesh.fdg`), stairs, things worth fetching,
  the next circle, healing, thinking less often far from players (`simulationLod`), and the bytes of what a bot remembers. The thinking is
  `bot_mind.fdg`. The plain bot of `match_people.fdg` plays if the rules have no `bots`. After a building of the grid is put or gone the rooms are made
  again; if that fails, bots in houses stand until it works.
- Still C++: making the rooms again when a piece of a streamed world comes (`ActorStreaming.cpp`), patrols over points of a map (`Combatant.h`).

## Ways of moving in a match of people

- `game/actor_modes.fdg`: the rules `locomotion`, what a body keeps between ticks, ledges and water of the map, the checksum and the bytes.
  `locomotion.fdg` decides the speed, `body_walk.fdg` moves the body. As before, the match offers ledges, water, dashes, walls at the side, ropes and
  gliding, not yet ladders, walls to climb and obstacles.

## Saves of a match of people

- `game/actor_save.fdg`: the bytes of a match (layout 10 of the module, with the origin of a shot from format 13 on) and back. A save is read as a whole and
  checked before anything changes. `sound_world` is the check of a match that came back entity by entity. A direction of a shot of more than two is refused;
  the C++ took such ones when the square of the length overflowed.

## Regions in a match of people

- `game/actor_regions.fdg` (`rules.regionOwnership`): the book of who owns what after each tick (`region_book.fdg`, `region_owners.fdg`), reports of what moved,
  orders to send a person or a car far away (`send`, `send_id`), regions that rest (`region_rest.fdg`), and the bytes of each part in the layout the C++ had.
  A host calls `actor.ready` before the keys of a tick: only orders from before it are carried out in this tick.
- Always the whole match is looked at: the map switches `regionDirtyOnlySolo`, `regionDirtyOnlyLoot`, `regionDirtyOnlyVehicles` and `strictRegionJournalAudit`
  chose between ways to the same result or checked one of them, and need the journals of changes of the C++ World. They come with the tuning of speed.
- Other than before: a car that was ordered away does not go to sleep before it leaves (the C++ stopped the match with an exception); a save with a sleeping
  thing of an unknown kind is refused when it is read, not when the thing wakes.

## A match in a world that comes in pieces

- `cell_loads.fdg`: which pieces are here (what is asked for by name first, then rings around watchers, as long as there is room) and how they are made ready
  on other threads and published in the thread of the game. For worlds, forests and horizons alike. Without threads one piece is made in each update.
- `game/wall_loads.fdg`: walls and ground of pieces (`"world": {"async": true}` of a map): SHA-256 of each file, room, edges that have to fit, which pieces a
  box touches. `first_wrong` looks through all files of a world, `identity` names the world of a save.
- `game/actor_land.fdg`: what has to be there before a tick, and what is asked for ahead. A host gives the files with `reads`, then calls `actor.ready`
  until it says yes; the match stands still that long. The rooms of bots are made again when pieces came or went.
- Other than before: a match whose driver begins behind the border of a region starts and waits for its first tick (the C++ stopped with an exception);
  up to `maxJobs` pieces are made at once, each on a thread of its own (the C++ had one thread).

## What else a match of people gives to those around it

- `actor_project.fdg` reads the files of a game: `game.json`, the rules with all that they include and extend, one map. `actor.begin` takes the two texts.
- `actor.lasting_shot` writes and reads a shot for the file of a region, where every field is checked on its own (`ActorDurableProjectile.h`); in it the
  origin of the shot stands at the end, in a save of the match before the speed.
- `actor.least_version` is `minimumSaveVersion`, `actor.owns` is `ownsCommand`. `actor_regions.hand_over` gives a car with a type and all in it to another
  region at once (`transferVehicleRegion`).
- `touchSavePools` and `portableDerivedResourceTypes` have no counterpart: they counted the types of components in a world of the C++, and a match in Fledge
  has fields with names instead.

## A match that lasts

A match with regions can keep every tick on the disk and go on after a crash. From below:

- `kept_file.fdg`: a file that one program holds, with writes that are on the disk when they return. `world_wal.fdg`: the journal, numbered frames with a
  checksum. `world_files.fdg`: generations of checkpoint and journal, which one counts, which may go.
- `region_ledger.fdg`: who owns what, as bytes and as the changes of a step. `world_restart.fdg`: seats, random numbers and commands that wait.
  `world_state.fdg`: ledger, parts of each thing by its id, parts of the world; a checkpoint and a step as bytes.
- `world_session.fdg`: a world in a folder: `create`, `open`, `commit`, `checkpoint`, the same three without waiting for the disk (`begin_...`, `poll`),
  `backups`, `clean`, `fork`.
- `game/actor_durable.fdg`: people, cars, things, shots and the match as such parts. `game/actor_keeper.fdg`: `keeper`, `create` or `open`, then `step` in
  place of `match_run.step`, `checkpoint` now and then. `game/actor_run.fdg` joins a match of people to `match_run`.
- Folders are the same bytes as those of the C++, and each side opens those of the other one.
- Other than before: a match where somebody sits in a car with a type, so also every race, lasts (the C++ asked for a part `aiverse.vehicles.occupant` that a
  match never had, and stopped); a checkpoint that is too large leaves the session usable; the last look whether a state fits the map is done once
  after reading, not for each step; `step` during a checkpoint waits. After a return things have new handles, others than in the C++; the checksum of a match
  with typed cars contains them, the folder does not.
- One thing may change its region only once in a tick; a second change ends in NeedsRecovery, as before.
- `PersistentEcsPolicy.h` has no counterpart yet: for each part of `game/persistent_ecs.fdg`, whether it is only in checkpoints, in the journal, or in none.

[Region session switch](../agent-handoffs/fledge-actors-ledger-switch.md) checks the disk format of the ledger,
including two changes to one entity in a single transaction and a fork from an older generation.

## Ready, waits for its callers

- `engine/actor/ActorMotor.cpp`: `game/actor_modes.fdg`
- `engine/world/LocomotionMap.cpp`: `game/actor_modes.fdg`
- `engine/mechanics/LocomotionMap.h`: `game/actor_modes.fdg`
- `engine/actor/ActorBots.cpp`: `game/actor_bots.fdg`
- `engine/bots/NavMesh.h`: `game/actor_bots.fdg`
- `engine/bots/Persistence.h`: `game/actor_bots.fdg`
- `engine/actor/ActorBuildings.cpp`: `game/actor_houses.fdg`
- `engine/actor/ActorGridBodies.cpp`: `game/actor.fdg`
- `engine/actor/ActorProjectiles.cpp`: `game/actor_shots.fdg`
- `engine/actor/ActorLastStanding.cpp`: `game/actor_standing.fdg`
- `engine/actor/ActorMap.h`: `game/actor.fdg`
- `engine/mechanics/RaceSessionData.h`: `game/vehicle_files.fdg`
- `engine/actor/ActorRegionOwnership.cpp`: `game/actor_regions.fdg`
- `engine/actor/ActorRegionAdmission.cpp`: `game/actor_regions.fdg`
- `engine/actor/ActorRegionResidency.cpp`: `game/actor_regions.fdg`
- `engine/actor/ActorStreaming.cpp`: `game/actor_land.fdg`
- `engine/world/ChunkStreamer.cpp`: `cell_loads.fdg`
- `engine/world/AsyncChunkStream.cpp`: `cell_loads.fdg`
- `engine/world/CollisionStream.cpp`: `game/wall_loads.fdg`
- `engine/world/WorldAssets.cpp`: `game/wall_loads.fdg`
- `engine/mechanics/world/ChunkStreamer.h`: `cell_loads.fdg`
- `engine/mechanics/world/AsyncChunkStream.h`: `cell_loads.fdg`
- `engine/mechanics/world/CollisionStream.h`: `game/wall_loads.fdg`
- `engine/actor/ActorModule.cpp`: `game/actor.fdg`
- `engine/actor/ActorModule.h`: `game/actor.fdg`
- `engine/actor/ActorComponents.h`: `game/actor_host.fdg`
- `engine/actor/ActorSystems.cpp`: `game/actor.fdg`
- `engine/actor/ActorSystems.h`: `game/actor.fdg`
- `engine/actor/ActorPeople.cpp`: `game/actor_play.fdg`
- `engine/actor/ActorVehicles.cpp`: `game/actor_vehicles.fdg`
- `engine/actor/ActorConfig.cpp`: `game/actor_rules.fdg`
- `engine/actor/ActorDurableProjectile.h`: `game/actor.fdg`
- `engine/actor/Project.h`: `actor_project.fdg`
- `engine/mechanics/world/RegionEntityLedger.h`: `region_book.fdg`, `region_ledger.fdg`, `region_mutations.fdg`
- `engine/mechanics/world/SpatialWorld.h`: `game/spatial_world.fdg`, `world_solids.fdg`, `cell_loads.fdg` (one generation sequence shared across host worlds)
- `engine/mechanics/world/RegionOwners.h`: `region_owners.fdg`, `region_mutations.fdg`, `game/actor_regions.fdg`
- `engine/mechanics/world/RegionLifecycleRuntime.h`: `game/region_activation.fdg`, `game/region_lifecycle.fdg`, `game/region_resources.fdg`
- `engine/mechanics/world/RegionColdStore.h`: `region_cold.fdg`, `region_dormancy.fdg`, `game/region_cold_archive.fdg`
- `engine/mechanics/world/RegionDirtyQueue.h`: `game/region_pending.fdg`, `game/actor_region_archive.fdg`
- `engine/mechanics/world/RegionMoveRequests.h`: `game/region_pending.fdg`, `game/actor_region_archive.fdg`
- `engine/mechanics/world/VehicleRegionTransfer.h`: `game/actor_regions.fdg`
- `engine/world/RegionWalFrame.h`: `world_wal.fdg`
- `engine/world/RegionWalReader.h`: `world_wal.fdg`
- `engine/world/RegionWalWriter.h`: `world_wal.fdg`
- `engine/world/RegionWalTransaction.h`: `world_wal.fdg`
- `engine/world/RegionWalCheckpointIdentity.h`: `world_wal.fdg`
- `engine/world/RegionWorldSessionLock.h`: `kept_file.fdg`
- `engine/world/RegionCheckpointManifest.h`: `world_files.fdg`
- `engine/world/RegionCheckpointPublish.h`: `world_files.fdg`
- `engine/world/RegionCheckpointLoad.h`: `world_files.fdg`
- `engine/world/RegionCheckpointArchive.h`: `world_files.fdg`
- `engine/world/RegionCheckpointRetention.h`: `world_files.fdg`
- `engine/world/UnifiedCheckpointRetention.h`: `world_files.fdg`
- `engine/world/UnifiedWalSession.h`: `world_session.fdg`
- `engine/world/UnifiedBackupRead.h`: `world_session.fdg`
- `engine/world/UnifiedBackupCatalog.h`: `world_session.fdg`
- `engine/world/AsyncPersistenceIo.h`: `world_session.fdg`
- `engine/world/UnifiedCheckpointPublisher.h`: `world_session.fdg`
- `engine/world/UnifiedCheckpointLoader.h`: `world_session.fdg`
- `engine/world/UnifiedCheckpointFormat.h`: `world_state.fdg`
- `engine/world/UnifiedCheckpointSections.h`: `world_state.fdg`
- `engine/world/UnifiedComponentSection.h`: `world_state.fdg`
- `engine/world/UnifiedEntitySection.h`: `world_state.fdg`
- `engine/world/UnifiedResourceSection.h`: `world_state.fdg`
- `engine/world/UnifiedWorldTransaction.h`: `world_state.fdg`
- `engine/world/UnifiedWorldReplay.h`: `world_state.fdg`
- `engine/world/DurableComponentCodecs.h`: `world_state.fdg`
- `engine/world/DurableComponentTransaction.h`: `world_state.fdg`
- `engine/world/DurableResourceTransaction.h`: `world_state.fdg`
- `engine/world/NativeRestartState.h`: `world_restart.fdg`
- `engine/world/PersistentDeferredReference.h`: `world_restart.fdg`
- `engine/world/DurableRaceState.h`: `game/actor_durable.fdg`
- `engine/world/DurableVehicleComponents.h`: `game/actor_durable.fdg`
- `engine/world/ActorDurableComponents.h`: `game/actor_durable.fdg`
- `engine/world/NativeWorldFinality.h`: `game/actor_keeper.fdg`
- `engine/world/ActorPersistentSession.h`: `game/actor_keeper.fdg`
- `engine/mechanics/world/PersistentEntityReferences.h`: `game/actor_regions.fdg`
- `engine/mechanics/world/RegionEcsBridge.h`: `game/actor_regions.fdg`
