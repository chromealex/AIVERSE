# Fledge port, area sim: close combat and attacks on an area

Date: 2026-12-28. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-locomotion.md.

## Done

- `engine/fledge/combat.fdg`: shapes, blows and combos, whom they hit, dodging, guard and parry, poise, the lock on a target.
- `engine/fledge/telegraph.fdg`: areas on the ground and attacks that are shown before they strike.
- `Melee.h`, `CombatActions.h`, `Telegraphs.h` keep their types, saves and functions, and call Fledge. Fledge reads bodies, shapes and
  targets in the memory of their owner. Who has to allow a blow or a dodge is asked between two calls: the first one says so.
- `tests/fledge/combat.cpp`: digests that come from the old C++.

## Checked

- Old and new code in one program, both numbers, 3200 random fights with broken input among them: 14 million comparisons, 0 differ.
- Speed: table in `docs/fledge/sim.md`. Shapes are faster than before, the small calls from C++ are slower by the way to Fledge
  (0.03 to 0.07 us each), and pull request 83 of chromealex/fledge takes 0.01 to 0.03 us of that away.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

`Senses.h`, `MatchObjectives.h`, `Perks.h`.
