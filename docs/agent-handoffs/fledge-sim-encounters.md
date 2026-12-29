# Fledge port, area sim: statuses, bosses, mobs

Date: 2026-12-29. Branch: `claude/project-thread-gwrynk`, stages go into `claude/project-thread-85kgdi`. After fledge-sim-perks.md.

## Done

- `engine/fledge/status_rules.fdg`, `boss_schedule.fdg`, `boss_brain.fdg`, `mobs.fdg`, `chances.fdg`: the rules of `StatusEffects.h`,
  `BossSchedule.h`, `BossEncounter.h`, `MobBehaviour.h`. Types, functions and saves are as before; requests, windows and statuses are read and
  written where they lie in the memory of the caller.

## Checked

- Old and new code with the same random input, 300 runs for each of two seeds, both numbers, with broken input: 0 differ. Digests of the
  old code are in `tests/fledge/encounters.cpp`.
- CTest: see the commit.

## Not run

Metal, WebAssembly, MSVC, macOS, iOS, Android, Vulkan and the whole suite.

## Next

Structures that break, wounds and illnesses, trains, seats and damage of vehicles; then diplomacy and race sessions.
