# shared-match: grid systems and actor / voxel systems in one match

Owner: gameplay. Branch: `feature/aiv530_combined_host_systems`, based on `main` 20c17dff. Code commit: 6aeb583cf9. The number 530 was chosen by
the agent; the owner gave no task number.

## Behaviour

`GameCore::setup` used to return early when the data asked for actor or voxel systems, so units, economy, orders and
triggers never ran beside characters. Now a map with `size` whose rules have `types` also sets up the grid systems.
Without either, only the actor / voxel systems run, as before. Format and limits: `docs/game-format.md`,
"Characters or voxels on a grid map".

## API

- `GameCore::hasGrid()`: ask this, not `systems()`, before reading `rules()` or `state()`. `gridContent(rules, map)`.
- A host opts in with static `ownsCommand(const Command&)`. Optional: `touchSavePools(World&)` (component pools its save
  covers beyond the grid's list), `declareResult(SystemAccess&)`. A host without `ownsCommand` refuses grid content.
- `SharedMatch` (world resource) and `kHostEventBase` / `hostEventType` in `engine/sim/HostSystems.h`.

## Decisions

- Order: host systems, then the grid systems, then `outcome`. All follow the gameplay clock.
- Command id 1 is both a character input and `kCmdMove`. The payload separates them: an input has its fixed argument
  count and no units or target.
- Result: the grid's verdict first, else the host's. The first one is frozen in `MatchOutcome`.
- Save: the grid stream, then the host stream. Save version: the larger of the two needs. Checksum: both.
- One owner of `VehicleDrive` and of map `race`: rules `driving` (grid) or `actor.vehicleTypes`. Both together fail setup.
- Actor `result()` now reads its state const; the access audit found it as an undeclared write of `outcome`.

## Tests (Linux x64, gcc 13, Release, deterministic mode)

- `shared_match` (new) and `voxel_game` (new case `sharedMatch`): both kinds of commands in one tick, access audit, twins
  with reversed arrival, save / load / damaged save, rollback, replay, results from either side, events, computer
  players, cars of either side, each side alone.
- A/B against an unmodified build of the base commit: 36 template projects and 2 checksum fixtures, seeds 1 and 2, up to
  240 s. All 76 results and checksums are equal, and so are all saves taken at 60 s (matches that ended before have none).
- `aiverse_tests`: 280958 checks, 0 failed. 32 related CTests (actor, region, cross-host, persistence, voxel, LIQUA) pass.
- The game client, server and editor core compile.
- Recorded run: `docs/evidence/shared-match-linux.json`.

NOT RUN: Mac quick gate, the full CTest suite, Studio build, GPU and window runs, float mode, WebAssembly, performance,
`tests/checksums/check.sh` against the recorded baseline (the A/B above was used).

## Stage 2: characters, units and buildings hurt and block each other

Code commits: ecf78f16, 48a98e76. Rules for authors: `docs/game-format.md`, "Characters, units and buildings".

How it works (`engine/game/SharedMatch.cpp`, `engine/actor/ActorGridBodies.cpp`):

- A character has one unit with the component `CharacterUnit`. Targeting, splash, effects, sight, bounty and triggers of
  the grid need no special case for it. Character health is the authority; the unit's hp is the same value in the type's
  scale, plus the fraction that whole health points cannot hold.
- `GridBody` is a component of units and buildings: what a character can hit or bump into. Characters queue `GridHits`;
  the grid applies them through `dealDamage`. `ActorHost::hurtCharacter` ends in `ActorHost::damage`.
- System order: `shared.bodies`, `actor.gridColliders`, the actor systems, `shared.characters`, the grid systems,
  `shared.damage` right before `death`. All of them exist only when the host has characters (`gridCharacters` hook).
- Buildings are boxes in the actor collision world with ids from `kGridColliderBase`, rebuilt from `GridBody` each tick,
  so a load or a rollback gives the same boxes. Author collider ids in that range are refused in a shared match.
- `loadRules` adds a type `character` when rules have `actor` and `types` but do not describe one.
- A character's death is now one grid event (`kEvDied` of its unit). The stage 1 test expected none and was changed.

Overlap with `claude/ecs-parallel-tick` (fe22520b), not merged here: both change `Avoidance.cpp`, `Combat.cpp`,
`GameCore.cpp` and `Units.cpp`. This branch adds an agent loop before `struct YieldReq` in `moveAgents`, a soft-cell
loop in `sysOrders` and two lines in `sysWeapons`; `sysTargeting` and vision are untouched. After a merge run
`shared_match` with several workers.

Tests of stage 2 (Linux x64, gcc 13, Release, deterministic mode):

- `shared_match`: hitscan, flying and programmed bullets, melee, grenade, damage table, friendly fire, a building as
  cover, unit fire, death and respawn, a wall of the character map as cover, fractions and healing, blocking both ways,
  a building placed over a character, save / load / rollback of a mixed fight with and without copy-on-write snapshots,
  access audit, authored and refused character types.
- `aiverse_tests`: 280958 checks, 0 failed.
- A/B against the unmodified base build: 76 of 76 matches (38 projects, seeds 1 and 2) have equal results, checksums and
  saves.
- 27 related CTests (actor, region, cross-host, persistence, voxel, layers, genre checks): 0 failed. Recorded run:
  `docs/evidence/shared-match-combat-linux.json`. The first run found that actor systems did not declare their read of
  `GridBody` (`actor_region_residency_test`); fixed in 48a98e76.
- The game client, server and editor core compile.

NOT RUN: Mac quick gate, the full CTest suite, Studio build, GPU and window runs, float mode, WebAssembly, performance
(cost of a shared match with many units was not measured).

## Limits and next step

1. No client draws both sides: the grid client does not show characters without a model for their type, the character
   client does not show units. The authority session of the character client accepts character input only.
2. Voxel players and units do not meet yet: the voxel host has no `gridCharacters` hook.
3. Bots of the character side do not target units. Cars of characters stop at buildings but pass through units.
   Hits on units are not lag-compensated. Grid terrain does not block characters.
4. Studio opens such a map as a world-space document, so its grid part has no visual editor.
5. Actor and voxel systems together, and planets with either, are refused or not selected.

Next: item 1.
