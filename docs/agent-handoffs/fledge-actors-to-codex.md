# Characters, actors, buildings, land and forest: handoff to Codex, 29 December 2026

Area: `engine/character` with vivid, `engine/actor`, files of regions in `engine/world` and `engine/mechanics/world`, `engine/buildings`, land and forest of `engine/world`.
All of it is in the shared branch `claude/project-thread-85kgdi`; `claude/project-thread-otji7q` has nothing more. No part is half written. The port as a whole and the rules
of the owner: `fledge-port-for-codex-2026-12-29.md`. Stages: `fledge-actors-*.md`. What is where, times, slower places, differences: `docs/fledge/actors.md`.

## Done

- People and faces (vivid), their show and edits.
- A match of people as a whole, `game/actor*.fdg`: rules, motor, ways of moving, shots, mines, cars and races, bots, the last one standing, houses, saves, regions, worlds in pieces, reading
  a project (`actor_project.fdg`), matches that last on the disk (`game/actor_keeper.fdg`). `actor.begin` takes the texts of rules and map, `actor_run.join` puts it into `match_run`.
- Buildings: routes, lifts, moving parts, doors, people in houses, news about them (rules only: the owners around them are left, see below).
- Land, wind, drawing of the forest, shores, falling trees, pieces of a world, bridges in rivers, papers of a world, horizon, meadows.

## Left, in this order

1. Region headers in `engine/mechanics/world`: `RegionColdStore.h` (838 lines), `RegionLifecycleRuntime.h`, `RegionDirtyQueue.h`, `RegionMoveRequests.h`, `RegionResidencyConfig.h`,
   `RegionOwnershipDiagnostics.h`. Most of it is in `game/actor_regions.fdg` already as far as a match uses it: compare what is left over (schemas and versions of cold parts, limits, errors),
   write that, then put them on the list. Then `engine/world/PersistentEcsPolicy.h`: for each part in `game/persistent_ecs.fdg` whether it is in checkpoints, in the journal or in none.
2. `engine/buildings`, 12,300 lines. The rules are Fledge (`building_*.fdg`, `leaf_news.fdg`, `bridge_water.fdg`, see `docs/fledge/world.md` and `actors.md`), what is left owns things of a world:
   `BuildingWorldRuntime.h` (2,167), `BuildingCirculationEcsScene.h`, `BuildingCirculationScene.h`, `BuildingCirculationHost.h`, `BuildingDestructionWorldOwner.h`, `BuildingDestructionAdapter.h`,
   `BuildingAperturePresentation.h`, `BuildingApertureOwner.h`, `BuildingDualLeafOwner.h`, `BuildingDualLeafGameSession.h`, `BuildingEcsRuntime.h`, `BuildingModuleRuntime.h`, `BuildingLift*Owner.h`,
   `BuildingLiftGameSession.h`. Write them on the world of entities in Fledge (`ecs_world.fdg`, docs/fledge-in-engine.md). `BuildingRenderer3DScene.h`, `BuildingStreamRenderer.h` and
   `BuildingInstanceRenderer.h` wait for the renderer. `python3 tools/fledge/progress.py --left` has all files.
3. Land and forest: `TerraWeaveTerrainRuntime.h` (876), `TerraWeaveForestScene.h` (904), `TerraWeaveForestAdapter.h`, `TerraWeaveForest*Ecs.h`, `TerraWeaveHorizonScene.h`,
   `TerraWeaveHorizonAdaptiveQuality.h`, `TerraWeaveHorizonPresentationQuality.h`, `TerraWeaveHorizonFrameTimingBridge.h`, `TerraWeaveHorizonBatch.h`, `TerraWeaveTerrainPatchRender.h`,
   `TerraWeaveVirtualAtlasDomains.h`, `TerraWeaveHorizonVsmCoverage.h`. The calculations of most are in `terrain_*.fdg`, `forest*.fdg`, `horizon*.fdg`.
4. The switch of this area: `engine/actor` goes when a program starts a match with `match_run` and `actor_run.join`; nothing in it calls back into C++.
5. Speed, at the end: the times in `docs/fledge/actors.md`.

Not in this area: water and caves, `engine/world/Physis*.h`, STRATA, `CubeSphere`, `WeatherVolumes`, `engine/world/heat`, the match beside a grid outside of `engine/actor`.
`engine/net/shard/ShardJournal.cpp` can stand on `world_wal.fdg` and `kept_file.fdg`.

## Compare with the C++

`tests/fledge/compare/actors/README.md`: random matches of the C++ of commit `f1d8e34c1` written down tick by tick and played again. `SHOW=n` prints all bytes of match n on both sides, so `diff`
names the field that went wrong. Use it for every change to a match that is not meant to change its course; the small records in `tests/fledge/modules` run without the old C++.

Two places of that old C++ are not what the branch has now: left and right of cars were turned round since, `run.sh` patches them.

## Traps

- Names of tests, structs, exported functions and files are global over `engine/fledge`: search first. A parameter named like an .fdg file fails only in `generate.py`. A function that is named like
  one of another module can be taken for that one.
- `fledge fmt` only the files you changed: a pattern over the folder also changes files of others.
- `if` is no value; `== none` does not narrow, use `if let`; a ternary of literals is `f64` unless typed; list literals need one item type; `xs[a..b]` and `copy(xs)` are new lists; storing an int checks its
  range, wrap with `unchecked(...)`; there is no `T?!` result; two `let _` in one block are refused.
- Threads: a function value cannot be handed to `spawn`; put it into a typed local closure. The compiler refuses a closure on a thread that MIGHT change or hold something of the caller, also through a
  shared list deep inside a struct or through another function value of the same type. Cure: `copy(...)` of the lists, or a function type of its own (`fits` in `world_session.fdg` gives a text for that reason).
- `region_ledger.changes` gives each thing once: a step in which one thing changes twice has to write its changes one by one (`ledgers.fdg` shows it).
- Bytes of saves: bools become 0 or 1; `std::map` kept the first of two equal keys; an enum out of range is a broken save.
- `match_run.new_run` begins its random numbers with stream 0, `Simulation` with `0xda3e39cb94b95bdb` as `match_setup` does. Whoever starts a match without `match_setup` sets `g.chance` himself,
  as `actor_keeper_record.fdg` does.
- `WorldScene.cpp` in `main` refuses every piece of a world with a model without `.batching.json` or `.wind.json` beside it, so `examples/world/streamed` shows nothing there. Fixed in the port only.
- Tests of the graphics card in a cloud machine: packages mesa-vulkan-drivers, libegl1, libgles2; `EGL_PLATFORM=surfaceless`.
- `flights.fdg` can take the place of `engine/sim/ProjectileProgram.h` in `engine/game/ProjectilePrograms.cpp`.
