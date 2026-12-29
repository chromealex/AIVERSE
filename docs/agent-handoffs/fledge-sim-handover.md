# Fledge, simulation and physics: handover of the whole area, 2026-12-29

For whoever goes on with this area. The work so far was made by one agent thread; its branch is `claude/project-thread-gwrynk`, landed stages are in
`claude/project-thread-85kgdi`. Read first `docs/fledge-in-engine.md`, then `docs/fledge/sim.md`.

## Rules of the owner
- The whole engine moves to Fledge, no C++ and no Lua is left at the end. 6.0.0 is released only after that; do not set the tag.
- Nothing is dropped: code that only tests call moves too, with its GPU version. Only copies of what Fledge has in `packages/` and `std` are deleted; look
  there, in `engine/fledge` and in `engine/fledge/game` before each part. What a package lacks goes into it by a pull request to chromealex/fledge, which we merge.
- First move everything, tune speed after that and before 6.0.0: then nothing may be slower than the old C++. Slow places with times are in `docs/fledge/sim.md`.
- No bridges that will not stay. Fledge calls Fledge. A module whose C++ callers move soon lands unconnected after a comparison with the old code; the C++
  stays until they move, and the pair is listed in `docs/fledge/sim.md` under `## Ready, waits for its callers`: ``- `engine/x/Name.h`: `name.fdg` ``.
- Each stage has a handoff in `docs/agent-handoffs/`, pushed together with it.
- Box3D is rewritten in Fledge (`fledge-box3d-package.md`), RmlUi stays, miniaudio and Opus wait for 6.1.0. No new links to the Box3D of C.

## Done
By `tools/fledge/progress.py` on this commit: whole engine 31.4 % moved and 54.4 % written; area sim 37.2 % moved. Handoffs `fledge-sim-*.md` tell of each stage:
rules of nearly all mechanics; LIQUA (solvers, GPU steps, drawing); PHYSIS on the world of entities and what a client sees of it; FRACTURE, SHATTER; snow prints;
fights, bags, motion; TRANSMUTE, statuses, broken buildings, diplomacy; states and saves of combat, matches, locomotion, trains, stories.

## Half done
Branch `claude/project-thread-gwrynk`, folder `tests/fledge/lab/keeps/` (not on the shared branch):
- `last_states.fdg`: states, saves, sums, steps and the reader of rules of `engine/mechanics/laststanding/*.h` (kinds of records 120 to 126). Missing:
  `lastStandingDataHash`, a sum of compact JSON text (`json_tree.fdg` has `write`; compare it with `Json::dump(-1)`).
- `sense_states.fdg`: `Senses.h`, `SensesData.h`, `SensesPersistence.h` (kinds 48 to 52).
- `rule_rows.fdg`, `state_saves.fdg`: changed copies of the engine's with helpers for readers (`reading`, `taken_or`, `taken_part`, `taken_number`,
  `taken_milli`) and sums (`words`, `said`, `sum_of_fields`).
All four pass `fledge check` and `fledge fmt`. They were **not** compared with the old code and have no `test` blocks. To finish: write `program.cpp` and
`exports.fdg` like those of `tests/fledge/lab/states`, run with `MODULES=tests/fledge/lab/keeps`, read rules from
`examples/libraries/mechanics/last-standing/last-standing.json` too, add tests, copy to `engine/fledge`, add the lines in `sim.md`, write the handoff.

## Left, in this order
`python3 tools/fledge/left.py FOLDER...` prints the C++ that has no line in a Ready list, with its length. A star: its rules are in Fledge, but states, saves,
sums or readers are not.
1. `engine/mechanics`, states and saves over rules that exist: the two above, then Summons (kind 106), XpPickups (105), Perks, PerksData, PerksPersistence
   (104), BattleDeck. Rules: `perks.fdg`, `summons.fdg`, `pickups.fdg`.
2. Vehicles and races: VehicleControllers, VehicleDamage, VehicleSeats, VehicleSurfaces, VehicleConfigured, VehicleDrive, VehicleData, VehiclePersistence (88 to 91, 94,
   128), RaceCourse, RaceSession. Rules: `vehicle*.fdg`, `race*.fdg`.
3. Encounters: Telegraphs, BossEncounter, BossSchedule, MobBehaviour, EncounterPacing, EncounterPersistence (112 to 117). Then Traffic, TrafficRoutes, and the small
   ones: MechanicDocument, MultiTargetSelection, AttackTiming, FixedRegeneration, WeaponCadence, WoundsDisease (the last ones may exist in `engine/fledge/game`: check, then
   only a line), TelegraphDecals, MechanicFields. Readers: `rule_reader.fdg` reads all rule files, `rule_rows.fdg` takes the values in order.
4. `libraries/include/nemilib/mechanics` without `Spectra*`, `EcsVfxPresentation.h` and `project/`: states, saves and `*Data.h`, `*Configured.h` over rules that exist;
   not begun: Survival, SecretState, UtilityNetworks, ItemAffixes, WeaponMods, SportsRules, EcologyAnimals, NarrativeScenes, CinematicScene, Parallax. A star may mean that
   only part of a file calls Fledge: read the file. Then `anatomy/`, `portals-rewind/`, `systems/`, `gameplay/`, `strategy/`, `bots/`.
5. `libraries/include/nemilib/world`: 79 files, about 7,000 lines: World Processes, planets, Evolve. Not `WorldProcesses{Authoring,LinkedAuthoring,ExtendedAuthoring}.h`,
   `WorldProcessesExtendedLinks.h`, `GranularDocument.h`: those were with the thread of Studio's shells.
