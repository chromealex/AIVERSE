# Fledge port, area sim: tracks in the snow, movement of characters

Date: 2026-12-28. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-tornado.md.

## Done

- `engine/fledge/snow_tracks.fdg`: what a foot or a wheel does to the snow, on planets and on flat ground.
- `engine/fledge/locomotion.fdg`: `stepMotion` and the twelve modes of `stepLocomotion`, checks of settings with their texts, of states and
  of inputs. The fields of `LocomotionModeConfig`, `LocomotionEnvironment` and `LocomotionState` have a new order, because Fledge reads them in
  place; saves and hashes keep theirs.
- An owner of the strength (`stepLocomotionWithStamina`) is asked between two calls: the first one says that it has to be.

## Checked

- Old and new code in one program, both numbers, 0 differ: snow 5280 plans, 370 000 places and 27 000 footprints; movement 6 million
  steps with all modes and events, broken settings, states and inputs among them.
- CTest: 94 of PHYSIS, LIQUA, TerraWeave, vehicles, actors and mechanics passed, 0 failed.
- Speed: table in `docs/fledge/sim.md`. A step of a character is 1.13 (Fixed) and 1.05 (Float) of the C++ until pull request 83 of
  chromealex/fledge is in the compiler, then 1.04 for Fixed (Float was not measured with it): the rest is the way
  from C++ to Fledge.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

`Melee.h`, `CombatActions.h`, `Telegraphs.h`, then `Senses.h`, `MatchObjectives.h`, `Perks.h`.
