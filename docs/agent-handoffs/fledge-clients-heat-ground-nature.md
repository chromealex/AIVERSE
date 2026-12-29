# fledge-clients, stage 59: heat, soft ground and nature in a match

Owner: tools and demos. Branch `claude/project-thread-y0t1j4`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

All of it is in `engine/fledge` and has no bridge to C++. The old files stay until the host of a match is Fledge (`docs/fledge/clients.md`, "Ready").

- One set of entities: a match (`game.Game.world`) and the modules that stand on `ecs_world.fdg` (heat, ground, nature, later liquids) use the same entities.
  `pools.Living` is gone; `pools.in_world` and `of_world` go between the two kinds of handles. A destroyed entity leaves all pools through `game._leave`:
  a pool that is not a field of `Game` joins with `push(world.leave, ...)`.
- `heat_world.fdg`: volumes of matter and sources of heat (`HeatEcs`, reading of "heat", saves). `ground_world.fdg`: snow, mud, sand, soft bodies, walkers and
  their tracks (`GroundEcs`, `SoftBody`, reading of "ground", saves).
- `game/matter_setup.fdg`: both in a match, walls of matter that close cells for walkers, loads of types of units.
- `game/nature_setup.fdg`: "physis" of a map: installation, step after all others, harm by tornadoes, water of the map, fields with names ("trackedFields").
- `persistent_ecs.part` keeps a part of these modules in saves and checksums.

Results (Linux container, x64), fixed point, old against new, seed 7:

- Heat and ground alone: 400 random maps (101 of them refused, with the same words), 60 steps, bytes of saves compared, a save read back at step 29: 0 differ.
- Whole matches: 240 random maps with units, heat, ground, nature: the checksum is the same after each of 120 steps, wrong maps are refused with the same words.
- Whole matches of games: `skirmish` (valley, fx_showcase, tornado_valley, firestorm_valley) and `wildfire`: the checksum is the same after each of 120 steps.
  The random maps ran with the standard rules called directly, before `rule_scripts.fdg` landed; five of them and three of the games ran again with it.
- Module tests pass (173 in one run of `match_setup.fdg`), one of them with the checksum of the C++.

Known: the edits of nature fields of the editor (`PhysisFieldCommands.h`, `PhysisRuntimeFields.h` after the start) are not moved. The climate over matter is looked up
with metres taken for cells, as in C++.

NOT RUN: float mode, speed, macOS, Windows.

Next: liquids (`LiquaEcs.h`, `LiquaInstall.h`, `LiquaZone.h`, `LiquaFloodScene.h`, `LiquaLatticeEcs.h`, `setupLiquids`), `TransmuteBody` in a match, then steps over the maps of all games.
