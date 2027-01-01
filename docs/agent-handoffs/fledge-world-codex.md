# Game logic and world in Fledge: where it stands, for whoever goes on

Written 2026-12-29 for Codex, which takes the port over. Shared branch: `claude/project-thread-85kgdi`. Unfinished work: `claude/project-thread-1rl4ex`.
Area: `engine/game`, `engine/strategy`, `engine/bots`, `engine/gameplay`, the ECS world and the simulation (`engine/core/{ECS,Columns,Staged,Archive}.h`,
`engine/sim/Simulation.*`), `RoadGraph` and `SpatialHash` at the end of `MapGrid.h`, the ECS side of `engine/world/nereid`.
Percent: `python3 tools/fledge/progress.py` from the root; before this handoff 31.4 % of the engine moved, 54.3 % written, of this area ("world") 22.7 % moved.

## What the owner decided

- 6.0.0 comes out only when the whole engine is Fledge. No C++ and no Lua stays, but for third-party libraries: RmlUi, miniaudio and Opus stay (the last two
  move in 6.1.0), Box3D is rewritten in Fledge, ImGui goes.
- No bridges to C++ that will not live: Fledge calls Fledge. A link to C++ only where the branch would not build without it, in its simplest form. A part whose
  C++ callers move soon lands unconnected after a check of its own and gets a line under "Ready, waits for its callers" in `docs/fledge/world.md`.
- No copies of algorithms: look in `packages/` and `std/` of chromealex/fledge and in `engine/fledge`, `engine/fledge/game` first; extend by a PR to fledge.
- Nothing is dropped, also what only tests call, with its GPU version.
- What changes the state of a match is bit for bit that of the old C++. Speed is tuned after the move and before 6.0.0, then as fast as C++ or faster. Slow places with numbers
  are in `docs/fledge/world.md`: a step of a match costs about 3.5 ms where C++ took 0.05 to 0.24 ms.
- Each stage has a handoff here, landed together with it.

## Done

A whole match runs without C++: `game/match_setup.fdg` begins it, `game/match_run.fdg` runs steps, commands, checksums, saves and moments, `game/rule_scripts.fdg` has the rules of a game in
Fledge, `game/computer_player_host.fdg` the computer players (the host calls it for each side before each step). Then carry-over between matches, playtests, trials of mechanics,
the seas of planets. What replaces which C++ file: `docs/fledge/world.md`. Handoffs, newest first: `fledge-world-seas.md`, `-leftovers`, `-rule-heroes`, `-rule-scripts`, `-saves`, `-entities`.

The C++ game does not use this match yet; it lends its match to the older half (`engine/game/fledge/MatchSession.cpp`, `MatchCrossing.cpp`). Do not develop those: they go with the switch.

## Half done, on `claude/project-thread-1rl4ex` only: people beside a grid, and alone

One commit on top of this handoff ("WIP: people as systems of a match"). It passes `fledge check`, and nothing else was tried.

