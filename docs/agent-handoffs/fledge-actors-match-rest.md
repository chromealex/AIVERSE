# fledge-actors — stage 34: the rest of engine/actor

Owner: engine. Branch `claude/project-thread-otji7q`, goes into `claude/project-thread-85kgdi`, target `6.0.0`.

- `engine/fledge/actor_project.fdg`: `Project.h` (`game.json`, rules with includes and `extends`, one map).
- `engine/fledge/game/actor.fdg`: `lasting_shot` (`ActorDurableProjectile.h`), `least_version`, `owns`.
- `engine/fledge/game/actor_regions.fdg`: `hand_over` (`transferVehicleRegion`, `VehicleRegionTransfer.h`).
- With that all of engine/actor is written in Fledge and waits for the switch; the list is in docs/fledge/actors.md. The C++ goes with its callers: the
  programs apps/actor, apps/headless, apps/client, the shared match and the files of regions.

Checked on Linux, fixed point, against the C++ before:
- 30000 random projects with includes, `extends`, bad paths, missing files and broken JSON: the same documents, the same errors.
- 227 matches of all sixteen kinds, 19 of them in worlds that come in pieces: between two ticks a car is given to another region (in the last 99 matches 573
  went and about 4700 were refused with the same words; the book of regions is the same after each), and a shot is written as in the file of a region, then
  read back with 30 single bytes changed (about 2500 shots in those 99): the same bytes, the same refusals.
- `module_tests.py actor_match` (32 matches, two of them with cars given over and shots in files).

NOT RUN: numbers with a floating point against the C++ before; a full configuration and build and the tests of the merged tree (main port thread); Studio,
WebAssembly, MSVC, macOS, iOS, Android, `check_feature.py`.

Next: the files of regions of a match (`ActorDurableComponents.h`, `ActorPersistentSession.h`), then what is left of engine/buildings.
