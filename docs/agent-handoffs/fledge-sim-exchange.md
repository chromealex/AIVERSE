# Fledge, simulation: TRANSMUTE, statuses, broken buildings, diplomacy

Branch `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. Not connected: the C++ stays until its callers move.

## What there is
- `transmute.fdg`: two entities exchange, hand over or copy a property for good or for some ticks (`EcsTransmute.h`, `EcsTransmuteLease.h`), mass and bounce of a body
  (`EcsTransmuteBody.h`), parts of a save, the check of a world that was read, commands of players (`EcsTransmuteHost.h`).
- `transmute_document.fdg`: what an author writes about such a body (`TransmuteDocument.h`).
- `state_saves.fdg`: `save` and `load` of `Persistence.h` for the state of one mechanic: version, kind, fields; only what would be written again byte for byte is taken.
- `actor_statuses.fdg`: the statuses of an actor (`StatusEffects.h`); the rules stay in `status_rules.fdg`.
- `broken_buildings.fdg`: a building of boxes, its steps and its save (`StructureDestruction.h`); the rules stay in `structures.fdg`.
- `foreign_affairs.fdg`: factions, treaties, deals, advice, offers between machines, choices of what to do with someone else (`Diplomacy.h`, `AiTreatyPolicy.h`,
  `AiSocialPolicy.h`); the rules stay in `diplomacy.fdg`, `treaty_offers.fdg`, `ai_choices.fdg`.

## How to connect
- `transmute.bodies(world)` once. Call `advance_bodies(tick)` before the commands of a tick, `apply` for a command with the number that the game keeps for it, and give
  `parts` (and `budget_part` for a game with budgets) to the save. After reading ask `sound_bodies`.
- `put_body` needs a function that turns a number of an author into bits: steps of 1/65536 rounded away from zero, or the bits of the f64.
- Definitions of statuses and facts about factions are lists that rise by id, where the C++ had a map.

## Checked
- A lab program ran old and new on the same random input: 900 runs in fixed point and 900 with floating point, about 60,000 steps in each mode. Answers, components,
  states, saves and events were equal after every step, 0 differences. Damaged saves, commands that make no sense, entities that die during a lease and offers
  that change were in it.
- `fledge test` of the six modules.

## Not done
- Not run: the engine's own tests on this code (nothing calls it), speed, Metal, WebAssembly, MSVC, macOS, iOS, Android.

## Next
Combat actions, locomotion modes, vehicles, matches, perks, senses, railways: rules are in Fledge, states and saves are not everywhere.