- `game/system_registration.fdg` is now a struct of functions, so that a host outside of the grid (people, blocks, a game's own) can join; its stops in `game/outside.fdg` are gone.
- `game/actor_match.fdg` makes `game/actor.fdg` such a host: people for the grid, commands, checksum, saves, regions as parts of a save.
- `game/shared_match.fdg` asks that host if a character is in sight, and how high flying units are drawn (`fly_heights`).

Left to do there:

1. `match_setup.fdg`: take `actor_match` by itself when `actor_match.wanted(map)`; without `actor_match.has_grid(rules, map)` there are no grid systems, no clock and no outcome system
   (`GameCore::setup`), and the host gets the rules and the map as they were given; beside a grid it gets the resolved ones. The order of systems is in `GameCore.cpp`: shared.bodies, host, shared.characters, grid,
   shared.damage before "death". `match_setup.Host.begin` needs a match (`match_run.Run`) instead of `match_start.Start`, for without a grid there is none. The rate of steps is `actor_match.rate(rules)`.
2. Fill `fly_heights` from `view.flyHeight` of the types, 2.4 when missing.
3. `match_run.Moment` keeps neither the state of the host nor the parts of `run.parts` that are not in `crossing.save` (heat, soft ground, PHYSIS, regions). `go_back` and a save that fails to load
   therefore do not put those back: add the bytes of `persistent_ecs.through` and of `system_registration.serialize_state` to a moment. This fault is on the shared branch too.
4. Rows of `region_stable_identity`, `region_dormant` and `region_dormant_anchor` are written in the order of handles; C++ wrote them in the order of its pools, so checksums of old saves with `regionOwnership` may not agree.
5. Compare: `demos/shared-match` (map outpost), `examples/world/streamed`; copies of `examples/actor/arena` and `examples/actor/last-standing` with a `game.json` and `"bot": true` for the players. They run 60 steps a second:
   `compare_match.py` and `rule_lab.fdg` count 20. The old `nemi_headless` prints the last checksum. People alone are compared already: `tests/fledge/modules/actor_match_test.fdg`.
   Worlds in pieces need `actor_land.reads` with a reader of files before the first step.

## Left, in this order

1. The above.
2. Water of flat maps (`engine/world/nereid`): the system that samples it with its index (`NereidWaterSystems.h`, `NereidQueryIndex.h`), saves of obstacles and how they turn the flow, geometry, currents, vortices,
   river grade, mouths, falls, shores (`NereidShorelineSystems.h`), what is shown of swell. The mathematics is in `water.fdg`, `flood.fdg`, `shore.fdg`. `water_world.fdg` of the liquids has components of bodies, probes, contacts and
   floods in pools of `ecs_world.fdg`: build on it, take the double ones out of `game/nereid_water.fdg`, and keep one set of waters in the match.
3. Other stops in `game/outside.fdg` that a match can reach: texts in other languages (`localization_*`, `source_strings_map_stem`), `heat_field_*` and `physis_environment_*` for `heat_map.fdg`,
   `in_place_*` (race bots, mobs), `call_items*`, `road_rows_*`, `packet_*`, `liqua_gpu_step_supported`. Look which are called at all before writing them.
4. Things of a map: `VideoSource`, `VideoPlayback`, `VideoFullscreen`, scans (`SplatScene`), with their saves.
5. Scenes of cameras: `CameraSceneAsset.h`, the camera components, `CameraProjectLoader.h`, `SceneHierarchy*`.
6. GPU versions: `GpuVision.h`, `VisionLos.h` (`fog_sight.fdg` has the square case), `gen/GpuGen.h`; `GenNoise`, `GenSeed.h`, `GenField` (`map_noise.fdg` is there).
7. Small rests: sections of `Hash.h`, `Tiles.cpp`, runs of `GridFieldData`, `RoutesData.cpp`, corners of `MapGrid.cpp`, ranges of `GameState.h`, `GameCore.h`, small functions of `Command.h`, `UnitVitals.h`, the chat command,
   `GameQueries.h`, `ObjectDeformation.h`, `Obfuscate.h`, `bots/Combatant.h`, `Navigation.h`, `RaceBot.h`, `engine/gameplay`.
8. `Native*`: replaced by rules in Fledge (`docs/fledge/rule-scripts.md`); write down how a native module of a game becomes one. The audit of what a system may read and write: compare digests of the pools before and after it.
   `ObjectPatch`, `LogicPatch`, `Relaunch.*`, `LuaTwinParity`, `NativeParity` of `engine/livepatch` hold a C++ simulation and go with it.
9. The switch: the last C++ readers of `World` and `Simulation`; the templates `boss_arena`, `extraction`, `perk_arena`, `scripted` take `tests/fledge/rules/template_rules.fdg` for their Lua; `disabled/*` goes with the switches of the build.
10. Speed.

## How to compare with the old code

- `python3 tools/fledge/compare_match.py` (its head says how to get the old engine, 2f0b06df1c): checksums of a match, each part of the state at one step, all games in a folder, playtests. A difference: take `--parts` at the first step that differs.
- Programs on the match alone: `tests/fledge/rules/*.fdg`, run by `tools/fledge/run.py`. `lab_rules.fdg` stands for the Lua of `tests/checksums/games/lua_lab`. `sea_maps.py` makes maps with seas and boats.
- Single functions: compile the old C++ in one program, print digests on random input, do the same in Fledge. Draw random numbers in separate statements, for g++ and clang evaluate arguments in different orders.
- The games are the templates that the build fetches (`NEMI_FETCH_TEMPLATES`). All with a grid agreed over 20 s, but the four with rules in Lua named above, which the run leaves out.
- The translator that wrote the first version of the game layer: `tools/fledge/game_translator/README.md`.

Not looked into or NOT RUN: float mode, Metal, WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`; the four Lua templates with `template_rules.fdg` in the last run; two tests of `nemi_tests` that were still to look at:
`fid_group_teleport_chronosphere_and_recall` and `planet_matches_deterministic_and_replay` with 5400 and 3401 steps; the crash of `timetravel_restore_check` in `hashRaid`, never made to happen again; bytes of replays and timelines; own commands of a game,
summoning circles and town traffic against C++.

## Landing

Commit in a second worktree, merge the shared branch, then `FLEDGE=<compiler> bash tools/fledge/land.sh`: it merges, makes the generated files, checks the syntax, restores the generated files and pushes. Ten to fifteen minutes. Generated files are not pushed;
make them with `tools/fledge/generate.py` after a merge. The compiler is chromealex/fledge at the commit in `engine/fledge/generated/VERSION`. After a new lock: `fledge fetch --locked` in `engine/fledge`.
Own files of this area: `engine/fledge/exports/world.fdg`, `platform/cmake/fledge/world.cmake`, `docs/fledge/world.md`, `docs/fledge/rule-scripts.md`, `docs/features/fledge-world.json`.

## Traps

The language:

- `&&` and `+` stand at the end of a line, not at its beginning. Comparisons do not chain. An `if` is no value; a ternary of literals is f64. Float literals need a digit before the point.
- `m[k] += v` stops when the key is missing. `for i in 0..n` takes `n` once. Maps are walked by `for k in keys(m)`, in no fixed order: `pairs.in_order_of_keys`.
- A slice is a copy. `sort` changes the list. Lists have no `==`. A value struct in a pool is changed by `g.pool.data[row].field = ...`.
- A local must not have the name of an imported file. `T?` has no fields: `pairs.the(x)` or `if let`. A function in a field is taken into a `let` first. `u8` is only for stored data.
- `&` binds weaker than `-`. Paths of `use` begin in the folder of the main file.
- A library may not pass a list that is a global `let` to a function (FDG0019). `fledge check` does not find it, `land.sh` does.
- One type has one `impl` of an interface in a whole program: two files that both had it for `num.Num` broke each program that used both, and no check of a single file showed it.

The match:

- Entities are `g.world.entities`. A destroyed entity leaves all pools through `game._leave`; a pool that is no field of `Game` joins with `push(g.world.leave, index => ...)`.
- Destroy at the end of a system (`game.flush`), not inside loops, where C++ did so. Parts of a save are sorted by their name.
- `fx(4,5)` of Lua cuts: `num.of(4)/num.of(5)`.
- `_begin` calls the setup in the order of `GameCore::setup`; the order decides handles of entities, and so checksums.
- Faults to look for in translated functions: list in `tools/fledge/game_translator/README.md`. Equal checksums of 31 games did not find some that `nemi_tests` found.
- Raise `generated/VERSION` alone and tell others: all generated files change.
