# Fledge, simulation: states and saves of fights, matches, motion, trains and stories

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `combat_states.fdg`: a swing, its chain of blows and hits, a dodge, a guard, poise, contacts, recoil and a flying shot, with their saves (`Melee.h`,
  `CombatActions.h`, saves of `Weapons.h`). The rules stay in `combat.fdg`, `small_arms.fdg`.
- `goal_states.fdg`: a match and its goals: capture, lives, bombs, exits, routes, watchers (`Match.h`, `MatchObjectives.h`). Rules: `match_rounds.fdg`, `objectives.fdg`.
- `locomotion_states.fdg`: all ways to move, settings, old and new saves, one-way platforms (`Locomotion.h`, `LocomotionModes.h`).
- `rail_states.fdg` (`Railways.h`), `story_states.fdg` (`Narrative.h`), `shadow_rider.fdg`: a body that stands on a shadow (`UmbraSupport.h`).
- `state_saves.fdg` has more: rows and tables of numbers, `sum_of_save` (the `policyHash` of `PolicyCommon.h`), `sum_of` for what has no save. With it
  `Persistence.h` and `PolicyCommon.h` are covered; limits and tick checks of `PolicyCommon.h` stand in the rules of each mechanic.

## Checked
- A lab program ran old and new on the same random matches: 1,200 in fixed point and 1,200 with floating point, about 125,000 ticks in each. Answers, events,
  sums and all bytes of the saves were equal, 0 differences. All twelve ways to move, all four events of a train, choices of stories, parries, dodges, broken poise
  and every goal were in it.
- `fledge test` of the eight modules.

## Repaired
- The handoff of the stage before (TRANSMUTE, statuses, broken buildings, diplomacy) had taken the name of an older one. The older text is back in
  `fledge-sim-rules.md`, the newer one is `fledge-sim-exchange.md`.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.

## Next
States and saves of perks, senses, summons, vehicles, traffic, races, the last one standing, decks and bosses.