6. `engine/toolkit`: Gear, Tags, Curves, Reservations. `engine/physis`: PhysisRuntimeFields, PhysisProjectConfig (its reader is in `nature_*.fdg`, check), PhysisParallel,
   PhysisChunkMask, PhysisTornadoAccess. `engine/mechanics/world/SimulationLod.h`.
7. After the package box3d is in `engine/fledge/generated/VERSION` (Fledge PRs 145, 148, 149): `PhysisSnowBox3D.h`, `SnowBoxLoads.h`, `LiquaBox3D.h`, PolarisBox3D, PhysisBox3D, and
   `capsule_walk.fdg` in place of `engine/physics/Character.cpp`. `PhysisNereidNatureBridge.h` waits for the contacts of water; `addPhysisNatureSounds` for the bank of sounds.
   Old names of Box3D with the new calls: `docs/fledge/box3d-names.txt`.
8. Run the engine's own tests of this area on a full build; then the speed list.
Not this area although near it: systems of LIQUA (`LiquaEcs.h`, `LiquaInstall.h`, `LiquaZone.h`, `LiquaFloodScene.h`, `LiquaLatticeEcs.h`; game clients thread),
`PhysisJournal*`, `PhysisField*` but `PhysisFieldAssets.h` (physics and animation thread), `nemilib/Behavior*.h`, `Spectra*`, `EcsVfxPresentation.h`, `mechanics/project`, `nemilib/{app,net,devices,runtime}`
(behaviour of characters thread), region files of `engine/mechanics/world`. Look in their handoffs for how far they are.

## Pull requests in chromealex/fledge
- [140](https://github.com/chromealex/fledge/pull/140), branch `claude/small-fields`: a `long` goes into a small field of a value struct as into any other small number.
- [144](https://github.com/chromealex/fledge/pull/144), branch `claude/same-name-generic`: a generic function of one module is not hidden by a plain one of the same short name in another.
- [77](https://github.com/chromealex/fledge/pull/77), branch `claude/wide-loops`: `build --release --wide`, AVX2 code for loops. Also still open. The commit in `generated/VERSION` has it, and so has
  the branch `claude/last-1229` of PR 133: if that is merged, 77 needs nothing more. On its head some checks were cancelled, none failed.

140 and 144 were open and had their checks still in the queue when this was written. The owner lets us merge them ourselves when the checks are green. The engine does not
need them: it stays on the commit in `generated/VERSION`, and the ways around are below.

## How to compare with the old code
`tests/fledge/lab/README.md`: one command for each of ten comparisons (all without a difference in both modes on 2026-12-29), and how to write the next. Rules that are connected already have tests in
`tests/fledge/*.cpp` with digests that the old C++ gave. Programs of the first days, for modules whose C++ is deleted, are on the branch
`claude/project-thread-gwrynk` in `tests/fledge/lab/earlier/`; they need old headers from the history and are kept only as examples of input.
Compare in fixed and floating point; compare all bytes of saves, not only answers; look at the counters at the end, so that every branch did happen.

## How to land
Work in a worktree of your own. `FLEDGE=<compiler> tools/fledge/land.sh` merges the shared branch, checks the syntax of what you changed and pushes. Never push generated files;
run `tools/fledge/generate.py` after every merge, and `fledge fetch --locked` in `engine/fledge` after the lock changed. The compiler must be built from the
commit in `engine/fledge/generated/VERSION`.

## Traps
Language:
- A slice `a[i..j]` is a copy, a list is a reference. No methods, tuples, spread, `..=`, `for x, i in`. A lambda has no types and one expression. A generic function is no value: `x => f(x)`.
- A local or a parameter may not have the name of an imported file. A line may not begin with `&&`. `&` binds weaker than `-`. There is no `clear(list)`: `state_saves.empty`.
- There is no `bytes(str)`; `for b in s` gives the bytes. `random.below` of std is not `Random::below`; `random.pcg(seed, stream)` equals `Random(seed, stream)`.
- A `long` into a `u8` or `u16` field of a value struct needs `int(...)` until PR 140 is in use. "`<` does not compare vectors" on a call like `ecs.row` means that another
  file has a plain function of that short name; import a third one with it, or use PR 144.
- Errors in Fledge called from C++ are silent; set `nemi_fdg_on_error` in every program.
- Lint tells of `unchecked` that changes nothing in `archive.fdg`, `hashes.fdg` and others: left as they are.
Numbers:
- Real has 8 bytes in both modes; components keep numbers as `long` bits; write generic over `real.Real` and export `name` and `name_float`.
- Not a number: `!(x<a)&&!(b<x)` is true of it and `x>=a&&x<=b` is not. Use `real.in_range`, `real.at_most`; keep the old answer.
- Value structs cross to C with the largest fields first and bools last. Names of exports and exported structs are unique over the whole repository, `apps/` too.
Worlds:
- A world of entities is `ecs_world.fdg`, saves are `archive.fdg`, `world_saves.fdg`, `state_saves.fdg`, sums `hashes.fdg`, sorted rows `keyed.fdg`.
- An old fault is kept on purpose: ores and trees that begin at negative x or z never appear. Mending it changes existing worlds.
- Keep `rest()` and `skip(n)` of `ByteReader` in `engine/sim/Command.h`.
Building:
- Edit no headers while a build runs. Cloth needs `-DNEMI_ENABLE_CLOTH=ON`, tests of physics `-DNEMI_ENABLE_PHYSICS=ON`.
- Look for a free name before you make a file: many modules and handoffs have near names, and one handoff was overwritten that way.

## Not run on what is unconnected
The engine's own tests on it (nothing calls it), the full suite, speed, a real GPU, Metal, WebAssembly, MSVC, macOS, iOS, Android.
