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

## Stage 3: both clients draw both sides

Code commit: d44e05db. For authors: `docs/game-format.md`, "Characters or voxels on a grid map". Example:
`demos/shared-match`; `AiverseGame --module actor|game` picks the client.

How it works:

- `game::gridObjects()` (`engine/game/SharedMatch.h`) copies the units, buildings and shots one player may see.
- The authority session sends them as records of a new kind in delta snapshots (`Snapshot::grid`), the nearest 512 at
  most, and fewer when a whole snapshot would pass 128 KiB: `LatestChannel` drops longer messages without an error. The
  content id of a shared match has a new salt, so a build without this record is refused. The bytes of other projects
  did not change.
- `net::authority::Client` turns received buildings into colliders with the server's ids and moves the predicted
  character out of units with the server's function (`actor::separateFromBody`).
- `GridSceneView` puts a `GameView` into the character client. A local match draws from the simulation, a remote one from
  two snapshots. `CharacterScene` holds what both clients draw of the character side.
- A local match in the top-down client runs at `actor.tickRate` (`GameCore::matchTickRate`).
- `kKeepFlags` in `Components.h` clears high unit flags, so `kUnitHidden` does not survive the next cleared low flag. It
  was not changed (saves and checksums of other games); the drawing asks for the type's `view` instead.

Tests of stage 3 (Linux x64, gcc 13, Release, deterministic mode):

- `shared_match`, new cases: what a player's screen is given (own, allied, in sight, out of sight, nearest first), and a
  client on a server: 60 predicted steps round a unit and into a wall equal the server exactly, the way is free after the
  building is gone, 900 units around fit the transport, damaged records are refused.
- 27 related CTests: 0 failed. Recorded run: `docs/evidence/shared-match-drawing-final-linux.json`.
- `aiverse_tests`: 280958 checks, 0 failed.
- A/B against the unmodified base build: 76 of 76 matches (38 projects, seeds 1 and 2) have equal results, checksums and
  saves.
- Frames of the real clients under software OpenGL, looked at by the agent: `docs/evidence/shared-match-drawing/` (view
  from the character, view from above, second player over UDP on one machine). Projects without a shared match opened and
  drew as expected (`fps_arena`, `racing`, `skirmish`); there was no pixel comparison with the base build.

NOT RUN: Mac quick gate, the full CTest suite, Studio build, a real GPU and Metal, Vulkan, float mode, WebAssembly, web
demo, performance (frame time and traffic of a match with many units were not measured), a loss test of these snapshots.

## Stage 4: orders to units over the network, and a check on a Mac

Code commit: 2e670f50. For users: `docs/fps.md`, "Commanders".

How it works:

- `Server` with rules `actor.commanders` keeps a `CommandFeed`: every command it injects goes through `step()` and is
  sent to the commanders with its tick. `Commander` loads the saved state, steps the same simulation and compares a
  checksum once a second. A differing client gets the state again.
- Why not snapshots as for characters: the client from above needs economy, production, orders and the whole map. Its
  interface reads a `Simulation`. The price is that the client holds the whole match, so a project must allow it.
- `GameClient::remote_` (`apps/client/RemoteMatch.h`) is what `city_` was: a match a server runs. The city link and the
  commander implement it. The city code moved without changes of behaviour; `city_server` tests are in `aiverse_tests`.
  The city was not started in a window.
- An order has a sequence number with the top bit set, so it always follows the character input of its seat and tick.

Tests of stage 4 (Linux x64, gcc 13, Release, deterministic mode):

- `shared_match`, new case: refused without the rule and with other content; joining a running match; equal checksums
  while one seat walks and the other orders; an order for another player's unit, a character input and a system command
  do nothing; a fight started by an order; a damaged client state is replaced once; a leaving character; silence frees
  the seat.
- 27 related CTests: 0 failed (`docs/evidence/shared-match-commanders-linux.json`). `aiverse_tests`: 280958 checks, 0
  failed. A/B against the unmodified base build: 76 of 76 matches equal.
- Two real clients over UDP on one Linux machine, software OpenGL: "All army" and a right click by synthetic mouse; the
  squad walked over and fought, both windows show it (`docs/evidence/shared-match-commanders/`). A commander also
  joined `aiverse_actor_server`.

Mac check of stage 3 (commit de73e278; Mac Studio M3 Ultra, macOS 27.3.1, Metal, arm64 Release): `shared_match` passes;
the view from the character and the second player's view match the Linux frames (0.02 and 0.03 % of pixels differ
visibly); no shader failures, crashes or Metal validation errors.

Mac check of stage 4 (commit 2e670f50, same machine): `shared_match` passes; a commander joined a listening character
client over UDP on that Mac and drew its base; no validation errors. No order was given by mouse there.

Ground under the fog is lighter on Metal than in the Linux frames. Not caused by this branch: `skirmish` looks the same
in builds of the branch and of 20c17dff. With `AIVERSE_HDR=0` the view from above matches Linux (0.16 % of pixels differ
visibly instead of 60 %); the software OpenGL run picks a low quality tier without HDR. Not changed here, because it
would change every project with fog and HDR.

NOT RUN: Mac quick gate, the full CTest suite, Studio build, Vulkan, float mode, WebAssembly, packet loss with a
commander, two different machines or systems in one match, traffic and frame time with many units, a web demo.

## After the pull request opened (PR 700)

The first CI run on 7d1b97b8 was red. Caused by this branch and fixed:

- clang, MSVC, Emscripten and the NDK refused `std::vector<HostCharacter>` of an incomplete type in
  `SystemRegistration.h`; gcc had accepted it. The struct is now defined there. A full clang 18 build with warnings as
  errors passes, and so do the 27 related CTests in it (`docs/evidence/shared-match-clang-linux.json`).
- `compute_twin_catalog` was the one failure of 1086 CTests on Linux arm64 gcc: three new files with a GPU exemption were
  missing from `ComputeTwinCatalog.h`. It passes now.
- The site feed was stale after the roadmap change.

Not caused by this branch: the module check compiled a stub without `-Wno-misleading-indentation` (fails on main too; the
line of 34b23fe6 on 5.2.0 is ported), and the package catalog answered 503 to two jobs. Android, web and MSVC builds with the
fix: NOT RUN locally, left to CI.

## Moved to 6.0.0 (2026-12-26)

Alex decided to bring the shared match into 6.0.0, not into main after 5.2.0. The branch took 5.2.0 (`1b5a0b862`), was renamed by
`tools/rename/nemi_rename.py`, then took 6.0.0 at `06e70c0bee`, as `docs/nemi-migration.md` says. PR 700 now targets 6.0.0.

- Four conflicts with 5.2.0, all between neighbouring additions: `apps/actor/client.cpp` (new asset folders),
  `apps/client/main.cpp` (`--module` and the content root of an exported game), `game-format.md`, `Simulation.h`.
- Parallel tick (#699): the parts of the shared match inside orders, avoidance and weapons run before or after the
  threaded sections and read through const access. New case `crowdOnWorkers` in `shared_match`: 240 units and two characters,
  equal checksums on every tick with 0, 1, 3 and 7 workers, after a restore, and with the pool attached and removed.
- Linux x64 clang Release with warnings as errors, commit f3862880: 29 related CTests, 0 failed
  (`docs/evidence/shared-match-nemi6-linux.json`). `nemi_tests`: 280964 checks, 0 failed.
- 38 template projects with two seeds against 6.0.0 without this branch: 76 of 76 matches have equal results, checksums and saves.
- Two clients over UDP on one machine: the commander's squad, ordered by mouse, walked out and fought; both windows looked at.

NOT RUN: Mac (Metal) on this tree, the Mac quick gate, Studio, float mode, the city client in a window, two machines in one match,
performance with many units. Earlier sections use the names from before the rename.

## Limits and next step

1. Voxel players and units do not meet, and the voxel client does not draw the grid: no `gridCharacters` hook there.
2. Each connection controls one side of its seat. A commander's client holds the whole match and does not reconnect.
   Lobby matches run at 20 ticks per second.
3. The view from the character has no fog, decorations or particles of the grid. In the view from above a character
   without a model is a box without a health bar and a minimap mark.
4. A building that the player's team has not seen yet stops the character on the server but not in the prediction, so
   the step is corrected.
5. Bots of the character side do not target units. Cars of characters stop at buildings but pass through units. Hits on
   units are not lag-compensated. Grid terrain does not block characters.
6. Studio opens such a map as a world-space document, so its grid part has no visual editor.
7. Actor and voxel systems together, and planets with either, are refused or not selected.

Next: item 6.
